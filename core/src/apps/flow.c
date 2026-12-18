/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include <stdio.h>

static const char *const bt_pages[] = {
    [BT_QUIET] = BT_STR_QUIET_TITLE, [BT_MODES] = BT_STR_MODES_TITLE,
    [BT_WHILE] = BT_STR_QUIET_LIST, [BT_ROUTINES] = BT_STR_ROUTINES_TITLE,
    [BT_WHEN] = BT_STR_FLOW_WHEN, [BT_COST] = BT_STR_FLOW_PREVIEW,
    [BT_REPLY_VIEW] = BT_STR_FLOW_PREVIEW, [BT_HISTORY] = BT_STR_ROUTINES_RAN,
    [BT_REPEAT_OFFER] = BT_STR_ROUTINES_SUGGEST, [BT_POWER_CUT] = BT_STR_NEXT_CHARGING_STOPPED,
    [BT_NEXT] = BT_STR_FLOW_STEPS, [BT_AFTER] = BT_STR_FLOW_AFTER,
    [BT_SAY] = BT_STR_NEXT_SAVE_VOICE, [BT_REMIND_AT] = BT_STR_FLOW_SET,
    [BT_VOICE_AT] = BT_STR_FLOW_VOICE, [BT_MORNING_VIEW] = BT_STR_FLOW_MORNING,
    [BT_MEANING] = BT_STR_FLOW_MEANING
};
static const char *const bt_days[] = {BT_STR_FLOW_EVERY, BT_STR_FLOW_WEEK, BT_STR_FLOW_WEEKEND};
static const char *const bt_quiet_items[] = {
    BT_STR_QUIET_ONE_HOUR, BT_STR_QUIET_AFTER_PRAYER, BT_STR_QUIET_MY_ALARM, BT_STR_QUIET_OTHERS
};
static const char *const bt_next_items[] = {
    BT_STR_FLOW_AFTER, BT_STR_FLOW_SET, BT_STR_FLOW_VOICE, BT_STR_FLOW_MORNING,
    BT_STR_FLOW_MEANING, BT_STR_FLOW_PREVIEW
};
static const char *const bt_after[] = {BT_STR_NEXT_SAVE_VOICE, BT_STR_FLOW_NAME, BT_STR_KEY_BLOCK};

const char *bt_flow_name(bt_core *c, bt_view v) {
    if (v.screen == BT_PRAYER) return bt_mode_names[1];
    if (v.screen == BT_DURATION) return bt_mode_names[c->flow.edit];
    if (v.screen == BT_RULE) return bt_routine_names[c->flow.rule];
    return bt_pages[v.screen];
}

void bt_flow_home(bt_core *c) {
    bt_flow *f = &c->flow;
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    char end[16], line[64];
    bt_time_text(end, (642+f->end/60000)%1440);
    snprintf(line, sizeof(line), bt_local(ui->canvas.text, BT_STR_FLOW_UNTIL),
             bt_local(ui->canvas.text, bt_mode_names[f->mode]), end);
    int y = l->status+l->home_clock;
    bt_row(ui, y, line, NULL, (bt_icon){0}, false, false);
    snprintf(line, sizeof(line), bt_local(ui->canvas.text, BT_STR_FLOW_CALLS), f->missed);
    if (l->home_rows > 1)
        bt_row(ui, y+l->home_row, line, NULL, (bt_icon){0}, f->missed > 0, false);
    if (l->home_rows > 2)
        bt_row(ui, y+2*l->home_row, BT_STR_FLOW_NO_TEXT, NULL, (bt_icon){0}, false, false);
    bt_softkeys(ui, BT_STR_KEY_TORCH, BT_STR_KEY_MENU, BT_STR_FLOW_RING);
}

static void bt_start_mode(bt_core *c, int mode, int minutes, bool automatic) {
    bt_flow *f = &c->flow;
    if (automatic && f->mode) return;
    if (!f->mode) f->missed = 0;
    f->mode = mode;
    f->end = mode ? c->port->sys.now_ms(c->port->ctx)+minutes*60000u : 0;
    if (!automatic) {
        c->stack.depth = 0;
        if (!mode && f->missed) bt_push(&c->stack, BT_WHILE, 0);
    }
}

static void bt_light_for_two(bt_core *c) {
    const bt_port *p = c->port;
    if (c->torch || !(p->device.caps & BT_CAP_TORCH) || !p->misc.torch) return;
    if (p->misc.torch(p->ctx, true) == BT_OK) {
        c->torch = true;
        c->flow.light = c->day.now+120000;
    }
}

void bt_offer(bt_core *c, int screen, int focus) {
    bt_flow *f = &c->flow;
    if (f->offer && bt_top(&c->stack)->screen == f->offer_page) bt_pop(&c->stack);
    f->offer = 0;
    if (bt_push(&c->stack, screen, focus)) {
        f->offer_page = screen;
        f->offer = c->port->sys.now_ms(c->port->ctx)+8000;
    }
}

/* Only local simulator controls can generate these three events. Incoming
 * calls and messages never enter this path. No reply or audio is produced. */
void bt_flow_event(bt_core *c, int screen) {
    bt_flow *f = &c->flow;
    int i = screen == BT_PRAYER ? 0 : screen == BT_POWER_CUT ? 2 : 3;
    uint64_t now = c->port->sys.now_ms(c->port->ctx);
    bool run = f->enabled[i] && !f->paused && f->days[i] != 2 && now >= f->last[i];
    if (i == 0 && f->mode) run = false;
    if (i == 2 && c->torch) run = false;
    if (run) {
        f->last[i] = now+60000;
        if (f->runs == 11) {
            for (int j = 1; j < 11; ++j) f->log[j-1] = f->log[j];
            --f->runs;
        }
        f->log[f->runs++] = i;
        if (i == 0) bt_start_mode(c, 1, 20, true);
        if (i == 2) bt_light_for_two(c);
    }
    if (i == 3 && !run) return;
    bt_offer(c, screen, run);
}

static int bt_list_items(bt_flow *f, int page, const char *const **items, const char **log) {
    switch (page) {
    case BT_QUIET: *items = bt_quiet_items; return 4;
    case BT_MODES: *items = bt_mode_names; return 7;
    case BT_ROUTINES: *items = bt_routine_names; return 11;
    case BT_WHEN: *items = bt_days; return 3;
    case BT_NEXT: *items = bt_next_items; return 6;
    case BT_AFTER: *items = bt_after; return 3;
    case BT_HISTORY:
        for (int i = 0; i < f->runs; ++i) log[i] = bt_routine_names[f->log[f->runs-i-1]];
        *items = log;
        return f->runs;
    default: return 0;
    }
}

void bt_flow_draw(bt_core *c, bt_view v) {
    bt_flow *f = &c->flow;
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    int page = v.screen, i = v.focus, r = f->rule;
    const char *left = NULL, *middle = BT_STR_KEY_OPEN, *right = BT_STR_KEY_BACK;
    const char *text = NULL, *hint = NULL, *log[11], *const *items = NULL;
    const char *title = bt_flow_name(c, v);
    if (page == BT_RULE) title = BT_STR_ROUTINES_TITLE;
    if (page == BT_WHILE) title = BT_STR_MENU_CALLS;
    int n = bt_list_items(f, page, &items, log);
    char line[128];
    bt_page_title(ui, title, NULL);
    if (n) {
        if (page == BT_ROUTINES) {
            left = f->paused ? BT_STR_FLOW_RESUME : BT_STR_FLOW_PAUSE;
            hint = f->paused ? BT_STR_FLOW_PAUSED :
                   f->enabled[i] ? BT_STR_DAY_ON : BT_STR_DAY_OFF;
        }
        if (page == BT_MODES) left = i ? BT_STR_KEY_EDIT : NULL;
        if (page == BT_MODES || page == BT_QUIET) middle = BT_STR_KEY_START;
        if (page == BT_WHEN) middle = BT_STR_KEY_SAVE;
        if (page == BT_HISTORY) middle = NULL;
        bt_list_draw(ui, items, n, i, hint ? l->home_row : 0);
    } else switch (page) {
    case BT_DURATION:
        snprintf(line, sizeof(line), bt_local(ui->canvas.text, BT_STR_FLOW_MINUTES), i);
        bt_readout(ui, line, BT_STR_FLOW_DURATION);
        middle = BT_STR_KEY_SAVE;
        break;
    case BT_RULE:
        text = bt_sentences[r];
        left = f->enabled[r] ? BT_STR_DAY_OFF : BT_STR_DAY_ON;
        middle = BT_STR_KEY_CHANGE;
        snprintf(line, sizeof(line), "< %s >", bt_local(ui->canvas.text, bt_days[f->days[r]]));
        hint = line;
        break;
    case BT_COST:
        text = BT_STR_FLOW_COST;
        middle = BT_STR_KEY_YES;
        right = BT_STR_KEY_CANCEL;
        break;
    case BT_REPLY_VIEW:
        text = i ? BT_STR_FLOW_LINE2 : BT_STR_FLOW_LINE;
        hint = BT_STR_DAY_PICK;
        middle = BT_STR_KEY_SAVE;
        break;
    case BT_WHILE:
        text = f->missed ? (c->calls.recent == 3 ? BT_STR_DEMO_STRANGER :
                            BT_STR_DEMO_CALLER) : BT_STR_FLOW_NONE;
        hint = BT_STR_FLOW_NO_TEXT;
        middle = f->missed ? BT_STR_MENU_CALLS : BT_STR_KEY_DONE;
        break;
    case BT_HISTORY: text = BT_STR_FLOW_EMPTY; middle = NULL; break;
    case BT_PRAYER:
        text = i ? bt_sentences[0] : BT_STR_FLOW_PRAYER;
        middle = i ? BT_STR_KEY_OK : BT_STR_KEY_START;
        break;
    case BT_POWER_CUT:
        text = BT_STR_FLOW_CUT;
        if (f->light) hint = BT_STR_FLOW_TORCH;
        else if (!c->torch && (c->port->device.caps & BT_CAP_TORCH)) left = BT_STR_KEY_TORCH;
        middle = BT_STR_KEY_OK;
        break;
    case BT_REPEAT_OFFER:
        text = BT_STR_FLOW_REPEAT;
        left = BT_STR_KEY_NEVER;
        middle = BT_STR_KEY_YES;
        right = BT_STR_KEY_NOT_NOW;
        break;
    case BT_SAY:
        text = i ? BT_STR_DAY_MOCK : BT_STR_FLOW_SAY;
        middle = i ? BT_STR_KEY_DONE : BT_STR_DAY_RECORD;
        break;
    case BT_REMIND_AT: text = BT_STR_NEXT_REMIND; middle = BT_STR_KEY_SAVE; break;
    case BT_VOICE_AT: text = BT_STR_FLOW_REMINDER; middle = BT_STR_KEY_SAVE; break;
    case BT_MORNING_VIEW: text = BT_STR_FLOW_TODAY; break;
    case BT_MEANING:
        text = i ? BT_STR_FLOW_ARRIVED : BT_STR_HOME_MISSED;
        hint = BT_STR_DAY_PICK;
        middle = BT_STR_KEY_SAVE;
        break;
    }
    int bottom = l->h-l->softkey;
    if (hint) {
        bottom -= l->home_row;
        bt_label(ui, 0, bottom, l->w, l->home_row, l->sub, hint, BT_MIDDLE, BT_TEXT_SECONDARY);
    }
    if (text) bt_wrap(ui, l->status+l->title+l->gap, bottom, text,
                      l->small ? l->sub : l->row, BT_TEXT_PRIMARY, 0, true);
    bt_softkeys(ui, left, middle, right);
}

void bt_flow_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms) {
    bt_flow *f = &c->flow;
    bt_stack *s = &c->stack;
    int page = v->screen, r = f->rule;
    if (page == BT_HOME) {
        if (f->mode) bt_start_mode(c, 0, 0, false);
        else bt_push(s, BT_QUIET, 0);
        return;
    }
    if (action != BT_PRESS && action != BT_REPEAT) return;
    if (key == BT_KEY_END || key == BT_KEY_SOFT_RIGHT) {
        if (page == f->offer_page || key == BT_KEY_END) f->offer = 0;
        if (key == BT_KEY_END) {
            c->money = (bt_money){0};
            s->depth = 0;
        }
        else bt_pop(s);
        return;
    }
    bool left = key == BT_KEY_SOFT_LEFT, ok = key == BT_KEY_CENTRE;
    int step = key == BT_KEY_LEFT ? -1 : key == BT_KEY_RIGHT ? 1 : 0;
    const char *log[11], *const *items;
    int n = bt_list_items(f, page, &items, log);
    if (page == BT_ROUTINES && left) { f->paused = !f->paused; return; }
    if (page == BT_MODES && left && v->focus) {
        f->edit = v->focus;
        bt_push(s, BT_DURATION, f->duration[f->edit]);
        return;
    }
    if (n) {
        int i = bt_pick(&c->ui, v, n, page == BT_ROUTINES ? c->ui.l.home_row : 0, key, action);
        if (i < 0) return;
        if (page == BT_QUIET) {
            if (i == 3) { bt_push(s, BT_MODES, 0); return; }
            int minutes = i == 0 ? 60 : i == 1 ? 20 : 480;
            if (i == 2 && c->day.due[0] > ms) minutes = (c->day.due[0]-ms+59999)/60000;
            bt_start_mode(c, i == 0 ? 5 : i == 1 ? 1 : 2, minutes, false);
        } else if (page == BT_MODES) bt_start_mode(c, i, f->duration[i], false);
        else if (page == BT_ROUTINES) {
            f->rule = i;
            bt_push(s, BT_RULE, 0);
        } else if (page == BT_WHEN) {
            f->days[r] = i;
            bt_pop(s);
        } else if (page == BT_NEXT) {
            const int dest[] = {BT_AFTER, BT_REMIND_AT, BT_VOICE_AT, BT_MORNING_VIEW,
                                BT_MEANING, BT_REPLY_VIEW};
            bt_push(s, dest[i], i == 4 ? f->arrived : i == 5 && f->alternate);
        } else if (page == BT_AFTER) {
            f->offer = 0;
            if (!i) bt_push(s, BT_SAY, 0);
            else if (i == 1) bt_push(s, BT_SAVE_NAME, 0);
            else { c->calls.blocked = true; bt_pop(s); }
        }
        return;
    }
    if (page == BT_DURATION) {
        if (step) v->focus = 1+bt_move(v->focus-1, step*5, 1440);
        if (ok) { f->duration[f->edit] = v->focus; bt_pop(s); }
    } else if (page == BT_RULE) {
        if (step) f->days[r] = bt_move(f->days[r], step, 3);
        if (left) {
            if (!f->enabled[r] && (r == 1 || r == 6)) bt_push(s, BT_COST, 0);
            else f->enabled[r] = !f->enabled[r];
        }
        if (ok) bt_push(s, BT_WHEN, f->days[r]);
    } else if (page == BT_REPLY_VIEW || page == BT_MEANING) {
        if (step) v->focus = !v->focus;
        if (ok) {
            if (page == BT_MEANING) f->arrived = v->focus;
            else f->alternate = v->focus;
            bt_pop(s);
        }
    } else if (page == BT_POWER_CUT && left && !c->torch) {
        bt_light_for_two(c);
        if (f->light && ++f->used == 3 && !f->asked) {
            f->asked = true;
            v->screen = f->offer_page = BT_REPEAT_OFFER;
            f->offer = ms+8000;
        }
    } else if (page == BT_SAY && ok && !v->focus) v->focus = 1;
    else if (ok || (page == BT_REPEAT_OFFER && left)) {
        if (page == BT_HISTORY) return;
        if (page == f->offer_page) f->offer = 0;
        int i = v->focus;
        bt_pop(s);
        if (page == BT_COST) f->enabled[r] = true;
        if (page == BT_PRAYER && !i) bt_start_mode(c, 1, 20, false);
        if (page == BT_REPEAT_OFFER && ok) f->enabled[2] = true;
        if (page == BT_WHILE && f->missed) bt_push(s, BT_LOG, 0);
        if (page == BT_MORNING_VIEW) bt_day_open(c, BT_REMINDER);
        if (page == BT_REMIND_AT || page == BT_VOICE_AT) {
            int minute = page == BT_REMIND_AT ? 990 : 1200;
            int delay = bt_move(minute, -642-(int)(ms/60000%1440), 1440);
            c->day.minute[1] = minute;
            c->day.voice_reminder = page == BT_VOICE_AT;
            c->day.due[1] = ms-ms%60000+(delay ? delay : 1440)*60000u;
        }
    }
}

uint32_t bt_flow_tick(bt_core *c, uint64_t now, uint32_t next) {
    bt_flow *f = &c->flow;
    bt_stack *s = &c->stack;
    bool home = !s->depth && !c->calls.state && !c->day.ringing && !c->safe.alert && !c->safe.sos;
    if (home && !f->home && f->visits < BT_HINT_TIMES) {
        ++f->visits;
        f->hint = now+BT_HINT_S*1000;
    }
    f->home = home;
    if (!home) f->hint = 0;
    if (f->end && now >= f->end) {
        f->mode = 0;
        f->end = 0;
        if (home && f->missed) bt_push(s, BT_WHILE, 0);
        c->redraw = true;
    }
    if (f->light && now >= f->light) {
        if (c->torch && c->port->misc.torch(c->port->ctx, false) == BT_OK) c->torch = false;
        f->light = 0;
        c->redraw = true;
    }
    if (f->offer && now >= f->offer) {
        if (bt_top(s)->screen == f->offer_page) {
            bt_pop(s);
            for (unsigned i = 0; i < sizeof(c->keys.held)/sizeof(bt_held); ++i)
                c->keys.held[i] = (bt_held){0};
        }
        f->offer = 0;
        c->redraw = true;
    }
    if (f->hint && now >= f->hint) { f->hint = 0; c->redraw = true; }
    uint64_t due[] = {f->hint, f->offer, f->end, f->light};
    for (int i = 0; i < 4; ++i)
        if (due[i] && due[i]-now < next) next = due[i]-now;
    if (home && next > 60000-now%60000) next = 60000-now%60000;
    return next;
}
