/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include <stdio.h>
#include <string.h>

static const char *const bt_settings[] = {
    BT_STR_DEMO_ABOUT, BT_STR_SAFE_COLOURS, BT_STR_SAFE_LANGUAGE, BT_STR_SAFE_GUARD,
    BT_STR_SAFE_PEOPLE, BT_STR_SAFE_SIZE, BT_STR_LOOK_NIGHT, BT_STR_SAFE_QUICK,
    BT_STR_SAFE_LOCK, BT_STR_SAFE_LICENCES, BT_STR_LOOK_SKY, BT_STR_MODES_TITLE,
    BT_STR_ROUTINES_TITLE, BT_STR_FLOW_INTRO
};
static const char *const bt_licences[] = {
    BT_STR_SAFE_CORE, BT_STR_SAFE_SHAPE, BT_STR_SAFE_FONT, BT_STR_SAFE_ART,
    BT_STR_SAFE_WORDS, BT_STR_SAFE_RASTER
};
static const char *const bt_sky_names[] = {
    BT_STR_SAFE_NIGHT, BT_STR_SAFE_DAWN, BT_STR_SAFE_MORNING, BT_STR_SAFE_DAY, BT_STR_SAFE_DUSK
};

static int bt_length(int screen) {
    if (screen == BT_SETTINGS) return sizeof(bt_settings)/sizeof(*bt_settings);
    if (screen == BT_COLOURS || screen == BT_LICENCES) return 6;
    if (screen == BT_SKY_VIEW) return 5;
    return 2;
}

const char *bt_safe_name(bt_core *c, int screen) {
    if (c->safe.alert) return BT_STR_SAFE_ALERT;
    if (c->safe.sos || c->safe.hint) return BT_STR_SAFE_SOS;
    if (screen == BT_SETTINGS) return BT_STR_MENU_SETTINGS;
    if (screen == BT_SETUP) return BT_STR_FLOW_INTRO;
    if (screen == BT_UNLOCK) return BT_STR_SAFE_LOCK;
    return bt_settings[screen-BT_COLOURS+1];
}

void bt_list_draw(bt_ui *ui, const char *const *items, int n, int focus, int reserved) {
    const bt_layout *l = &ui->l;
    int rows = (l->list-reserved)/l->home_row;
    if (rows < 1) rows = 1;
    if (rows > 9) rows = 9;
    int first = focus/rows*rows;
    for (int i = first; i < n && i < first+rows; ++i) {
        char line[128];
        snprintf(line, sizeof(line), "%d  %s", i-first+1, bt_local(ui->canvas.text, items[i]));
        bt_row(ui, l->status+l->title+(i-first)*l->home_row, line, NULL,
               (bt_icon){0}, false, i == focus);
    }
}

int bt_pick(bt_ui *ui, bt_view *v, int n, int reserved, bt_key key, bt_action action) {
    if (key < '1' || key > '9') return bt_choice(v, key, n, action);
    int rows = (ui->l.list-reserved)/ui->l.home_row;
    if (rows < 1) rows = 1;
    if (rows > 9) rows = 9;
    int digit = key-'1', i = v->focus/rows*rows+digit;
    if (digit >= rows || i >= n) return -1;
    return v->focus = i;
}

static void bt_danger(bt_core *c, const char *title) {
    bt_safe *s = &c->safe;
    bt_ui panel = c->ui;
    bt_layout *l = &panel.l;
    panel.color[BT_BG_SCREEN] = panel.color[BT_BG_DANGER];
    panel.color[BT_TEXT_PRIMARY] = bt_rgb(BT_DAY_TEXT_ON_STAGE);
    bt_clear_screen(&panel);
    bt_status(&panel, false, title, BT_STR_DEMO_CLOCK);
    int y = l->status+l->gap;
    const char *text = BT_STR_SOS_KEEP;
    if (s->alert) text = BT_STR_SAFE_STORM;
    else if (s->sos == 2) text = BT_STR_SAFE_DONE;
    else if (s->sos == 1) {
        char number[16];
        snprintf(number, sizeof(number), "%d", s->seconds);
        bt_label(&panel, 0, y, l->w, l->amount.px+l->gap, l->amount, number,
                 BT_MIDDLE, BT_TEXT_PRIMARY);
        y += l->amount.px+l->gap;
        text = s->value[BT_PEOPLE] ? BT_STR_SAFE_COUNT : BT_STR_SAFE_ONE;
    }
    bt_wrap(&panel, y, l->h-l->softkey, text, s->alert ? l->row : l->sub,
            BT_TEXT_PRIMARY, 0, true);
    if (s->alert || s->sos == 2) bt_softkeys(&panel, NULL, BT_STR_KEY_OK, NULL);
    else bt_softkeys(&panel, NULL, NULL, BT_STR_KEY_CANCEL);
    c->ui.canvas = panel.canvas;
}

static void bt_apply(bt_core *c, int index, bt_ui *ui) {
    bt_theme t;
    unsigned ink = index < 0 ? c->brand.ink : bt_pairs[index][0];
    unsigned mark = index < 0 ? c->brand.mark : bt_pairs[index][1];
    if (bt_derive(&t, ink, mark) != BT_ACCEPT) return;
    bt_palette(ui, &t, c->safe.value[BT_NIGHT_VIEW]);
    if (!c->safe.value[BT_NIGHT_VIEW])
        ui->sky = bt_rgb(bt_tint(ink, mark, c->safe.value[BT_SKY_VIEW]));
}

void bt_large(bt_core *c, bool large) {
    c->safe.value[BT_SIZE_VIEW] = large;
    bt_layout *l = &c->ui.l;
    bt_layout_init(l, l->w, l->h);
    if (large) {
        int step = l->small ? 2 : 4;
        l->row.px += step;
        l->sub.px += step;
        l->meta.px += step/2;
        l->heading.px += step;
        l->soft.px += step/2;
        l->centre.px += step/2;
        l->row_two += 2*step;
    }
    c->painted.screen = -1;
}

void bt_language(bt_core *c, int language) {
    if (language < 0 || language >= 16) return;
    bt_translate(c->ui.canvas.text, language == 1 ? bt_bangla :
                 language ? c->preview[language-2] : NULL);
    c->safe.value[BT_LANGUAGE] = language;
    c->painted.screen = -1;
}

void bt_safe_draw(bt_core *c, bt_view v) {
    bt_safe *s = &c->safe;
    const char *title = bt_safe_name(c, v.screen);
    if (s->alert || s->sos || s->hint) { bt_danger(c, title); return; }
    bt_ui copy = c->ui;
    bt_layout *l = &copy.l;
    int i = v.focus, page = v.screen;
    if (page == BT_COLOURS) bt_apply(c, i, &copy);
    bt_clear_screen(&copy);
    bt_page_title(&copy, title, NULL);
    const char *key = BT_STR_KEY_SAVE;
    if (page == BT_SETUP || page == BT_LANGUAGE) {
        const char *languages[] = {BT_STR_SAFE_ENGLISH, BT_STR_WRITE_LANGUAGE};
        bt_list_draw(&copy, c->languages ? c->languages : languages, c->languages ? 16 : 2, i, 0);
        key = BT_STR_KEY_CHOOSE;
    } else if (page == BT_SETTINGS || page == BT_LICENCES) {
        bt_list_draw(&copy, page == BT_SETTINGS ? bt_settings : bt_licences,
                     bt_length(page), i, 0);
        key = page == BT_SETTINGS ? BT_STR_KEY_OPEN : NULL;
    } else if (page == BT_SKY_VIEW || page == BT_COLOURS) {
        if (page == BT_SKY_VIEW)
            copy.sky = bt_rgb(bt_tint(c->brand.ink, c->brand.mark, i));
        bt_clock(&copy, BT_STR_DEMO_CLOCK, page == BT_COLOURS ? bt_pair_names[i] :
                 bt_sky_names[i], BT_STR_DEMO_SUNRISE, BT_STR_DEMO_SUNSET);
        bt_label(&copy, 0, l->h-l->softkey-l->home_row, l->w, l->home_row,
                 l->sub, BT_STR_DAY_PICK, BT_MIDDLE, BT_TEXT_PRIMARY);
    } else if (page == BT_UNLOCK) {
        bt_wrap(&copy, l->status+l->title+l->gap, l->h-l->softkey, BT_STR_SAFE_DEMO,
                l->row, BT_TEXT_PRIMARY, 0, true);
        key = BT_STR_KEY_OPEN;
    } else {
        const char *value = i ? BT_STR_DAY_ON : BT_STR_DAY_OFF;
        const char *info = BT_STR_DAY_SAMPLE;
        switch (page) {
        case BT_GUARD_VIEW:
            value = i ? BT_STR_SAFE_LONG : BT_STR_SAFE_SHORT;
            info = BT_STR_SAFE_ALWAYS;
            break;
        case BT_PEOPLE: value = i ? BT_STR_SAFE_TWO : BT_STR_DEMO_CALLER; break;
        case BT_SIZE_VIEW: value = i ? BT_STR_SAFE_LARGE : BT_STR_SAFE_REGULAR; break;
        case BT_QUICK: value = i ? BT_STR_MENU_MESSAGES : BT_STR_MENU_MONEY; break;
        case BT_LOCK_VIEW: info = BT_STR_SAFE_APPS; break;
        default: break;
        }
        bt_readout(&copy, value, BT_STR_DAY_PICK);
        bt_label(&copy, 0, l->status+l->title, l->w, l->home_row, l->meta,
                 info, BT_MIDDLE, BT_TEXT_SECONDARY);
    }
    bt_softkeys(&copy, NULL, key, BT_STR_KEY_BACK);
    c->ui.canvas = copy.canvas;
}

void bt_safe_open(bt_core *c, int page) {
    if (c->safe.value[BT_LOCK_VIEW] && (page == BT_MONEY || page == BT_INBOX))
        bt_push(&c->stack, BT_UNLOCK, page);
    else bt_push(&c->stack, page, 0);
}

static bool bt_five(bt_core *c) {
    for (unsigned i = 0; i < sizeof(c->keys.held)/sizeof(bt_held); ++i)
        if (c->keys.held[i].key == BT_KEY_5) return true;
    return false;
}

bool bt_safe_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms) {
    bt_safe *s = &c->safe;
    int page = v->screen;
    bool typing = page == BT_WRITE || page == BT_FORM || page == BT_PIN || page == BT_ADDRESS ||
                  page == BT_NOTES || page == BT_SAVE_NAME || page == BT_CALC || page == BT_DIAL;
    bool ok = key == BT_KEY_CENTRE && action == BT_PRESS;
    bool back = action == BT_PRESS && (key == BT_KEY_SOFT_RIGHT || key == BT_KEY_END);
    if (s->alert) {
        if (ok) {
            s->alert = false;
            if (s->sos == 1) s->until = ms+s->seconds*1000;
        }
    } else if (s->sos || (s->hint && back)) {
        if (back || (ok && s->sos == 2)) {
            s->sos = 0;
            s->hint = false;
            s->teach = 0;
            memset(c->keys.held, 0, sizeof(c->keys.held));
        }
    } else if (!typing && !c->calls.state && key == BT_KEY_5 && action == BT_HOLD) {
        s->teach = ms+1000-BT_HOLD_MS;
    } else if (!typing && !c->calls.state && action == BT_SOS && s->teach) {
        s->sos = 1;
        s->seconds = BT_SOS_COUNTDOWN_S;
        s->until = ms+1000*BT_SOS_COUNTDOWN_S;
        s->teach = 0;
        s->hint = false;
    } else if (s->hint) return true;
    else if (c->calls.state || c->day.ringing) return false;
    else if (page == BT_HOME && key == BT_KEY_2 && action == BT_HOLD)
        bt_safe_open(c, s->value[BT_QUICK] ? BT_INBOX : BT_MONEY);
    else if (page == BT_INBOX && key == BT_KEY_HASH && action == BT_PRESS && s->saved)
        s->alert = true;
    else if (page < BT_SETTINGS || page > BT_UNLOCK) return false;
    else if (back) {
        if (key == BT_KEY_END) c->stack.depth = 0;
        else bt_pop(&c->stack);
    } else if (action == BT_PRESS || action == BT_REPEAT) {
        if (page == BT_SETTINGS || page == BT_LICENCES) {
            int i = bt_pick(&c->ui, v, bt_length(page), 0, key, action);
            if (i < 0 || page == BT_LICENCES) return true;
            if (i == 11 || i == 12) bt_push(&c->stack, i == 11 ? BT_MODES : BT_ROUTINES, 0);
            else {
                int id = i == 13 ? BT_SETUP : i ? BT_COLOURS+i-1 : BT_ABOUT;
                bt_push(&c->stack, id, s->value[id == BT_SETUP ? BT_LANGUAGE : id]);
            }
        } else if (page == BT_UNLOCK) {
            if (ok) *v = (bt_view){v->focus, 0};
        } else if ((page == BT_SETUP || page == BT_LANGUAGE) &&
                   bt_pick(&c->ui, v, c->languages ? 16 : 2, 0, key, action) < 0) return true;
        else if (key == BT_KEY_LEFT || key == BT_KEY_RIGHT)
            v->focus = bt_move(v->focus, key == BT_KEY_RIGHT ? 1 : -1, bt_length(page));
        else if (ok || page == BT_SETUP || page == BT_LANGUAGE) {
            if (page == BT_SETUP) page = BT_LANGUAGE;
            s->value[page] = v->focus;
            if (page == BT_COLOURS) s->chosen = true;
            if (page == BT_COLOURS || page == BT_NIGHT_VIEW || page == BT_SKY_VIEW)
                bt_apply(c, s->chosen ? s->value[BT_COLOURS] : -1, &c->ui);
            if (page == BT_SIZE_VIEW) bt_large(c, v->focus);
            if (page == BT_LANGUAGE) {
                bt_language(c, v->focus);
                for (int j = 0; j < 3; ++j) {
                    bt_draft *d = &c->messages.drafts[j];
                    if (!*d->text && !*d->input) d->bangla = v->focus == 1;
                }
            }
            bt_pop(&c->stack);
        }
    }
    return true;
}

uint32_t bt_safe_tick(bt_core *c, uint64_t now, uint32_t next) {
    bt_safe *s = &c->safe;
    if (s->teach) {
        if (!bt_five(c) || c->calls.state) {
            s->teach = 0;
            s->hint = false;
            c->redraw = true;
        } else if (now >= s->teach) {
            if (!s->hint) c->redraw = true;
            s->hint = true;
        } else if (s->teach-now < next) next = s->teach-now;
    }
    if (s->sos == 1 && !s->alert) {
        if (now >= s->until) {
            s->sos = 2;
            c->redraw = true;
        } else {
            int left = (int)((s->until-now+999)/1000);
            if (left != s->seconds) c->redraw = true;
            s->seconds = left;
            unsigned delay = (s->until-now-1)%1000+1;
            if (delay < next) next = delay;
        }
    }
    return next;
}
