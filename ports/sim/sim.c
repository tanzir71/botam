/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "apps/home.h"
#include "words.h"
#include "preview.h"
#include <stdlib.h>
#include <string.h>

int bt_sim_key(const char *name) {
    static const struct { const char *name; bt_key key; } map[] = {
        {"up", BT_KEY_UP}, {"down", BT_KEY_DOWN}, {"left", BT_KEY_LEFT},
        {"right", BT_KEY_RIGHT}, {"centre", BT_KEY_CENTRE}, {"soft_left", BT_KEY_SOFT_LEFT},
        {"soft_right", BT_KEY_SOFT_RIGHT}, {"call", BT_KEY_CALL}, {"end", BT_KEY_END}
    };
    if (!name || !*name) return 0;
    if (!name[1] && strchr("0123456789*#", *name)) return *name;
    for (size_t i = 0; i < sizeof(map) / sizeof(*map); ++i) {
        if (!strcmp(map[i].name, name)) return map[i].key;
    }
    return 0;
}

static uint64_t bt_now(void *ctx) { return ((bt_sim *)ctx)->clock; }
static int64_t bt_unix(void *ctx) { return 1797568920 + bt_now(ctx) / 1000; }
static int32_t bt_offset(void *ctx) { (void)ctx; return 21600; }
static void bt_silent(void *ctx, int level, const char *text) {
    (void)ctx; (void)level; (void)text;
}

static int bt_panel(void *ctx, int x, int y, int w, int h, const uint16_t *px, int stride) {
    bt_sim *sim = ctx;
    bt_device d = sim->port.device;
    if (!px || x < 0 || y < 0 || w <= 0 || h <= 0 || w > d.width - x || h > d.height - y ||
        stride < w) return BT_E_INVALID;
    for (int i = 0; i < h; ++i) {
        memcpy(sim->screen + (y + i) * d.width + x, px + i * stride, w * sizeof(*px));
    }
    sim->pixels += w * h;
    return BT_OK;
}

static int bt_set_alarm(void *ctx, uint32_t id, int64_t at) {
    bt_sim *s = ctx;
    if (s->alarm && s->alarm_id != id) return BT_E_BUSY;
    s->alarm_id = id;
    s->alarm = at;
    return BT_OK;
}

static int bt_clear(void *ctx, uint32_t id) {
    bt_sim *s = ctx;
    if (!s->alarm || s->alarm_id != id) return BT_E_NOT_FOUND;
    s->alarm = 0;
    return BT_OK;
}

/* The simulated platform has no network or media. No number leaves the call. */
static int bt_emergency(void *ctx, const char *number) {
    (void)ctx;
    if (!number) return BT_E_INVALID;
    return !strcmp(number, "112") || !strcmp(number, "999") || !strcmp(number, "911");
}

static int bt_call_event(bt_sim *s, bt_call_state state) {
    s->call = state;
    if (state == BT_CALL_ENDED) {
        s->mute = 0;
        s->route = BT_ROUTE_EARPIECE;
        s->change_at = 0;
    }
    bt_event event = {.type = BT_EV_CALL, .at_ms = s->clock,
                      .u.call = {.id = s->call_id, .state = state}};
    bt_core_post(s->core, &event);
    return BT_OK;
}

int bt_sim_ring(bt_sim *s, int unknown) {
    if (s->call && s->call != BT_CALL_ENDED) return BT_E_BUSY;
    if (unknown && s->core->calls.blocked) return BT_E_INVALID;
    s->call_id = unknown ? 2 : 1;
    s->change_at = s->clock + 8000;
    return bt_call_event(s, BT_CALL_INCOMING);
}

static int bt_dial(void *ctx, uint8_t slot, const char *number) {
    (void)slot;
    if (bt_emergency(ctx, number)) return BT_E_NO_NETWORK;
    bt_sim *s = ctx;
    s->call_id = 3;
    s->change_at = s->clock + 450;
    return bt_call_event(s, BT_CALL_DIALING);
}

static int bt_answer(void *ctx, uint32_t id) {
    bt_sim *s = ctx;
    if (id != s->call_id || s->call != BT_CALL_INCOMING) return BT_E_INVALID;
    s->mute = 0;
    return bt_call_event(ctx, BT_CALL_ACTIVE);
}

static int bt_end(void *ctx, uint32_t id) {
    if (id != ((bt_sim *)ctx)->call_id) return BT_E_INVALID;
    return bt_call_event(ctx, BT_CALL_ENDED);
}

static int bt_mute(void *ctx, int on) { ((bt_sim *)ctx)->mute = on; return BT_OK; }
static int bt_silence(void *ctx, uint32_t id) {
    return id == ((bt_sim *)ctx)->call_id ? BT_OK : BT_E_INVALID;
}
static int bt_tone(void *ctx, uint32_t id, char digit) {
    (void)digit;
    bt_sim *s = ctx;
    return id == s->call_id && s->call == BT_CALL_ACTIVE ? BT_OK : BT_E_INVALID;
}
static int bt_route_set(void *ctx, bt_route route) {
    ((bt_sim *)ctx)->route = route;
    return BT_OK;
}
static int bt_torch(void *ctx, int on) { ((bt_sim *)ctx)->torch = on; return BT_OK; }

static void bt_browser_key(void *ctx, uint64_t ms, bt_action action, bt_key key) {
    bt_sim *s = ctx;
    if (action == BT_HOLD && key == BT_KEY_STAR) {
        s->read_requested = true;
        return;
    }
    bt_handle(s->core, ms, action, key);
    if (s->core->messages.reading) {
        s->core->messages.reading = false;
        s->read_requested = true;
    }
}

static void bt_say_label(void *ctx, const char *text) {
    bt_sim *s = ctx;
    size_t used = strlen(s->spoken), n = strlen(text);
    if (!n || n + used + 2 > sizeof(s->spoken)) return;
    if (used) s->spoken[used++] = '\n';
    memcpy(s->spoken + used, text, n + 1);
}

int bt_sim_language(bt_sim *s) { return s->core->safe.value[BT_LANGUAGE]; }

/* Only a deliberate key hold, the reader command or the page button can
 * request speech. No text is collected between requests. */
char *bt_sim_read(bt_sim *s, int force) {
    bt_core *c = s->core;
    bt_view v = *bt_top(&c->stack);
    if (!force && !s->read_requested) return NULL;
    s->read_requested = false;
    memset(s->spoken, 0, sizeof(s->spoken));
    if (v.screen == BT_PIN || v.screen == BT_UNLOCK) return s->spoken;
    bool overlay = c->calls.state || c->day.ringing || c->safe.sos ||
                   c->safe.hint || c->safe.alert;
    c->ui.read_label = bt_say_label;
    c->ui.reader = s;
    if (v.screen == BT_READER && !overlay) {
        bt_read_message(&c->ui, v.focus);
    } else {
        bt_say_label(s, bt_sim_title(s));
        /* The menu title already names the focused tile, including on the
         * smallest phone where there is no space to draw the other labels. */
        if (v.screen != BT_MENU || overlay) {
            c->painted.screen = -1;
            bt_render(c);
        }
    }
    c->ui.read_label = NULL;
    c->ui.reader = NULL;
    return s->spoken;
}

bt_sim *bt_sim_open(int w, int h) {
    if (w < 128 || w > 320 || h < 128 || h > 400) return NULL;
    bt_sim *s = calloc(1, sizeof(*s));
    if (!s) return NULL;
    bt_port *p = &s->port;
    p->abi = BT_PORT_ABI;
    p->struct_size = sizeof(*p);
    p->ctx = s;
    p->device = (bt_device){"sim", w, h, 167, 2,
                            BT_CAP_CALL | BT_CAP_WAKE_ALARM | BT_CAP_TORCH, 4u << 20};
    p->sys = (bt_sys){bt_now, bt_unix, bt_offset, bt_set_alarm, bt_clear, bt_silent, NULL};
    p->display.flush = bt_panel;
    p->tel = (bt_tel){bt_dial, NULL, bt_silence, bt_answer, bt_end, bt_tone,
                      bt_mute, bt_route_set, bt_emergency};
    p->misc.torch = bt_torch;
    bt_storage(p);
    s->screen = calloc(w * h, sizeof(uint16_t));
    s->heap = malloc(p->device.core_heap_bytes);
    s->core = calloc(1, bt_core_size());
    if (!s->screen || !s->heap || !s->core ||
        bt_core_init(s->core, p, s->heap, p->device.core_heap_bytes) != BT_OK) {
        bt_sim_close(s);
        return NULL;
    }
    bt_core_step(s->core);
    s->core->web.demo = true;
    s->core->languages = bt_languages;
    for (int i = 0; i < 14; ++i) s->core->preview[i] = bt_preview[i];
#define BT_FACE(n) do { \
    extern const unsigned char bt_font_##n[]; \
    extern const size_t bt_font_len_##n; \
    if (!bt_add_face(s->core->ui.canvas.text, n, bt_font_##n, bt_font_len_##n)) { \
        bt_sim_close(s); \
        return NULL; \
    } \
} while (0)
    BT_FACE(3);
    BT_FACE(4);
    BT_FACE(5);
    BT_FACE(6);
    BT_FACE(7);
#undef BT_FACE
    return s;
}

void bt_sim_enable_reader(bt_sim *s) {
    s->core->messages.read_aloud = true;
    s->core->keys.emit = bt_browser_key;
    s->core->keys.ctx = s;
}

uint8_t *bt_sim_words(bt_sim *s) {
    if (!s->words) s->words = malloc(BT_PACK_MAX);
    return s->words;
}

int bt_sim_install(bt_sim *s, size_t len) {
    bt_dictionary *d = &s->core->messages.dictionary;
    if (!bt_dictionary_load(d, s->words, len)) return BT_E_INVALID;
    size_t count = 0;
    for (size_t i = 0; i < len; ++i) count += s->words[i] >> 7;
    if (count == 20000) return BT_OK;
    *d = (bt_dictionary){0};
    return BT_E_INVALID;
}

void bt_sim_close(bt_sim *s) {
    if (!s) return;
    if (s->core) bt_core_shutdown(s->core);
    free(s->core);
    free(s->words);
    free(s->heap);
    free(s->screen);
    free(s);
}

uint32_t bt_sim_step(bt_sim *s, unsigned ms, int key, int up) {
    if (ms < s->clock) ms = s->clock;
    s->clock = ms;
    if (s->change_at && s->change_at <= ms) {
        s->change_at = 0;
        bt_call_event(s, s->call == BT_CALL_DIALING ? BT_CALL_ACTIVE : BT_CALL_ENDED);
    }
    if (s->alarm && s->alarm <= bt_unix(s)) {
        bt_event alarm = {.type = BT_EV_ALARM, .at_ms = ms, .u.alarm.id = s->alarm_id};
        s->alarm = 0;
        bt_core_post(s->core, &alarm);
    }
    if (key) {
        bt_event ev = {.type = BT_EV_KEY, .at_ms = ms, .u.key = {key, up}};
        bt_core_post(s->core, &ev);
    }
    uint32_t next = bt_core_step(s->core);
    if (s->change_at && s->change_at - ms < next) next = s->change_at - ms;
    return next;
}

uint16_t *bt_sim_pixels(bt_sim *sim) { return sim->screen; }
int bt_sim_demo(bt_sim *s, int kind) {
    bt_core *c = s->core;
    if (kind == 1) {
        if (!c->day.ringing) {
            c->day.ringing = 1;
            c->day.show_time = 315;
        }
    } else if (kind == 2) c->safe.alert = c->safe.saved = true;
    else if (kind == 3 || kind == 4) {
        if (c->calls.state) return -1;
        bt_flow_event(c, kind == 3 ? BT_PRAYER : BT_POWER_CUT);
    }
    else return -1;
    memset(c->keys.held, 0, sizeof(c->keys.held));
    c->redraw = true;
    return 0;
}
int bt_sim_scam(bt_sim *s) {
    if (s->call && s->call != BT_CALL_ENDED) return -1;
    if (s->core->messages.blocked) return -2;
    s->core->money = (bt_money){0};
    memset(s->core->keys.held, 0, sizeof(s->core->keys.held));
    bt_msg_scam(s->core);
    return 0;
}
const char *bt_sim_title(bt_sim *sim) {
    return bt_local(sim->core->ui.canvas.text, bt_screen_name(sim->core));
}

uint8_t *bt_sim_logo(bt_sim *s) { return s->core->brand.mask; }

int bt_sim_brand(bt_sim *s, unsigned ink, unsigned mark, const char *name, int logo) {
    bt_core *core = s->core;
    bt_theme theme;
    int result = bt_derive(&theme, ink, mark);
    if (result) return result;
    if (!name || strlen(name) >= sizeof(core->brand.name)) return 4;
    core->brand.ink = ink;
    core->brand.mark = mark;
    core->brand.logo = logo != 0;
    strcpy(core->brand.name, name);
    bool standard = ink == BT_DAY_BG_STAGE && mark == BT_DAY_ACCENT_MARK;
    bt_palette(&core->ui, standard ? NULL : &theme, false);
    if (!standard) core->ui.sky = bt_rgb(bt_tint(ink, mark, BT_MORNING));
    core->painted.screen = -1;
    core->redraw = true;
    return 0;
}

void bt_sim_start(bt_sim *s, int minute, int year, int month, int day, int elapsed) {
    if (minute < 0 || minute >= 1440 || elapsed < 0 || elapsed > BT_START_MS) return;
    int rise = 360, set = 1080;
    /* The preview uses Dhaka's daylight hours. Never request a visitor's location. */
    bt_sun(23.8103, 90.4125, year, month, day, 360, &rise, &set);
    bt_start(s->core, minute, rise, set, elapsed);
    bt_flush(&s->core->ui.canvas, &s->port);
    s->core->redraw = true;
}
