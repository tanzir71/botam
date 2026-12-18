/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "icons.h"
#include "words.h"
#include <stdio.h>
#include <string.h>

/* Sample rows only. A typed number stays in the dial field and never enters history. */
static const char *const bt_people[] = {
    BT_STR_DEMO_CALLER, BT_STR_DEMO_RAHIM, BT_STR_DEMO_SAIMA,
    BT_STR_DEMO_STRANGER, BT_STR_DEMO_OFFICE, BT_STR_DEMO_KARIM
};
static const char *const bt_numbers[] = {
    BT_STR_DEMO_MOBILE, BT_STR_DEMO_SECOND, BT_STR_DEMO_THIRD,
    BT_STR_DEMO_STRANGER, BT_STR_DEMO_FIFTH, BT_STR_DEMO_SIXTH
};

const char *bt_call_name(bt_core *core, bt_view v) {
    const bt_calls *c = &core->calls;
    if (c->state == BT_CALL_INCOMING) {
        if (c->quiet) return BT_STR_DEMO_SILENT;
        return c->person == 3 ? BT_STR_DEMO_UNKNOWN : BT_STR_DEMO_INCOMING;
    }
    if (c->state == BT_CALL_DIALING) return BT_STR_DEMO_CALLING;
    if (c->state) {
        if (c->options) return BT_STR_KEY_OPTIONS;
        if (c->mute) return BT_STR_DEMO_MUTED;
        return c->speaker ? BT_STR_CALL_SPEAKER_ON : BT_STR_DEMO_ACTIVE;
    }
    if (v.screen == BT_DIAL) return BT_STR_DEMO_DIAL;
    if (v.screen == BT_CONTACT) return BT_STR_MENU_CONTACTS;
    if (v.screen == BT_OFFLINE) return BT_STR_DEMO_OFFLINE;
    return BT_STR_MENU_CALLS;
}

void bt_call_update(bt_core *core, const bt_event *event) {
    bt_calls *c = &core->calls;
    bt_call_state state = event->u.call.state;
    uint32_t id = event->u.call.id;
    if (state == BT_CALL_INCOMING || state == BT_CALL_DIALING) {
        if (c->state) return;
        c->id = id;
        if (state == BT_CALL_INCOMING) c->person = id == 2 ? 3 : 0;
    } else if (!c->state || id != c->id) return;
    if (state == BT_CALL_ENDED) {
        bool offer = c->state == BT_CALL_ACTIVE && c->person == 3 &&
                     event->at_ms >= c->since+20000 && !core->stack.depth;
        if (c->person >= 0) {
            c->recent = c->person;
            /* A new most-recent call can change the order of search results. */
            for (unsigned i = 0; i <= core->stack.depth; ++i)
                if (core->stack.views[i].screen == BT_DIAL) core->stack.views[i].focus = 0;
            c->missed = c->state == BT_CALL_INCOMING;
            if (c->missed && core->flow.mode) ++core->flow.missed;
        }
        c->quiet = c->speaker = c->mute = c->options = false;
        c->state = 0;
        if (offer) bt_offer(core, BT_AFTER, 0);
    } else {
        c->state = state;
        if (state == BT_CALL_INCOMING && core->flow.mode && core->flow.mode != 6)
            c->quiet = true;
        c->since = event->at_ms;
    }
    /* A key pressed before the call must never answer it on release. */
    memset(core->keys.held, 0, sizeof(core->keys.held));
    core->redraw = true;
}

static bool bt_live_key(bt_core *core, bt_key key) {
    bt_calls *c = &core->calls;
    const bt_port *p = core->port;
    if (key == BT_KEY_END) return p->tel.hangup(p->ctx, c->id) == BT_OK;
    if (c->state == BT_CALL_INCOMING) {
        if (key == BT_KEY_CENTRE || key == BT_KEY_CALL)
            return p->tel.answer(p->ctx, c->id) == BT_OK;
        if (key == BT_KEY_SOFT_LEFT) {
            if (c->person == 3) c->blocked = true;
            else {
                c->quiet = p->tel.silence(p->ctx, c->id) == BT_OK;
                return true;
            }
        } else if (key != BT_KEY_SOFT_RIGHT) return false;
        return p->tel.hangup(p->ctx, c->id) == BT_OK;
    }
    if (c->state != BT_CALL_ACTIVE) return false;
    if (c->options) {
        if (key == BT_KEY_CENTRE) return p->tel.hangup(p->ctx, c->id) == BT_OK;
        if (key != BT_KEY_SOFT_RIGHT) return false;
        c->options = false;
    } else if (key == BT_KEY_SOFT_LEFT) c->options = true;
    else if (key == BT_KEY_CENTRE) {
        bt_route route = c->speaker ? BT_ROUTE_EARPIECE : BT_ROUTE_SPEAKER;
        if (p->tel.route(p->ctx, route) == BT_OK) c->speaker = !c->speaker;
    } else if (key == BT_KEY_SOFT_RIGHT) {
        if (p->tel.mute(p->ctx, !c->mute) == BT_OK) c->mute = !c->mute;
    } else return false;
    return true;
}

static int bt_person(const bt_calls *c, int row) {
    if (c->recent < 0) return row;
    if (!row) return c->recent;
    return row <= c->recent ? row-1 : row;
}

enum { BT_CONTACT_COUNT = sizeof(bt_people) / sizeof(bt_people[0]) };

/* The sample directory keeps Latin search spellings even in Bangla. Match
 * each word from its start, then look inside the unformatted number. */
static int bt_dial_rank(const char *name, const char *number, const char *query) {
    int rank = 0;
    for (const char *word = name; *word; rank = 1) {
        const char *q = query;
        while (*word && *word != ' ') {
            unsigned char ch = (unsigned char)*word++;
            if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
            if (ch >= 128) continue;
            int key = 1;
            while (key <= 9 && !strchr(bt_latin[key], ch)) ++key;
            if (key > 9) continue;
            if (*q != '0' + key) break;
            if (!*++q) return rank;
        }
        while (*word && *word != ' ') ++word;
        while (*word == ' ') ++word;
    }
    char digits[BT_MAX_NUMBER+1];
    size_t n = 0;
    for (; *number && n < BT_MAX_NUMBER; ++number)
        if (*number >= '0' && *number <= '9') digits[n++] = *number;
    digits[n] = 0;
    return strstr(digits, query) ? 2 : -1;
}

static int bt_matches(const bt_core *core, int *matches) {
    const bt_calls *calls = &core->calls;
    if (!calls->digits[0]) return 0;
    int count = 0, ranks[BT_CONTACT_COUNT];
    for (int row = 0; row < BT_CONTACT_COUNT; ++row) {
        int id = bt_person(calls, row);
        const char *name = id == 3 ? core->day.name.text : bt_people[id];
        int rank = bt_dial_rank(name, bt_numbers[id], calls->digits);
        if (rank < 0) continue;
        int at = count++;
        while (at && ranks[at-1] > rank) {
            matches[at] = matches[at-1];
            ranks[at] = ranks[at-1];
            --at;
        }
        matches[at] = id;
        ranks[at] = rank;
    }
    return count;
}

static bool bt_place(bt_core *core, int person) {
    const bt_port *p = core->port;
    bt_calls *c = &core->calls;
    c->person = person;
    const char *number = person < 0 ? c->digits : bt_numbers[person];
    if (!(p->device.caps & BT_CAP_CALL) || !p->tel.dial ||
        p->tel.dial(p->ctx, 0, number) != BT_OK) bt_push(&core->stack, BT_OFFLINE, 0);
    return true;
}

bool bt_call_key(bt_core *core, bt_key key) {
    bt_calls *c = &core->calls;
    bt_stack *stack = &core->stack;
    bt_view *v = bt_top(stack);
    if (c->state) return bt_live_key(core, key);
    if (key == BT_KEY_END) {
        memset(c->digits, 0, sizeof(c->digits));
        stack->depth = 0;
        return true;
    }
    bool digit = key >= BT_KEY_0 && key <= BT_KEY_9;
    if (v->screen == BT_HOME) {
        if (key == BT_KEY_CALL) return bt_push(stack, BT_LOG, 0);
        if (key == BT_KEY_SOFT_RIGHT) {
            c->contact = 0;
            return bt_push(stack, BT_CONTACT, 0);
        }
        if (!digit || !bt_push(stack, BT_DIAL, 0)) return false;
        v = bt_top(stack);
    }
    if (v->screen == BT_DIAL) {
        size_t n = strlen(c->digits);
        int matches[BT_CONTACT_COUNT];
        int count = bt_matches(core, matches);
        if (digit && n < BT_MAX_NUMBER) {
            c->digits[n] = (char)key;
            c->digits[n+1] = 0;
            v->focus = 0;
        } else if (key == BT_KEY_SOFT_RIGHT && n) {
            c->digits[n-1] = 0;
            v->focus = 0;
            if (n == 1) bt_pop(stack);
        } else if (key == BT_KEY_UP || key == BT_KEY_DOWN) {
            v->focus = bt_move(v->focus, key == BT_KEY_UP ? -1 : 1, count+1);
        } else if (key == BT_KEY_SOFT_LEFT && v->focus > 0 && v->focus <= count) {
            c->contact = matches[v->focus-1];
            return bt_push(stack, BT_CONTACT, 0);
        } else if (key == BT_KEY_CENTRE || key == BT_KEY_CALL) {
            if (v->focus > count) return false;
            return bt_place(core, v->focus ? matches[v->focus-1] : -1);
        } else return false;
        return true;
    }
    if (key == BT_KEY_SOFT_RIGHT) return bt_pop(stack);
    if (v->screen == BT_OFFLINE) return false;
    int count = v->screen == BT_LOG ? 6 : 5;
    if (key == BT_KEY_DOWN || key == BT_KEY_UP) {
        v->focus = bt_move(v->focus, key == BT_KEY_UP ? -1 : 1, count);
        return true;
    }
    if (digit && key > BT_KEY_0 && (int)key - '0' <= count) {
        v->focus = key - BT_KEY_1;
        return true;
    }
    if (v->screen == BT_LOG) {
        int person = bt_person(c, v->focus);
        if (key == BT_KEY_SOFT_LEFT) {
            c->contact = person;
            return bt_push(stack, BT_CONTACT, 0);
        }
        if (key == BT_KEY_CALL || key == BT_KEY_CENTRE) return bt_place(core, person);
    } else if (key == BT_KEY_CALL || key == BT_KEY_CENTRE) {
        if (v->focus == 1 && key == BT_KEY_CENTRE && c->contact < 3) {
            bt_compose(core, c->contact);
            return true;
        }
        if (v->focus && key == BT_KEY_CENTRE) {
            static const int preview[] = {0, 1, 4, 7, 8};
            return bt_push(stack, BT_PREVIEW, preview[v->focus]);
        }
        return bt_place(core, c->contact);
    }
    return false;
}

static void bt_header(bt_ui *ui, const char *title) {
    bt_status(ui, false, ui->l.small ? title : BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
    if (!ui->l.small) bt_title(ui, title, NULL);
}

static void bt_list(bt_core *core, bt_view v) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    bt_calls *c = &core->calls;
    bool log = v.screen == BT_LOG;
    int h = log ? l->home_row : l->row_two;
    int count = l->list / h, first = v.focus < count ? 0 : v.focus - count + 1;
    bt_header(ui, log ? BT_STR_MENU_CALLS : bt_people[c->contact]);
    for (int i = first; i < (log ? 6 : 5) && i <= first + count; ++i) {
        int y = l->status + l->title + (i-first)*h;
        if (y + h > l->h - l->softkey) break;
        if (log) {
            static const char *const times[] = {BT_STR_DEMO_WHEN, BT_STR_DEMO_EARLIER,
                BT_STR_DEMO_MORNING, BT_STR_DEMO_DAY, BT_STR_DEMO_DAY, BT_STR_DEMO_DAY};
            int p = bt_person(c, i);
            const char *time = c->recent == p ? BT_STR_DEMO_NOW : times[p];
            const uint8_t *mask = p == 0 ? bt_icon_phone_x_22 :
                                  p % 2 ? bt_icon_phone_outgoing_22 : bt_icon_phone_incoming_22;
            bool focus = v.focus == i;
            int x = l->edge, color = focus ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY;
            int faint = focus ? BT_TEXT_ON_FOCUS_SOFT : BT_TEXT_SECONDARY;
            bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[focus ? BT_BG_FOCUS : BT_BG_SCREEN]);
            char digit[] = {(char)('1'+i), 0};
            bt_label(ui, x, y, l->meta.px, h, l->meta, digit, BT_LEFT,
                     focus ? BT_ACCENT_ON_FOCUS : faint);
            x += l->meta.px + l->gap/2;
            if (l->icon) {
                bt_mask(&ui->canvas, x, y+(h-l->icon)/2, l->icon, l->icon, mask, ui->color[color]);
                x += l->icon + l->gap;
            }
            int w = l->w - x - l->edge;
            const char *name = bt_people[p];
            const char *saved = core->day.name.text;
            if (p == 3 && *saved && bt_width(ui->canvas.text, l->sub, saved) <= w)
                name = saved;
            bt_style font = bt_width(ui->canvas.text, l->row, name) > w ? l->sub : l->row;
            bt_label(ui, x, y, w, h, font, name, BT_LEFT, color);
            if (bt_width(ui->canvas.text, font, name) + l->gap +
                bt_width(ui->canvas.text, l->meta, time) <= w)
                bt_label(ui, x, y, w, h, l->meta, time, BT_RIGHT, faint);
        } else {
            const char *labels[] = {BT_STR_KEY_CALL, BT_STR_DEMO_MESSAGE, BT_STR_DEMO_MONEY,
                                    BT_STR_DEMO_QUICK, BT_STR_DEMO_PHOTO};
            const uint8_t *icons[] = {bt_icon_phone_22, bt_icon_chat_text_22, bt_icon_hand_coins_22,
                                      bt_icon_star_22, bt_icon_camera_22};
            const char *detail = i ? BT_STR_DEMO_LIMIT : bt_numbers[c->contact];
            if (i == 1 && c->contact < 3) detail = BT_STR_MSG_WRITE;
            bt_pair_row(ui, y, h, i+1, labels[i], detail,
                        icons[i], i == v.focus);
        }
    }
    bt_softkeys(ui, log ? (l->small ? BT_STR_KEY_NAMES : BT_STR_KEY_CONTACTS) : NULL,
                log || !v.focus ? BT_STR_KEY_CALL : BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
}

static int bt_lines(bt_ui *ui, int y, bt_style style, const char *text, int color) {
    const bt_layout *l = &ui->l;
    int w = l->w - l->edge*2, h = style.px + l->gap/2;
    text = bt_local(ui->canvas.text, text);
    while (*text) {
        size_t n = bt_break(ui->canvas.text, style, text, w, false);
        char line[128];
        if (!n || n >= sizeof(line)) break;
        memcpy(line, text, n);
        line[n] = 0;
        bt_label(ui, l->edge, y, w, h, style, line, BT_LEFT, color);
        y += h;
        text += n;
        while (*text == ' ') ++text;
    }
    return y;
}

static void bt_dial_screen(bt_core *core, int focus) {
    bt_ui *ui = &core->ui;
    const bt_calls *c = &core->calls;
    const bt_layout *l = &ui->l;
    bt_status(ui, false, l->small ? BT_STR_DEMO_DIAL : BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
    bt_style style = l->amount;
    while (style.px > l->meta.px &&
           bt_width(ui->canvas.text, style, c->digits) > l->w-2*l->edge) --style.px;
    int y = bt_lines(ui, l->status + l->gap, style, c->digits, BT_TEXT_PRIMARY);
    if (y < l->status + l->field) y = l->status + l->field;
    int matches[BT_CONTACT_COUNT];
    int count = bt_matches(core, matches);
    int height = l->small ? l->home_row : l->row_two;
    int visible = (l->h - l->softkey - y) / height;
    int first = focus > visible ? focus - visible : 0;
    for (int i = first; i < count && i < first+visible; ++i) {
        int id = matches[i];
        const char *name = id == 3 && *core->day.name.text ? core->day.name.text : bt_people[id];
        if (l->small)
            bt_row(ui, y, focus == i+1 ? bt_numbers[id] : name, NULL, (bt_icon){0},
                   false, focus == i+1);
        else
            bt_pair_row(ui, y, height, 0, name, bt_numbers[id], bt_icon_user_22, focus == i+1);
        y += height;
    }
    bt_softkeys(ui, focus ? BT_STR_KEY_OPEN : NULL, BT_STR_KEY_CALL, BT_STR_KEY_CLEAR);
}

static void bt_warning(bt_ui *ui, bool detail) {
    const bt_layout *l = &ui->l;
    int h = l->small ? l->sub.px*4 : l->row_two;
    bt_rect(&ui->canvas, 0, l->status, l->w, h, ui->color[BT_BG_NOTICE]);
    bt_lines(ui, l->status+2, l->small ? l->meta : l->sub,
             l->small || !detail ? BT_STR_CALL_FIRST_SHORT : BT_STR_CALL_FIRST, BT_TEXT_PRIMARY);
    int y = l->status + h + (l->small ? l->gap : l->home_row);
    y = bt_lines(ui, y, l->name, BT_STR_DEMO_STRANGER, BT_TEXT_PRIMARY);
    if (!l->small) y = bt_lines(ui, y, l->sub, BT_STR_CALL_CALLING_SIM, BT_TEXT_SECONDARY);
    y += l->small ? l->gap : l->status;
    bt_lines(ui, y, l->small ? l->sub : l->row,
             l->small ? BT_STR_CALL_ADVICE_SHORT : BT_STR_CALL_ADVICE, BT_TEXT_PRIMARY);
    bt_softkeys(ui, BT_STR_KEY_BLOCK, BT_STR_KEY_ANSWER, BT_STR_KEY_REJECT);
}

static void bt_stage(bt_core *core) {
    bt_calls *c = &core->calls;
    bt_ui stage = core->ui;
    bt_ui *ui = &stage;
    const bt_layout *l = &ui->l;
    bool ring = c->state == BT_CALL_INCOMING;
    ui->sky = ui->color[BT_BG_SCREEN] = ui->color[BT_LINE_HAIR] = ui->color[BT_BG_STAGE];
    ui->color[BT_TEXT_PRIMARY] = ui->color[BT_TEXT_ON_STAGE];
    bt_clear_screen(ui);
    bt_status(ui, true, ring && l->small ? BT_STR_DEMO_ROBI : BT_STR_DEMO_CARRIER,
              BT_STR_DEMO_CLOCK);
    int mid = l->status + l->body/2;
    int y = mid - l->name.px;
    if (ring || (!l->small && c->person >= 0 && l->body >= 5*l->row_two)) {
        int size = ring ? l->body / 3 : l->body / 4;
        int top = l->status + (l->small ? l->gap*2 : l->body/7);
        uint16_t tint = ui->sky - ((ui->sky >> 3) & 0x18e3) + 0x18e3;
        bt_circle(&ui->canvas, (l->w-size)/2, top, size, tint);
        if (!c->person) bt_label(ui, 0, top, l->w, size, l->small ? l->name : l->amount,
                                 BT_STR_DEMO_INITIAL, BT_MIDDLE, BT_TEXT_PRIMARY);
        else bt_mask(&ui->canvas, (l->w-30)/2, top+(size-30)/2, 30, 30, bt_icon_user_30,
                     ui->color[BT_TEXT_PRIMARY]);
        y = top + size + l->gap;
    }
    if (c->person >= 0) {
        bt_label(ui, 0, y, l->w, l->home_row, l->name, bt_people[c->person],
                 BT_MIDDLE, BT_TEXT_PRIMARY);
        y += l->home_row;
    } else {
        y = bt_lines(ui, y-l->status, l->meta, c->digits, BT_TEXT_PRIMARY);
    }
    if (ring) {
        bt_label(ui, 0, y, l->w, l->status, l->small ? l->sub : l->row, BT_STR_DEMO_MOBILE,
                 BT_MIDDLE, BT_TEXT_PRIMARY);
        if (!l->small) bt_label(ui, 0, y+l->status+l->gap, l->w, l->status, l->sub,
                                BT_STR_DEMO_AMMA_LINE, BT_MIDDLE, BT_TEXT_PRIMARY);
        bt_softkeys(ui, c->quiet ? BT_STR_DEMO_SILENT : BT_STR_KEY_SILENCE,
                    BT_STR_KEY_ANSWER, BT_STR_KEY_REJECT);
    } else if (c->state == BT_CALL_ACTIVE) {
        unsigned seconds = (core->port->sys.now_ms(core->port->ctx) - c->since) / 1000;
        char timer[16];
        snprintf(timer, sizeof(timer), "%02u:%02u", seconds/60, seconds%60);
        bt_label(ui, 0, y, l->w, l->field, l->amount, timer, BT_MIDDLE, BT_TEXT_PRIMARY);
        const char *state = c->mute ? BT_STR_DEMO_MUTED :
                            c->speaker ? BT_STR_CALL_SPEAKER_ON : NULL;
        if (state) {
            int x = (l->w - bt_width(ui->canvas.text, l->sub, state) - 14 - l->gap)/2;
            bt_mask(&ui->canvas, x, y+l->field+(l->status-14)/2, 14, 14,
                    c->mute ? bt_icon_speaker_x_14 : bt_icon_speaker_high_14,
                    ui->color[BT_ACCENT_MARK]);
            bt_label(ui, x+14+l->gap, y+l->field, l->w, l->status, l->sub,
                     state, BT_LEFT, BT_TEXT_PRIMARY);
        }
        if (c->options) {
            const char *items[] = {BT_STR_DEMO_END};
            bt_options(ui, items, 1, 0);
            bt_softkeys(ui, NULL, BT_STR_KEY_SELECT, BT_STR_KEY_BACK);
        } else {
            bt_softkeys(ui, l->small ? BT_STR_KEY_MORE : BT_STR_KEY_OPTIONS,
                        c->speaker ? BT_STR_DEMO_EAR : BT_STR_KEY_SPEAKER,
                        c->mute ? BT_STR_DEMO_UNMUTE : BT_STR_KEY_MUTE);
        }
    } else {
        bt_label(ui, 0, y, l->w, l->home_row, l->row, BT_STR_DEMO_CALLING,
                 BT_MIDDLE, BT_TEXT_PRIMARY);
    }
    memcpy(core->ui.canvas.dirty, stage.canvas.dirty, sizeof(stage.canvas.dirty));
}

void bt_call_draw(bt_core *core, bt_view v) {
    bt_ui *ui = &core->ui;
    if (core->calls.state == BT_CALL_INCOMING && core->calls.person == 3) {
        bt_status(ui, false, BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
        bt_warning(ui, core->safe.value[BT_GUARD_VIEW]);
    } else if (core->calls.state) bt_stage(core);
    else if (v.screen == BT_OFFLINE) {
        bt_message(ui, BT_STR_DEMO_OFFLINE, BT_STR_DEMO_LIMIT);
        bt_softkeys(ui, NULL, NULL, BT_STR_KEY_BACK);
    } else if (v.screen == BT_DIAL) bt_dial_screen(core, v.focus);
    else bt_list(core, v);
}
