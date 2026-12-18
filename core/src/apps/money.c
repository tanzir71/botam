/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include "icons.h"
#include <stdio.h>
#include <string.h>

/* A local exercise only. There is no USSD session, network prompt or secret reply. */
static const char *const bt_money_items[] = {
    BT_STR_DEMO_MONEY, BT_STR_MONEY_LEDGER, BT_STR_MONEY_CHANGE
};

const char *bt_money_name(bt_view v) {
    switch (v.screen) {
    case BT_FORM: return BT_STR_DEMO_MONEY;
    case BT_CONFIRM: return BT_STR_MONEY_CHECK;
    case BT_PIN: return BT_STR_MONEY_SAFE;
    case BT_CHANGED: return BT_STR_MONEY_CHANGE;
    case BT_LEDGER: return BT_STR_MONEY_LEDGER;
    case BT_FINISHED: return BT_STR_MONEY_NONE;
    default: return BT_STR_MONEY_PRETEND;
    }
}

static void bt_sample_number(char number[12]) {
    int n = 0;
    for (const char *p = BT_STR_DEMO_SECOND; *p && n < 11; ++p)
        if (*p >= '0' && *p <= '9') number[n++] = *p;
    number[n] = 0;
}

static void bt_form_key(bt_money *m, bt_view *v, bt_key key) {
    int i = v->focus;
    m->invalid = false;
    if (key == BT_KEY_UP || key == BT_KEY_DOWN) {
        v->focus = bt_move(i, key == BT_KEY_UP ? -1 : 1, 3);
    } else if (key == BT_KEY_CENTRE) {
        if (strlen(m->number) != 11 || strncmp(m->number, "01", 2)) {
            m->invalid = true;
            v->focus = 0;
        } else if (!*m->amount || *m->amount == '0') {
            m->invalid = true;
            v->focus = 1;
        } else v->screen = BT_CONFIRM;
    } else if (i == 2) {
        if (key == BT_KEY_LEFT || key == BT_KEY_RIGHT) m->note = !m->note;
    } else {
        char *field = i ? m->amount : m->number;
        size_t n = strlen(field), cap = i ? sizeof(m->amount) : sizeof(m->number);
        if (key == BT_KEY_SOFT_RIGHT && n) {
            field[n-1] = 0;
            m->replace[i] = false;
        } else if (key >= BT_KEY_0 && key <= BT_KEY_9) {
            if (m->replace[i] || (i && *field == '0')) n = 0;
            m->replace[i] = false;
            if (n+1 < cap) {
                field[n] = (char)key;
                field[n+1] = 0;
            }
        }
    }
}

void bt_money_key(bt_core *core, bt_action action, bt_key key) {
    bt_money *m = &core->money;
    bt_stack *s = &core->stack;
    bt_view *v = bt_top(s);
    if (action != BT_PRESS && action != BT_REPEAT) return;
    if (key == BT_KEY_END) {
        *m = (bt_money){0};
        s->depth = 0;
        return;
    }
    if (v->screen == BT_MONEY && key != BT_KEY_SOFT_RIGHT) {
        int choice = bt_choice(v, key, 3, action);
        if (choice == 0) {
            *m = (bt_money){.replace = {true, true}};
            bt_sample_number(m->number);
            strcpy(m->amount, BT_STR_MONEY_SAMPLE);
            bt_push(s, BT_FORM, 1);
        } else if (choice > 0) bt_push(s, choice == 1 ? BT_LEDGER : BT_CHANGED, 0);
        return;
    }
    if (v->screen == BT_FORM && key != BT_KEY_SOFT_LEFT) {
        bt_form_key(m, v, key);
        return;
    }
    if (v->screen == BT_CONFIRM && key != BT_KEY_SOFT_RIGHT) {
        if (key == BT_KEY_SOFT_LEFT) v->screen = BT_FORM;
        else if (key == BT_KEY_CENTRE) {
            m->confirmed = true;
            v->screen = BT_PIN;
        }
        return;
    }
    if (v->screen == BT_PIN && key != BT_KEY_SOFT_LEFT) {
        /* Count presses only. No digit buffer, keypad echo, learning or storage. */
        if (key >= BT_KEY_0 && key <= BT_KEY_9 && m->dots < 8) ++m->dots;
        if (key == BT_KEY_SOFT_RIGHT && m->dots) --m->dots;
        if (key == BT_KEY_CENTRE && m->confirmed && m->dots) {
            *m = (bt_money){0};
            v->screen = BT_FINISHED;
        }
        return;
    }
    if (key == BT_KEY_SOFT_LEFT && v->screen != BT_FORM && v->screen != BT_PIN) return;
    if (key == BT_KEY_CENTRE && v->screen != BT_FINISHED) return;
    if (key == BT_KEY_SOFT_RIGHT || key == BT_KEY_SOFT_LEFT || key == BT_KEY_CENTRE) {
        *m = (bt_money){0};
        bt_pop(s);
    }
}

static void bt_money_field(bt_ui *ui, int y, int h, const char *label, const char *value,
                           bool focus, int dots) {
    const bt_layout *l = &ui->l;
    int x = l->edge, w = l->w-2*x, pad = l->gap;
    bt_round(&ui->canvas, x, y, w, h, l->radius,
             ui->color[focus ? BT_BG_FOCUS : BT_BG_RAISED]);
    if (focus) bt_round(&ui->canvas, x+2, y+2, w-4, h-4, l->radius/2, ui->color[BT_BG_SCREEN]);
    x += pad;
    w -= 2*pad;
    bt_label(ui, x, y+1, w, h/2, l->meta, label, BT_LEFT, BT_TEXT_SECONDARY);
    if (value) {
        bt_style font = bt_width(ui->canvas.text, l->row, value) <= w ? l->row : l->sub;
        bt_label(ui, x, y+h/2-1, w, h/2, font, value, BT_LEFT, BT_TEXT_PRIMARY);
    }
    int r = l->meta.px-2;
    for (int i = 0; i < dots; ++i)
        bt_circle(&ui->canvas, x+i*(r+2), y+(3*h/4)-r/2, r, ui->color[BT_TEXT_PRIMARY]);
}

static void bt_form_draw(bt_ui *ui, const bt_money *m, int focus, const char *amount) {
    const bt_layout *l = &ui->l;
    const char *labels[] = {BT_STR_MONEY_NUMBER, BT_STR_MONEY_AMOUNT, BT_STR_MONEY_NOTE};
    const char *values[] = {m->number, amount, m->note ? BT_STR_MONEY_OTHER : BT_STR_MONEY_RENT};
    int y = l->status+l->title, h = (l->list-l->status)/3;
    if (h > l->field+l->gap) h = l->field+l->gap;
    for (int i = 0; i < 3; ++i) {
        bt_money_field(ui, y+2, h-3, labels[i], values[i], i == focus, 0);
        if (i == 2 && focus == i) {
            int x = l->w-l->edge-l->gap-28;
            bt_mask(&ui->canvas, x, y+h/2-6, 12, 12, bt_icon_caret_left_12,
                    ui->color[BT_TEXT_PRIMARY]);
            bt_mask(&ui->canvas, x+16, y+h/2-6, 12, 12, bt_icon_caret_right_12,
                    ui->color[BT_TEXT_PRIMARY]);
        }
        y += h;
    }
    const char *hint = focus ? BT_STR_MONEY_ZERO : BT_STR_MONEY_ERROR;
    bt_label(ui, 0, y, l->w, l->status, l->meta, m->invalid ? hint : BT_STR_MONEY_FIELD,
             BT_MIDDLE, BT_TEXT_SECONDARY);
    bt_softkeys(ui, BT_STR_KEY_STOP, BT_STR_KEY_NEXT, focus == 2 ? NULL : BT_STR_KEY_DELETE);
}

static void bt_check_draw(bt_ui *ui, const bt_money *m, bool pin, const char *amount) {
    const bt_layout *l = &ui->l;
    int y = l->status+l->title, h = l->status+l->gap;
    char sample[12];
    bt_sample_number(sample);
    bool known = !strcmp(sample, m->number);
    const char *number = known ? BT_STR_DEMO_SECOND : m->number;
    bt_style large = bt_width(ui->canvas.text, l->amount, amount) > l->w-2*l->edge ?
                     l->heading : l->amount;
    if (pin) large = l->heading;
    int height = large.px+l->gap;
    if (!pin) y += (l->list-height-2*h-l->status*2)/3;
    bt_label(ui, 0, y, l->w, height, large, amount, BT_MIDDLE, BT_TEXT_PRIMARY);
    y += height;
    if (known && !pin) {
        bt_label(ui, 0, y, l->w, h, l->heading, BT_STR_DEMO_RAHIM, BT_MIDDLE, BT_TEXT_PRIMARY);
        y += h;
    }
    bt_label(ui, 0, y, l->w, h, l->row, number, BT_MIDDLE, BT_TEXT_SECONDARY);
    y += h+l->gap;
    if (pin) {
        bt_money_field(ui, y, l->field, BT_STR_MONEY_PIN, NULL, true, m->dots);
        y += l->field+l->gap;
        bt_label(ui, 0, y, l->w, l->status, l->meta, BT_STR_MONEY_SAFE, BT_MIDDLE,
                 BT_TEXT_SECONDARY);
        bt_softkeys(ui, BT_STR_KEY_STOP, m->dots ? BT_STR_KEY_SEND : NULL,
                    m->dots ? BT_STR_KEY_DELETE : NULL);
    } else {
        bt_label(ui, 0, y, l->w, l->status, l->meta, BT_STR_MONEY_PROMPT, BT_MIDDLE,
                 BT_TEXT_SECONDARY);
        bt_softkeys(ui, BT_STR_KEY_EDIT, BT_STR_KEY_NEXT, BT_STR_KEY_CANCEL);
    }
}

void bt_money_draw(bt_core *core, bt_view v) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    bt_money *m = &core->money;
    int y = l->status+l->title;
    char amount[24];
    snprintf(amount, sizeof(amount), bt_local(ui->canvas.text, BT_STR_MONEY_TK), m->amount);
    const char *title = bt_money_name(v);
    if (v.screen == BT_PIN) title = BT_STR_MONEY_PRETEND;
    if (v.screen == BT_CONFIRM && l->small) title = BT_STR_MONEY_REVIEW;
    bt_page_title(ui, title, NULL);
    if (v.screen == BT_MONEY) {
        const uint8_t *icons[] = {bt_icon_hand_coins_22, bt_icon_wallet_22,
                                  bt_icon_shield_warning_22};
        for (int i = 0; i < 3; ++i) {
            char row[64];
            snprintf(row, sizeof(row), "%d  %s", i+1, bt_local(ui->canvas.text, bt_money_items[i]));
            bt_row(ui, y, row, NULL, (bt_icon){icons[i],l->icon}, false, v.focus == i);
            y += l->home_row;
        }
        bt_softkeys(ui, NULL, BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
    } else if (v.screen == BT_FORM) bt_form_draw(ui, m, v.focus, amount);
    else if (v.screen == BT_CONFIRM || v.screen == BT_PIN)
        bt_check_draw(ui, m, v.screen == BT_PIN, amount);
    else if (v.screen == BT_FINISHED) {
        bt_message(ui, BT_STR_MONEY_DONE, BT_STR_MONEY_NONE);
        bt_softkeys(ui, NULL, BT_STR_KEY_OK, BT_STR_KEY_BACK);
    } else {
        if (v.screen == BT_CHANGED) {
            int count = bt_wrap(ui, 0, 0, BT_STR_MONEY_STOP, l->sub, 0, 0, false);
            int h = count*(l->sub.px+l->gap/2)+l->gap;
            bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[BT_BG_NOTICE]);
            bt_wrap(ui, y+l->gap/2, y+h, BT_STR_MONEY_STOP, l->sub, BT_TEXT_PRIMARY, 0, true);
            bt_wrap(ui, y+h+l->gap, l->h-l->softkey, BT_STR_MONEY_MISMATCH, l->sub,
                    BT_TEXT_PRIMARY, 0, true);
        } else {
            bt_notice(ui, y, BT_STR_MONEY_EXAMPLE);
            y += l->row_one;
            bt_pair_row(ui, y, l->row_two, 0, BT_STR_MONEY_OUT, BT_STR_DEMO_RAHIM,
                        bt_icon_user_22, false);
            bt_pair_row(ui, y+l->row_two, l->row_two, 0, BT_STR_MONEY_IN, BT_STR_DEMO_CALLER,
                        bt_icon_user_22, false);
        }
        bt_softkeys(ui, NULL, NULL, BT_STR_KEY_BACK);
    }
}
