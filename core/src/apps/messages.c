/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "icons.h"
#include "words.h"
#include <stdio.h>
#include <string.h>

enum { BT_SCAM = 3, BT_MESSAGES = 6 };
static const struct {
    const char *from, *body, *time;
    int contact;
    const uint8_t *icon;
} bt_mail[BT_MESSAGES] = {
    {BT_STR_DEMO_CALLER, BT_STR_MSG_AMMA, BT_STR_DEMO_WHEN, 0, bt_icon_user_22},
    {BT_STR_DEMO_RAHIM, BT_STR_MSG_RAHIM, BT_STR_DEMO_EARLIER, 1, bt_icon_user_22},
    {BT_STR_MSG_PROVIDER, BT_STR_MSG_RECEIVED, BT_STR_DEMO_MORNING, -1, bt_icon_wallet_22},
    {BT_STR_DEMO_STRANGER, BT_STR_MSG_SAMPLE, BT_STR_DEMO_DAY, -1, bt_icon_shield_warning_22},
    {BT_STR_DEMO_CARRIER, BT_STR_MSG_PACK, BT_STR_DEMO_DAY, -1, bt_icon_sim_card_22},
    {BT_STR_DEMO_SAIMA, BT_STR_MSG_SAIMA, BT_STR_DEMO_DAY, 2, bt_icon_user_22}
};

const char *bt_msg_name(bt_core *core, bt_view v) {
    bt_messages *m = &core->messages;
    switch (v.screen) {
    case BT_INBOX: return BT_STR_MENU_MESSAGES;
    case BT_READER:
        if (m->edge) return m->edge < 0 ? BT_STR_MSG_FIRST : BT_STR_HINT_LAST_MESSAGE;
        if (m->reading) return BT_STR_MSG_PREVIEW;
        if (v.focus == BT_SCAM) return m->blocked ? BT_STR_MSG_BLOCKED : BT_STR_MSG_SCAM;
        return BT_STR_DEMO_MESSAGE;
    case BT_WRITE:
        if (m->drafts[m->recipient].spell) return BT_STR_WRITE_SPELL;
        return m->drafts[m->recipient].bangla ? BT_STR_WRITE_LANGUAGE : BT_STR_MSG_NEW;
    case BT_SENT: return BT_STR_MSG_UNSENT;
    default: return BT_STR_KEY_OPTIONS;
    }
}

static void bt_read(bt_core *core, int index, uint64_t ms) {
    bt_messages *m = &core->messages;
    bt_view *v = bt_top(&core->stack);
    if (v->screen == BT_READER) v->focus = index;
    else bt_push(&core->stack, BT_READER, index);
    m->reading = false;
    m->edge = m->scroll = 0;
    m->hint_until = 0;
    if (index == 0 && m->taught < BT_HINT_TIMES) {
        m->hint_until = ms + BT_HINT_S*1000;
        ++m->taught;
    }
}

void bt_msg_scam(bt_core *core) {
    /* A local event button opens a fixed example. No sender-controlled actions. */
    core->stack.depth = 0;
    bt_push(&core->stack, BT_INBOX, BT_SCAM);
    bt_read(core, BT_SCAM, 0);
    core->redraw = true;
}

void bt_compose(bt_core *core, int recipient) {
    core->messages.recipient = recipient;
    core->messages.drafts[recipient].commit = 0;
    bt_push(&core->stack, BT_WRITE, 0);
}

uint32_t bt_msg_tick(bt_core *core, uint64_t now, uint32_t next) {
    bt_messages *m = &core->messages;
    uint64_t *timers[] = {&m->hint_until, &m->drafts[m->recipient].commit};
    for (int i = 0; i < 2; ++i) {
        uint64_t due = *timers[i];
        if (!due) continue;
        if (due <= now) {
            *timers[i] = 0;
            core->redraw = true;
        } else if (due-now < next) next = due-now;
    }
    return next;
}

static void bt_inbox(bt_ui *ui, int focus, bool alert) {
    const bt_layout *l = &ui->l;
    char pos[24];
    snprintf(pos, sizeof(pos), BT_STR_MSG_AT, focus+1, BT_MESSAGES);
    bt_page_title(ui, BT_STR_MENU_MESSAGES, alert ? BT_STR_SAFE_RECALL :
                  l->small ? BT_STR_DEMO_CLOCK : pos);
    int count = l->list/l->row_two, first = focus < count ? 0 : focus-count+1;
    for (int i = first; i < first+count && i < BT_MESSAGES; ++i) {
        int y = l->status + l->title + (i-first)*l->row_two;
        const char *body = i == BT_SCAM ? BT_STR_MSG_SCAM : bt_mail[i].body;
        int x = l->edge + l->meta.px + l->gap/2 + (l->icon ? l->icon + l->gap : 0);
        int w = l->w-x-l->edge;
        body = bt_local(ui->canvas.text, body);
        char line[256];
        if (bt_width(ui->canvas.text, l->sub, body) > w) {
            size_t n = bt_break(ui->canvas.text, l->sub, body, w, true);
            if (n < sizeof(line)-4) {
                memcpy(line, body, n);
                strcpy(line+n, "…");
                body = line;
            }
        }
        bt_pair_row(ui, y, l->row_two, i-first+1, bt_mail[i].from, body, bt_mail[i].icon,
                    focus == i);
        int label = bt_width(ui->canvas.text, l->row, bt_mail[i].from);
        if (i < 2) {
            w -= l->gap + l->dot;
            bt_circle(&ui->canvas, x+w+l->gap, y+(l->row_two-l->dot)/2, l->dot,
                      ui->color[BT_ACCENT_MARK]);
        }
        if (label + l->gap + bt_width(ui->canvas.text, l->meta, bt_mail[i].time) <= w)
            bt_label(ui, x, y, w, l->row_two/2, l->meta, bt_mail[i].time, BT_RIGHT,
                     focus == i ? BT_TEXT_ON_FOCUS_SOFT : BT_TEXT_SECONDARY);
    }
}

static void bt_hint(bt_ui *ui, const bt_messages *m, int index, int y, int h) {
    const bt_layout *l = &ui->l;
    int x = l->edge, w = l->w-2*x;
    if (m->reading || m->edge || m->hint_until) {
        const char *line = l->small ? BT_STR_HINT_NEXT_MESSAGE_SHORT : BT_STR_HINT_NEXT_MESSAGE;
        if (m->reading) line = BT_STR_MSG_PAUSE;
        else if (m->edge) line = m->edge < 0 ? BT_STR_MSG_FIRST :
                                 l->small ? BT_STR_MSG_LAST : BT_STR_HINT_LAST_MESSAGE;
        bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[m->reading ? BT_BG_RAISED : BT_BG_NOTICE]);
        const uint8_t *icon = m->reading ? bt_icon_speaker_high_14 : bt_icon_caret_right_14;
        if (!m->edge) {
            bt_mask(&ui->canvas, x, y+(h-14)/2, 14, 14, icon, ui->color[BT_TEXT_PRIMARY]);
            x += 16;
            w -= 16;
        }
        bt_label(ui, x, y, w, h, l->meta, line, BT_LEFT, BT_TEXT_PRIMARY);
        return;
    }
    for (int side = -1; side <= 1; side += 2) {
        int i = index+side;
        if (i < 0 || i >= BT_MESSAGES) continue;
        bool left = side < 0;
        int space = w/2-12;
        const char *s = bt_mail[i].from;
        if (bt_width(ui->canvas.text, l->meta, s) > space)
            s = left ? BT_STR_KEY_BACK : BT_STR_KEY_NEXT;
        bt_mask(&ui->canvas, left ? x : l->w-x-12, y+(h-12)/2, 12, 12,
                left ? bt_icon_caret_left_12 : bt_icon_caret_right_12, ui->color[BT_TEXT_PRIMARY]);
        bt_label(ui, left ? x+12 : l->w/2, y, space, h, l->meta, s,
                 left ? BT_LEFT : BT_RIGHT, BT_TEXT_SECONDARY);
    }
}

void bt_read_message(bt_ui *ui, int index) {
    if (!ui->read_label || index < 0 || index >= BT_MESSAGES) return;
    ui->read_label(ui->reader, bt_local(ui->canvas.text, bt_mail[index].from));
    if (index == BT_SCAM)
        ui->read_label(ui->reader, bt_local(ui->canvas.text, BT_STR_MSG_REASON));
    ui->read_label(ui->reader, bt_local(ui->canvas.text, bt_mail[index].body));
}

static void bt_reader(bt_core *core, int index) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    bt_messages *m = &core->messages;
    bool scam = index == BT_SCAM;
    const char *body = bt_mail[index].body;
    bt_page_title(ui, bt_mail[index].from, l->small || scam ? NULL : bt_mail[index].time);
    int y = l->status+l->title, bottom = l->h-l->softkey;
    if (scam) {
        int lines = bt_wrap(ui, 0, 0, BT_STR_MSG_REASON, l->meta, 0, 0, false);
        int h = lines*(l->meta.px+l->gap/2)+l->gap;
        bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[BT_BG_NOTICE]);
        bt_wrap(ui, y+l->gap/2, y+h, BT_STR_MSG_REASON, l->meta, BT_TEXT_PRIMARY, 0, true);
        y += h;
        if (l->small) body = BT_STR_MSG_SHORT;
    }
    int hint = l->small ? BT_SMALL_HINT : BT_MAIN_HINT;
    if (m->hint_until) hint = l->small ? BT_SMALL_HINT_TEACH : BT_MAIN_HINT_TEACH;
    bt_hint(ui, m, index, bottom-hint, hint);
    y += l->gap/2;
    bt_style style = l->small ? (scam ? l->meta : (bt_style)BT_SMALL_TYPE_BODY)
                             : (bt_style)BT_MAIN_TYPE_READER;
    if (core->safe.value[BT_SIZE_VIEW] && !scam) style.px += 2;
    int lines = bt_wrap(ui, y, bottom-hint, body, style, BT_TEXT_PRIMARY, m->scroll, true);
    int visible = (bottom-hint-y)/(style.px+l->gap/2);
    m->max_scroll = lines > visible ? lines-visible : 0;
    if (m->reading) {
        int w = bt_width(ui->canvas.text, style, body);
        if (w > l->w-2*l->edge) w = l->w-2*l->edge;
        bt_rect(&ui->canvas, l->edge, y+style.px+l->gap/2-1, w, 1, ui->color[BT_TEXT_PRIMARY]);
    }
}

void bt_msg_draw(bt_core *core, bt_view v) {
    bt_ui *ui = &core->ui;
    const char *options = ui->l.small ? BT_STR_KEY_MORE : BT_STR_KEY_OPTIONS;
    if (v.screen == BT_WRITE || v.screen == BT_WRITE_OPTIONS) {
        bt_write_draw(core);
        return;
    }
    if (v.screen == BT_SENT) {
        bt_message(ui, BT_STR_MSG_SENT, BT_STR_MSG_UNSENT);
        bt_softkeys(ui, NULL, BT_STR_KEY_OK, BT_STR_KEY_BACK);
        return;
    }
    bool menu = v.screen == BT_MSG_OPTIONS;
    bt_view page = menu ? core->stack.views[core->stack.depth-1] : v;
    int i = page.focus;
    if (page.screen == BT_INBOX) bt_inbox(ui, i, core->safe.saved);
    else bt_reader(core, i);
    if (menu) {
        const char *items[] = {BT_STR_MSG_NEW, BT_STR_MSG_SHOW, BT_STR_KEY_REPLY,
                               BT_STR_FLOW_SET};
        if (core->messages.read_aloud) items[1] = BT_STR_KEY_READ;
        int count = bt_mail[i].contact < 0 ? 2 : 3;
        if (i == 1) count = 4;
        if (i == 2) {
            items[2] = BT_STR_MONEY_LEDGER;
            count = 3;
        }
        if (page.screen == BT_INBOX) {
            int y = ui->l.status + ui->l.title;
            bt_rect(&ui->canvas, 0, y, ui->l.w, ui->l.list, ui->color[BT_BG_SCREEN]);
            bt_pair_row(ui, y, ui->l.row_two, 0, bt_mail[i].from,
                        i == BT_SCAM ? BT_STR_MSG_SCAM : bt_mail[i].time, bt_mail[i].icon, false);
        }
        bt_options(ui, items, count, v.focus);
        bt_softkeys(ui, NULL, BT_STR_KEY_SELECT, BT_STR_KEY_CLOSE);
    } else {
        const char *middle = BT_STR_KEY_OPEN;
        if (page.screen == BT_READER) {
            middle = bt_mail[i].contact < 0 ? NULL : BT_STR_KEY_REPLY;
            if (i == BT_SCAM) middle = core->messages.blocked ? BT_STR_MSG_UNBLOCK : BT_STR_KEY_BLOCK;
        }
        bt_softkeys(ui, options, middle, BT_STR_KEY_BACK);
    }
}

void bt_msg_key(bt_core *core, uint64_t ms, bt_action action, bt_key key) {
    bt_stack *s = &core->stack;
    bt_view *v = bt_top(s);
    bt_messages *m = &core->messages;
    if (key == BT_KEY_END && action == BT_PRESS) {
        s->depth = 0;
        m->reading = false;
        return;
    }
    if (v->screen == BT_WRITE || v->screen == BT_WRITE_OPTIONS) {
        bt_write_key(core, ms, action, key);
        return;
    }
    if (action == BT_HOLD && key == BT_KEY_STAR && v->screen == BT_READER) {
        m->reading = !m->reading;
        m->hint_until = 0;
        m->edge = 0;
        return;
    }
    if (action != BT_PRESS && action != BT_REPEAT) return;
    if (key == BT_KEY_SOFT_RIGHT || (v->screen == BT_SENT && key == BT_KEY_CENTRE)) {
        bt_pop(s);
    } else if (v->screen == BT_MSG_OPTIONS) {
        int index = s->views[s->depth-1].focus;
        int contact = bt_mail[index].contact;
        int count = index == 1 ? 4 : index == 2 || contact >= 0 ? 3 : 2;
        int which = bt_choice(v, key, count, action);
        if (which < 0) return;
        bt_pop(s);
        if (which == 3) bt_offer(core, BT_REMIND_AT, 0);
        else if (which == 2 && index == 2) bt_push(s, BT_LEDGER, 0);
        else if (which == 1) {
            bt_read(core, index, ms);
            m->reading = true;
        } else bt_compose(core, which ? contact : 0);
    } else if (v->screen == BT_SENT) return;
    else if (key == BT_KEY_SOFT_LEFT) bt_push(s, BT_MSG_OPTIONS, 0);
    else if (v->screen == BT_INBOX) {
        int count = core->ui.l.list/core->ui.l.row_two;
        int first = v->focus < count ? 0 : v->focus-count+1;
        int i;
        if (key >= BT_KEY_1 && key <= BT_KEY_9) {
            i = first + key-BT_KEY_1;
            if (i >= BT_MESSAGES || i >= first+count) return;
            v->focus = i;
        } else i = bt_choice(v, key, BT_MESSAGES, action);
        if (i >= 0) bt_read(core, i, ms);
    } else if (key == BT_KEY_LEFT || key == BT_KEY_RIGHT) {
        int step = key == BT_KEY_LEFT ? -1 : 1, index = v->focus+step;
        if (index < 0 || index >= BT_MESSAGES) {
            m->edge = step;
            m->reading = false;
        }
        else {
            bt_read(core, index, ms);
            s->views[s->depth-1].focus = index;
        }
    } else if (key == BT_KEY_CENTRE) {
        if (v->focus == BT_SCAM) m->blocked = !m->blocked;
        else if (bt_mail[v->focus].contact >= 0) bt_compose(core, bt_mail[v->focus].contact);
    } else if (key == BT_KEY_DOWN && m->scroll < m->max_scroll) ++m->scroll;
    else if (key == BT_KEY_UP && m->scroll > 0) --m->scroll;
}
