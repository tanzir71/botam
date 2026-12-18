/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "bt_port_check.h"
#include "apps/home.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "words.h"

static void bt_press(bt_sim *s, bt_key key) {
    bt_sim_step(s, s->clock+10, key, 0);
    bt_sim_step(s, s->clock+30, key, 1);
}

static int bt_check_calls(bt_sim *s) {
    bt_core *core = s->core;
    bt_sim_step(s, s->clock, BT_KEY_CENTRE, 0);
    if (bt_sim_ring(s, 0) != BT_OK) return 1;
    bt_sim_step(s, s->clock+30, BT_KEY_CENTRE, 1);
    if (s->call != BT_CALL_INCOMING) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (!core->calls.quiet || s->call != BT_CALL_INCOMING) return 1;
    bt_sim_step(s, s->clock+8000, 0, 0);
    if (!core->calls.missed || core->calls.state || core->stack.depth) return 1;
    bt_press(s, BT_KEY_CALL);
    bt_press(s, BT_KEY_DOWN);
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (bt_top(&core->stack)->screen != BT_CONTACT || core->calls.contact != 1) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_7);
    bt_press(s, BT_KEY_1);
    if (bt_sim_ring(s, 0) != BT_OK) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    bt_press(s, BT_KEY_CALL);
    if (s->call != BT_CALL_ACTIVE) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_SOFT_RIGHT);
    if (s->route != BT_ROUTE_SPEAKER || !s->mute) return 1;
    bt_press(s, BT_KEY_END);
    if (bt_top(&core->stack)->screen != BT_DIAL || strcmp(core->calls.digits, "71") ||
        s->route != BT_ROUTE_EARPIECE || s->mute) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_sim_step(s, s->clock+500, 0, 0);
    if (s->call != BT_CALL_ACTIVE) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_END);
    if (core->calls.digits[0] || core->stack.depth) return 1;
    for (int i = 0; i < 2; ++i) {
        bt_press(s, BT_KEY_CENTRE);
        bt_press(s, i ? BT_KEY_4 : BT_KEY_2);
        bt_stack before = core->stack;
        if (bt_sim_ring(s, 1) != BT_OK) return 1;
        bt_sim_step(s, s->clock, 0, 0);
        if (s->call != BT_CALL_INCOMING || core->calls.person != 3) return 1;
        bt_press(s, i ? BT_KEY_SOFT_LEFT : BT_KEY_SOFT_RIGHT);
        if (core->calls.state || memcmp(&core->stack, &before, sizeof(before))) return 1;
        bt_press(s, BT_KEY_END);
    }
    if (bt_sim_ring(s, 1) == BT_OK) return 1;
    /* Simulator only: its own emergency path must refuse a fake connection. */
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_CALL);
    if (bt_top(&core->stack)->screen != BT_OFFLINE || core->calls.state) return 1;
    for (int i = 0; i < 8; ++i) if (s->files[i].len || s->keys[i].len) return 1;
    puts("call controls, interruption, no automatic answer or storage, simulated emergency: OK");
    return 0;
}

static int bt_check_messages(bt_sim *s) {
    bt_core *c = s->core;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_1);
    if (!c->messages.hint_until) return 1;
    bt_sim_step(s, s->clock+6000, 0, 0);
    if (c->messages.hint_until) return 1;
    for (int visit = 2; visit <= 4; ++visit) {
        bt_press(s, BT_KEY_SOFT_RIGHT);
        bt_press(s, BT_KEY_1);
        if (!!c->messages.hint_until != (visit <= 3)) return 1;
    }
    if (c->messages.taught != 3) return 1;
    puts("First three visits teach; fourth uses names: OK");
    for (int i = 0; i < 6; ++i) bt_press(s, BT_KEY_RIGHT);
    if (c->messages.edge != 1) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_4);
    bt_press(s, BT_KEY_4);
    bt_sim_step(s, s->clock+900, 0, 0);
    for (int i = 0; i < 3; ++i) bt_press(s, BT_KEY_4);
    bt_draft *d = &c->messages.drafts[0];
    if (strcmp(d->text, "hi") || bt_sim_ring(s, 0)) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    if (!bt_sim_scam(s)) return 1;
    bt_press(s, BT_KEY_END);
    if (bt_top(&c->stack)->screen != BT_WRITE || strcmp(d->text, "hi")) return 1;
    strcpy(d->text, "aক্তি");
    bt_press(s, BT_KEY_SOFT_RIGHT);
    if (strcmp(d->text, "a")) return 1;
    if (bt_sim_scam(s)) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (!bt_sim_scam(s)) return 1;
    puts("message hints, multi-tap, interrupted draft, joined deletion and scam block: OK");
    return 0;
}

static bool bt_contains(const void *data, size_t len, const char *needle) {
    size_t n = strlen(needle);
    const unsigned char *bytes = data;
    for (size_t i = 0; i+n <= len; ++i)
        if (bytes[i] == (unsigned char)*needle && !memcmp(bytes+i, needle, n)) return true;
    return false;
}

static void bt_log_probe(void *ctx, int level, const char *msg) {
    (void)level;
    (void)msg;
    ((bt_sim *)ctx)->alarm_id = UINT32_MAX;
}

static int bt_check_money(bt_sim *s) {
    bt_core *c = s->core;
    bt_stack *stack = &c->stack;
    const char *probe = "93726184"; /* Synthetic marker, never printed. */
    s->port.sys.log = bt_log_probe;
    s->alarm_id = 0;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_5);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_0);
    bt_press(s, BT_KEY_CENTRE);
    if (!c->money.invalid || bt_top(stack)->screen != BT_FORM) return 1;
    bt_press(s, BT_KEY_7);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_CONFIRM || c->money.confirmed) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (bt_top(stack)->screen != BT_FORM) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_PIN || !c->money.confirmed) return 1;
    for (int i = 0; probe[i]; ++i) {
        bt_press(s, (bt_key)probe[i]);
        if (c->money.dots != i+1 || c->count || strcmp(bt_sim_title(s), "PIN field, not read"))
            return 1;
    }
    if (bt_sim_ring(s, 0)) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    bt_press(s, BT_KEY_END);
    if (bt_top(stack)->screen != BT_PIN || c->money.dots != 8) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_FINISHED || c->money.dots || c->money.confirmed) return 1;
    if (bt_contains(c, bt_core_size(), probe) || bt_contains(s, sizeof(*s), probe) ||
        bt_contains(s->heap, s->port.device.core_heap_bytes, probe) ||
        bt_contains(s->screen, c->ui.l.w*c->ui.l.h*2, probe) || s->alarm_id == UINT32_MAX)
        return 1;
    for (int i = 0; i < 8; ++i) if (s->files[i].len || s->keys[i].len) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_CHANGED || c->money.confirmed) return 1;
    puts("confirm, PIN dots, call interruption, changed menu, memory/storage/log scan: OK");
    return 0;
}

/* Walk the manual letter picker with the pack disconnected from the editor. */
static int bt_walk(bt_sim *s, bt_dictionary reference) {
    bt_core *c = s->core;
    bt_draft *d = &c->messages.drafts[0];
    c->messages.dictionary = (bt_dictionary){0};
    size_t at = 0;
    for (int i = 0; i < 50; ++i) {
        char word[BT_WORD_MAX];
        at = bt_unpack(reference, at, word);
        if (!at) return 1;
        bt_write_key(c, 0, BT_HOLD, BT_KEY_SOFT_RIGHT);
        for (const char *p = word; *p; p += 3) {
            bt_write_key(c, 0, BT_PRESS, BT_KEY_STAR);
            size_t k = 0;
            while (k < sizeof(bt_alphabet)/sizeof(*bt_alphabet) &&
                   strncmp(bt_alphabet[k], p, 3)) ++k;
            if (k == sizeof(bt_alphabet)/sizeof(*bt_alphabet)) return 1;
            for (size_t j = 0; j < k/5; ++j) bt_write_key(c, 0, BT_PRESS, BT_KEY_DOWN);
            for (size_t j = 0; j < k%5; ++j) bt_write_key(c, 0, BT_PRESS, BT_KEY_RIGHT);
            bt_write_key(c, 0, BT_PRESS, BT_KEY_CENTRE);
        }
        if (strcmp(d->text, word)) return 1;
    }
    puts("Spell it: 50 common words entered without dictionary via manual keys");
    return 0;
}

static int bt_check_typing(bt_sim *s) {
    bt_messages *m = &s->core->messages;
    bt_draft *d = &m->drafts[0];
    uint8_t *words = bt_sim_words(s);
    if (!words) return 1;
    FILE *f = fopen("build/bn.words", "rb");
    if (!f) return 1;
    size_t len = fread(words, 1, BT_PACK_MAX, f);
    fclose(f);
    if (!len || bt_sim_install(s, len-1) == BT_OK || bt_sim_install(s, len)) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_HASH);
    const bt_key seq[] = {
        '2','6','4','0','2','2','7','3',BT_KEY_RIGHT,BT_KEY_RIGHT,BT_KEY_RIGHT,'1','0',
        '8','2','9',BT_KEY_RIGHT,BT_KEY_RIGHT,BT_KEY_CENTRE,'0',
        '7','6','8','2','4','2','2',BT_KEY_CENTRE
    };
    clock_t worst = 0;
    for (size_t i = 0; i < sizeof(seq)/sizeof(*seq); ++i) {
        if (i == 13) {
            bt_sim_step(s, s->clock+10, BT_KEY_8, 0);
            bt_sim_step(s, s->clock+700, BT_KEY_8, 1);
        }
        clock_t start = clock();
        bt_press(s, seq[i]);
        clock_t elapsed = clock()-start;
        if (elapsed > worst) worst = elapsed;
    }
    if (strcmp(d->text, "আমি বাসে। ৮টায় পৌঁছাব")) return 1;
    printf("Bangla sentence by keypad: OK; slowest key %.2f ms CPU, pack %zu bytes\n",
           1000.0*worst/CLOCKS_PER_SEC, len);
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_4);
    bt_press(s, BT_KEY_4);
    bt_press(s, BT_KEY_RIGHT);
    bt_press(s, BT_KEY_CENTRE);
    if (m->learned.count != 1 || strcmp(m->learned.words[0], "ঢ")) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_4);
    if (!d->choices.count || strcmp(d->choices.words[0], "ঢ")) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_4);
    if (m->learned.count) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    return bt_walk(s, m->dictionary);
}

static int bt_check_clock(bt_sim *s) {
    bt_day *d = &s->core->day;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_7);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_LEFT);
    bt_press(s, BT_KEY_CENTRE);
    if (!d->due[2] || d->minute[2] != 9) return 1;
    bt_sim_step(s, d->due[2], 0, 0);
    if (d->ringing != 3) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (d->ringing || d->due[2] != s->clock+600000) return 1;
    bt_sim_step(s, d->due[2], 0, 0);
    bt_press(s, BT_KEY_CENTRE);
    if (d->ringing || d->due[2]) return 1;
    bt_press(s, BT_KEY_END);
    puts("Timer edit, expiry, snooze and stop: OK");
    return 0;
}

static void bt_hold_key(bt_sim *s, bt_key key, unsigned ms) {
    bt_sim_step(s, s->clock+10, key, 0);
    bt_sim_step(s, s->clock+ms, key, 1);
}

static int bt_check_safety(bt_sim *s) {
    bt_core *c = s->core;
    bt_hold_key(s, BT_KEY_5, 1500);
    if (c->safe.sos || c->safe.hint) return 1;
    bt_sim_step(s, s->clock+10, BT_KEY_5, 0);
    bt_sim_step(s, s->clock+1000, 0, 0);
    if (!c->safe.hint) return 1;
    bt_sim_step(s, s->clock+2000, BT_KEY_5, 1);
    if (c->safe.sos != 1 || c->safe.seconds != 3) return 1;
    bt_sim_demo(s, 2);
    bt_sim_step(s, s->clock+4000, 0, 0);
    if (strcmp(bt_sim_title(s), BT_STR_SAFE_ALERT)) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_SOFT_RIGHT);
    if (c->safe.sos || c->calls.state || c->stack.depth) return 1;
    if (bt_sim_ring(s, 0) != BT_OK) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    bt_sim_demo(s, 2);
    bt_press(s, BT_KEY_CALL);
    if (!c->safe.alert || s->call != BT_CALL_INCOMING) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (c->safe.alert || s->call != BT_CALL_INCOMING) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_hold_key(s, BT_KEY_5, 3100);
    if (c->safe.sos || s->call != BT_CALL_ACTIVE) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_HASH);
    if (!c->safe.alert) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_compose(c, 0);
    bt_hold_key(s, BT_KEY_5, 3100);
    if (c->safe.sos) return 1;
    bt_press(s, BT_KEY_END);
    puts("SOS hold and cancel, typing and call exclusions, storm priority and recall: OK");
    return 0;
}

static int bt_check_modes(bt_sim *s) {
    bt_core *c = s->core;
    bt_flow *f = &c->flow;
    bt_press(s, BT_KEY_END);
    bt_hold_key(s, BT_KEY_HASH, 650);
    if (bt_top(&c->stack)->screen != BT_QUIET) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (c->stack.depth || f->mode != 5 || f->end != s->clock+3600000) return 1;
    bt_sim_step(s, f->end, 0, 0);
    if (f->mode || f->end) return 1;
    for (int i = 1; i < 7; ++i) {
        bt_push(&c->stack, BT_MODES, i);
        bt_press(s, BT_KEY_CENTRE);
        if (f->mode != i || f->end <= s->clock) return 1;
        bt_sim_demo(s, 1);
        bt_press(s, BT_KEY_CENTRE);
        if (c->day.ringing) return 1;
        bt_hold_key(s, BT_KEY_5, 3000);
        if (!c->safe.sos) return 1;
        bt_sim_demo(s, 2);
        if (strcmp(bt_sim_title(s), BT_STR_SAFE_ALERT)) return 1;
        bt_press(s, BT_KEY_CENTRE);
        bt_press(s, BT_KEY_SOFT_RIGHT);
        if (c->safe.sos || f->mode != i) return 1;
        bt_sim_step(s, f->end, 0, 0);
        if (f->mode || f->end) return 1;
    }
    bt_push(&c->stack, BT_ROUTINES, 0);
    for (int i = 0; i < 11; ++i) {
        if (f->enabled[i]) return 1;
        bt_press(s, BT_KEY_CENTRE);
        bt_press(s, BT_KEY_RIGHT);
        bt_press(s, BT_KEY_SOFT_LEFT);
        if (i == 1 || i == 6) {
            if (f->enabled[i] || bt_top(&c->stack)->screen != BT_COST) return 1;
            bt_press(s, BT_KEY_CENTRE);
        }
        if (f->rule != i || f->days[i] != 1 || !f->enabled[i]) return 1;
        bt_press(s, BT_KEY_SOFT_LEFT);
        if (f->enabled[i]) return 1;
        bt_press(s, BT_KEY_SOFT_RIGHT);
        bt_press(s, BT_KEY_DOWN);
    }
    bt_press(s, BT_KEY_END);
    bt_sim_demo(s, 4);
    if (c->torch || f->runs) return 1;
    bt_sim_step(s, s->clock+8000, 0, 0);
    if (c->stack.depth) return 1;
    f->enabled[2] = true;
    bt_sim_demo(s, 4);
    if (!c->torch || !f->light || f->runs != 1) return 1;
    bt_sim_step(s, f->light, 0, 0);
    if (c->torch || c->stack.depth) return 1;
    puts("One quiet hour, 6 mode expiries with alarm/SOS/alert, 11 routines, torch timeout: OK");
    return 0;
}

static int bt_check_web(bt_sim *s) {
    bt_core *c = s->core;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_4);
    bt_press(s, BT_KEY_1);
    if (bt_top(&c->stack)->screen != BT_SERVER || c->web.chosen) return 1;
    bt_press(s, BT_KEY_1);
    if (bt_top(&c->stack)->screen != BT_PAIR) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(&c->stack)->screen != BT_LOADING) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (c->web.due || bt_top(&c->stack)->screen != BT_WEB) return 1;
    bt_press(s, BT_KEY_1);
    bt_sim_step(s, s->clock+900, 0, 0);
    bt_view *v = bt_top(&c->stack);
    if (v->screen != BT_PAGE) return 1;
    bt_press(s, BT_KEY_RIGHT);
    bt_press(s, BT_KEY_DOWN);
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_DOWN);
    if (v->focus != 3 || !c->web.text || (c->ui.l.small && !c->web.scroll)) return 1;
    bt_press(s, BT_KEY_LEFT);
    bt_press(s, BT_KEY_UP);
    if (v->focus != 1) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(&c->stack)->screen != BT_LINK) return 1;
    bt_press(s, BT_KEY_SOFT_RIGHT);
    bt_press(s, BT_KEY_SOFT_RIGHT);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_STAR);
    bt_press(s, BT_KEY_HASH);
    if (strlen(c->web.address.text) != 8) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_sim_step(s, s->clock+900, 0, 0);
    if (*c->web.address.text || bt_top(&c->stack)->screen != BT_WEB_ERROR) return 1;
    bt_press(s, BT_KEY_END);
    puts("Offline Web: choice, pair, stop, four arrows, link, text, shortcuts and error OK");
    return 0;
}

static void bt_report(void *ctx, bt_check_result result, const char *what) {
    int *counts = ctx;
    ++counts[result];
    if (result == BT_CHECK_FAIL) fprintf(stderr, "failed: %s\n", what);
}

int main(void) {
    for (int small = 0; small <= 1; ++small) {
        bt_sim *s = bt_sim_open(small ? 128 : 240, small ? 160 : 320);
        if (!s) return 1;
        int counts[3] = {0};
        if (bt_port_check(&s->port, bt_report, counts)) return 1;
        printf("sim %d: %d passed, %d failed, %d skipped\n", s->port.device.width,
               counts[0], counts[1], counts[2]);
        if (counts[2] != 2) return 1;
        bt_sim_step(s, 0, BT_KEY_CENTRE, 0);
        bt_sim_step(s, 100, BT_KEY_CENTRE, 1);
        bt_view *view = bt_top(&s->core->stack);
        if (view->screen != BT_MENU || view->focus != 4) return 1;
        s->pixels = 0;
        bt_sim_step(s, 200, BT_KEY_RIGHT, 0);
        bt_sim_step(s, 300, BT_KEY_RIGHT, 1);
        if (view->focus != 5) return 1;
        bt_layout l = s->core->ui.l;
        if (!s->pixels || s->pixels > (unsigned)(l.w * (l.th + (small ? l.status : 0)))) return 1;
        bt_sim_step(s, 400, BT_KEY_SOFT_RIGHT, 0);
        bt_sim_step(s, 500, BT_KEY_SOFT_RIGHT, 1);
        if (bt_top(&s->core->stack)->screen != BT_HOME) return 1;
        bt_sim_start(s, 642, 2026, 12, 18, 250);
        bt_sim_step(s, s->clock + 300, 0, 0);
        if (s->core->painted.screen != BT_HOME || bt_check_calls(s)) return 1;
        if (bt_check_messages(s)) return 1;
        if (bt_check_money(s)) return 1;
        if (bt_check_typing(s)) return 1;
        if (bt_check_clock(s)) return 1;
        if (bt_check_safety(s)) return 1;
        if (bt_check_modes(s)) return 1;
        if (bt_check_web(s)) return 1;
        bt_sim_close(s);
    }
    return 0;
}
