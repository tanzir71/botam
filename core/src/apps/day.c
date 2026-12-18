/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include "icons.h"
#include <stdio.h>
#include <string.h>

static const char *const bt_titles[] = {
    [BT_CLOCK] = BT_STR_MENU_CLOCK, [BT_ALARM_EDIT] = BT_STR_DAY_ALARM,
    [BT_REMINDER] = BT_STR_DAY_REMIND, [BT_TIMER] = BT_STR_DAY_TIMER,
    [BT_PRAYERS] = BT_STR_DAY_PRAYERS, [BT_AUDIO] = BT_STR_MENU_MUSIC,
    [BT_RADIO] = BT_STR_DAY_RADIO, [BT_CARD] = BT_STR_DAY_CARD,
    [BT_TOOLS] = BT_STR_MENU_TOOLS, [BT_VOICE] = BT_STR_DAY_VOICE,
    [BT_SAVE_NAME] = BT_STR_FLOW_NAME,
    [BT_CALC] = BT_STR_DAY_CALC, [BT_NOTES] = BT_STR_DAY_NOTES,
    [BT_HOTSPOT] = BT_STR_DAY_HOTSPOT, [BT_LIGHT_STATE] = BT_STR_KEY_TORCH,
    [BT_ROUTINES] = BT_STR_ROUTINES_TITLE, [BT_NEXT] = BT_STR_FLOW_STEPS,
    [BT_HISTORY] = BT_STR_FLOW_LOG, [BT_MODES] = BT_STR_MODES_TITLE
};

static const int bt_clock_items[] = {BT_ALARM_EDIT, BT_REMINDER, BT_TIMER, BT_PRAYERS, 0};
static const int bt_media[] = {BT_RADIO, BT_CARD, 0};
static const int bt_tools[] = {
    BT_LIGHT_STATE, BT_ROUTINES, BT_VOICE, BT_CALC, BT_NOTES, BT_HOTSPOT,
    BT_MODES, BT_NEXT, BT_HISTORY, 0
};

static const int *bt_items(bt_core *c, int page) {
    if (page == BT_CLOCK) return bt_clock_items;
    if (page == BT_AUDIO) return bt_media;
    if (page == BT_TOOLS)
        return bt_tools + (!(c->port->device.caps & BT_CAP_TORCH) || !c->port->misc.torch);
    return NULL;
}

const char *bt_day_name(bt_core *c, int screen) {
    if (c->day.ringing) return bt_titles[BT_ALARM_EDIT+c->day.ringing-1];
    return bt_titles[screen];
}

void bt_time_text(char out[16], int minute) {
    snprintf(out, 16, "%d:%02d", minute/60, minute%60);
}

void bt_day_open(bt_core *c, int screen) {
    bt_day *d = &c->day;
    if (screen == BT_LIGHT_STATE) {
        const bt_port *p = c->port;
        if (!p->misc.torch || p->misc.torch(p->ctx, !c->torch) != BT_OK) return;
        c->torch = !c->torch;
    }
    if (screen >= BT_ALARM_EDIT && screen <= BT_TIMER)
        d->edit = d->minute[screen-BT_ALARM_EDIT];
    bt_push(&c->stack, screen, 0);
}

static int bt_count(const int *items) {
    int n = 0;
    while (items[n]) ++n;
    return n;
}

static int bt_rows(const bt_layout *l) {
    int rows = l->list/l->home_row;
    return rows > 9 ? 9 : rows;
}

static void bt_day_list(bt_core *c, bt_view v, const int *items) {
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    int n = bt_count(items), rows = bt_rows(l);
    int first = v.focus/rows*rows;
    for (int i = first; i < n && i < first+rows; ++i) {
        char line[96], time[16];
        int id = items[i], slot = id-BT_ALARM_EDIT;
        snprintf(line, sizeof(line), "%d  %s", i-first+1, bt_local(ui->canvas.text, bt_titles[id]));
        const char *right = NULL;
        if (slot >= 0 && slot < 3) {
            bt_time_text(time, c->day.minute[slot]*(slot == 2 ? 60 : 1));
            right = c->day.due[slot] ? BT_STR_DAY_ON : time;
        }
        bt_row(ui, l->status+l->title+(i-first)*l->home_row, line, right,
               (bt_icon){0}, false, i == v.focus);
    }
    bt_softkeys(ui, NULL, BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
}

void bt_readout(bt_ui *ui, const char *value, const char *hint) {
    const bt_layout *l = &ui->l;
    int y = l->status+l->title+l->list/4;
    bt_style font = bt_width(ui->canvas.text, l->amount, value) > l->w-2*l->edge ?
                    l->heading : l->amount;
    if (bt_width(ui->canvas.text, font, value) > l->w) font = l->meta;
    bt_label(ui, 0, y, l->w, l->amount.px+l->gap, font, value, BT_MIDDLE, BT_TEXT_PRIMARY);
    y += l->amount.px+l->gap;
    bt_label(ui, 0, y, l->w, l->home_row, l->meta, hint, BT_MIDDLE, BT_TEXT_SECONDARY);
}

void bt_day_draw(bt_core *c, bt_view v) {
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    bt_day *d = &c->day;
    const char *title = bt_day_name(c, v.screen);
    bt_page_title(ui, title, NULL);
    char value[48];
    if (d->ringing) {
        bt_time_text(value, d->show_time);
        bt_readout(ui, value, d->ringing == 2 ?
                   (d->voice_reminder ? BT_STR_DAY_VOICE : BT_STR_DAY_MEDICINE) :
                   d->ringing == 3 ? BT_STR_DAY_TIMER : BT_STR_DAY_SHIFT);
        bt_label(ui, 0, l->h-l->softkey-l->status, l->w, l->status, l->meta,
                 BT_STR_DAY_SNOOZE, BT_MIDDLE, BT_TEXT_SECONDARY);
        bt_softkeys(ui, BT_STR_KEY_SNOOZE, BT_STR_KEY_STOP, NULL);
        return;
    }
    const int *items = bt_items(c, v.screen);
    if (items) { bt_day_list(c, v, items); return; }
    const char *left = NULL, *middle = NULL, *right = BT_STR_KEY_BACK;
    int i = v.screen-BT_ALARM_EDIT;
    if (i >= 0 && i < 3) {
        if (i == 2 && d->due[i]) {
            unsigned seconds = (unsigned)((d->due[i]-d->now+999)/1000);
            bt_time_text(value, seconds);
        } else bt_time_text(value, i == 2 ? d->edit*60 : d->edit);
        bt_readout(ui, value, i != 2 ? BT_STR_DAY_EDIT :
                   d->due[i] ? BT_STR_DAY_ON : BT_STR_DAY_PICK);
        if (d->due[i]) left = BT_STR_KEY_STOP;
        middle = i != 2 ? BT_STR_KEY_SAVE : d->due[i] ? NULL : BT_STR_KEY_START;
    } else if (v.screen == BT_RADIO || v.screen == BT_CARD) {
        int k = v.screen == BT_CARD;
        if (k) snprintf(value, sizeof(value), bt_local(ui->canvas.text, BT_STR_DAY_SONG), d->track+1);
        else snprintf(value, sizeof(value), "%d.%d", d->station/10, d->station%10);
        bt_readout(ui, value, k ? BT_STR_DAY_PICK : BT_STR_DAY_DIAL);
        middle = d->playing[k] ? BT_STR_DAY_PAUSE : BT_STR_DAY_PLAY;
        bt_label(ui, 0, l->status+l->title, l->w, l->status, l->meta, BT_STR_DAY_SILENT,
                 BT_MIDDLE, BT_TEXT_SECONDARY);
    } else if (v.screen == BT_PRAYERS || v.screen == BT_NOTES || v.screen == BT_SAVE_NAME) {
        bool note = v.screen != BT_PRAYERS;
        bt_draft *entry = v.screen == BT_SAVE_NAME ? &d->name : &d->note;
        bt_wrap(ui, l->status+l->title+l->gap, l->h-l->softkey,
                note ? entry->text : BT_STR_DAY_TIMES, l->sub, BT_TEXT_PRIMARY, 0, true);
        if (note) { middle = BT_STR_KEY_SAVE; if (*entry->text) right = BT_STR_KEY_DELETE; }
    } else if (v.screen == BT_CALC) {
        if (d->op) snprintf(value, sizeof(value), "%d %c %d", d->a, d->op, d->b);
        else snprintf(value, sizeof(value), "%d", d->a);
        bt_readout(ui, value, BT_STR_DAY_STARS);
        middle = BT_STR_KEY_OK;
        left = BT_STR_KEY_CLEAR;
    } else {
        bool voice = v.screen == BT_VOICE;
        bool on = voice ? d->voice : d->hotspot;
        bt_readout(ui, on ? BT_STR_DAY_ON : BT_STR_DAY_OFF,
                   voice ? BT_STR_DAY_MOCK : BT_STR_DAY_SAMPLE);
        middle = on ? BT_STR_KEY_STOP : voice ? BT_STR_DAY_RECORD : BT_STR_KEY_START;
    }
    bt_softkeys(ui, left, middle, right);
}

static void bt_calculate(bt_day *d, bt_key key) {
    int *number = d->op ? &d->b : &d->a;
    if (key >= '0' && key <= '9' && *number >= 0 && *number < 10000)
        *number = *number*10 + (int)key-'0';
    if (key == BT_KEY_STAR) d->op = d->op == '+' ? '-' : '+';
    if (key == BT_KEY_SOFT_LEFT) d->a = d->b = d->op = 0;
    if ((key == BT_KEY_HASH || key == BT_KEY_CENTRE) && d->op) {
        int result = d->a + (d->op == '+' ? d->b : -d->b);
        if (result >= -999999 && result <= 999999) d->a = result;
        d->b = d->op = 0;
    }
}

void bt_day_key(bt_core *c, bt_key key, bt_action action, uint64_t ms) {
    bt_view *v = bt_top(&c->stack);
    bt_day *d = &c->day;
    if (action != BT_PRESS && action != BT_REPEAT) return;
    if (d->ringing) {
        bool morning = d->ringing == 1 && key == BT_KEY_CENTRE;
        if (key != BT_KEY_CENTRE) d->due[d->ringing-1] = ms+600000;
        d->ringing = 0;
        if (morning) bt_flow_event(c, BT_MORNING_VIEW);
        return;
    }
    bool ok = key == BT_KEY_CENTRE;
    int step = key == BT_KEY_LEFT ? -1 : key == BT_KEY_RIGHT ? 1 : 0;
    const int *items = bt_items(c, v->screen);
    bool writing = v->screen == BT_NOTES || v->screen == BT_SAVE_NAME;
    bt_draft *entry = v->screen == BT_SAVE_NAME ? &d->name : &d->note;
    if (key == BT_KEY_END) c->stack.depth = 0;
    else if (key == BT_KEY_SOFT_RIGHT && writing && *entry->text) {
        entry->commit = 0;
        bt_erase(c->ui.canvas.text, c->ui.l.sub, entry->text);
    } else if (key == BT_KEY_SOFT_RIGHT) bt_pop(&c->stack);
    else if (items) {
        int n = bt_count(items), rows = bt_rows(&c->ui.l);
        int i = -1;
        if (key >= '1' && key <= '9') {
            int digit = key-'1';
            i = v->focus/rows*rows+digit;
            if (digit >= rows || i >= n) return;
            v->focus = i;
        } else i = bt_choice(v, key, n, action);
        if (i >= 0) bt_day_open(c, items[i]);
    } else if (v->screen >= BT_ALARM_EDIT && v->screen <= BT_TIMER) {
        int i = v->screen-BT_ALARM_EDIT;
        if (key == BT_KEY_SOFT_LEFT) d->due[i] = 0;
        else if (ok) {
            if (i == 2 && d->due[i]) return;
            d->minute[i] = d->edit;
            if (i == 1) d->voice_reminder = false;
            int delay = i == 2 ? d->edit : bt_move(d->edit, -642-(int)(ms/60000%1440), 1440);
            d->due[i] = ms+(delay ? delay : 1440)*60000u - (i == 2 ? 0 : ms%60000);
            bt_pop(&c->stack);
        } else if (i == 2) {
            if (!d->due[i]) d->edit = 1+bt_move(d->edit-1, step, 60);
        } else d->edit = bt_move(d->edit, key == '0' ? 60 : step, 1440);
    } else if (v->screen == BT_RADIO || v->screen == BT_CARD) {
        int k = v->screen == BT_CARD;
        if (ok) d->playing[k] = !d->playing[k];
        else if (k) d->track = bt_move(d->track, step, 5);
        else d->station = 875+bt_move(d->station-875, step, 206);
    } else if (writing) {
        if (ok) {
            entry->commit = 0;
            bt_pop(&c->stack);
        } else if (key >= '0' && key <= '9' && strlen(entry->text) < 32)
            bt_letter(entry, key-'0', ms);
    } else if (v->screen == BT_CALC) bt_calculate(d, key);
    else if (ok && v->screen == BT_HOTSPOT) d->hotspot = !d->hotspot;
    else if (ok && v->screen == BT_VOICE) {
        d->voice = !d->voice;
        if (!d->voice) bt_offer(c, BT_VOICE_AT, 0);
    }
    if (bt_top(&c->stack)->screen != BT_VOICE) d->voice = false;
}

uint32_t bt_day_tick(bt_core *c, uint64_t now, uint32_t next) {
    bt_day *d = &c->day;
    if (d->due[2] && bt_top(&c->stack)->screen == BT_TIMER) {
        if (now/1000 != d->now/1000) c->redraw = true;
        if (next > 1000) next = 1000;
    }
    if (now/60000 != d->now/60000 && !c->stack.depth) c->redraw = true;
    d->now = now;
    for (int i = 0; i < 3; ++i) {
        if (!d->due[i]) continue;
        if (d->due[i] > now) {
            if (d->due[i]-now < next) next = d->due[i]-now;
        } else if (!d->ringing) {
            d->ringing = i+1;
            d->show_time = (642+now/60000)%1440;
            d->due[i] = 0;
            memset(c->keys.held, 0, sizeof(c->keys.held));
            c->redraw = true;
        }
    }
    return next;
}
