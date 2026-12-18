/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include "icons.h"
#include <string.h>

bool bt_append(bt_draft *d, const char *s) {
    size_t n = strlen(d->text);
    d->full = n + strlen(s) >= sizeof(d->text);
    if (!d->full) strcpy(d->text+n, s);
    return !d->full;
}

static void bt_letter(bt_draft *d, int digit, uint64_t ms) {
    const char *letters = bt_latin[digit];
    bool cycle = d->commit > ms && d->digit == digit;
    d->tap = cycle ? (d->tap+1) % strlen(letters) : 0;
    d->digit = digit;
    if (cycle) d->text[strlen(d->text)-1] = 0;
    char text[] = {letters[d->tap], 0};
    if (bt_append(d, text)) d->commit = ms + BT_MULTITAP_COMMIT_MS;
}

static void bt_editor(bt_ui *ui, const char *text, int bottom) {
    const bt_layout *l = &ui->l;
    int y = l->status+l->title+l->gap/2, h = l->row.px+l->gap;
    int visible = (bottom-y)/h, w = l->w-2*l->edge;
    const char *p = text;
    for (int pass = 0, count = 0; pass < 2; ++pass) {
        int skip = count-visible;
        p = text;
        do {
            size_t n = bt_break(ui->canvas.text, l->row, p, w, false);
            const char *newline = strchr(p, '\n');
            if (newline && (size_t)(newline-p) < n) n = newline-p;
            if (*p && !n && *p != '\n') return;
            if (!pass) ++count;
            else if (--skip < 0) {
                char line[256];
                if (n >= sizeof(line)) return;
                memcpy(line, p, n);
                line[n] = 0;
                bt_label(ui, l->edge, y, w, h, l->row, line, BT_LEFT, BT_TEXT_PRIMARY);
                if (!p[n]) {
                    int x = l->edge + bt_width(ui->canvas.text, l->row, line);
                    bt_rect(&ui->canvas, x, y+l->gap/2, 2, l->row.px, ui->color[BT_ACCENT_MARK]);
                }
                y += h;
            }
            p += n;
            if (!*p) break;
            if (*p == '\n') ++p;
        } while (true);
    }
}

static void bt_letters(bt_ui *ui, bt_draft *d, int y, int h) {
    const bt_layout *l = &ui->l;
    int w = l->w - 2*l->edge;
    const char *label = BT_STR_MSG_LETTERS;
    if (d->symbols) label = BT_STR_MSG_SYMBOLS;
    bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[BT_BG_RAISED]);
    bt_label(ui, l->edge, y, w, l->status, l->meta, d->full ? BT_STR_MSG_FULL : label,
             BT_LEFT, BT_TEXT_SECONDARY);
    bt_label(ui, l->edge, y, w, l->status, l->meta,
              BT_STR_WRITE_BN, BT_RIGHT, BT_TEXT_SECONDARY);
    y += l->status;
    h -= l->status;
    const char *s = d->symbols ? BT_STR_MSG_CHARS : d->commit ? bt_latin[d->digit] : NULL;
    if (!s) return;
    int n = strlen(s), cell = (d->symbols ? l->w-24 : w)/n;
    if (cell > h) cell = h;
    for (int i = 0; i < n; ++i) {
        int x = (l->w-n*cell)/2+i*cell;
        char c[] = {s[i], 0};
        if (i == d->tap) bt_rect(&ui->canvas, x, y, cell, h, ui->color[BT_BG_FOCUS]);
        bt_label(ui, x, y, cell, h, l->row, c, BT_MIDDLE,
                 i == d->tap ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY);
    }
    if (d->symbols) {
        bt_mask(&ui->canvas, 0, y+(h-12)/2, 12, 12, bt_icon_caret_left_12,
                ui->color[BT_TEXT_PRIMARY]);
        bt_mask(&ui->canvas, l->w-12, y+(h-12)/2, 12, 12, bt_icon_caret_right_12,
                ui->color[BT_TEXT_PRIMARY]);
    }
}

void bt_write_draw(bt_core *core) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    bt_view v = *bt_top(&core->stack);
    const char *to[] = {BT_STR_MSG_TO, BT_STR_MSG_TO_RAHIM, BT_STR_MSG_TO_SAIMA};
    int i = core->messages.recipient;
    bt_draft *d = &core->messages.drafts[i];
    bt_page_title(ui, d->spell ? BT_STR_WRITE_SPELL : to[i], l->small ? BT_STR_DEMO_CLOCK : NULL);
    int h = l->status + l->home_row, y = l->h-l->softkey-h;
    char preview[sizeof(d->text)+BT_WORD_MAX];
    strcpy(preview, d->text);
    if (d->choices.count) strcat(preview, d->choices.words[d->selected]);
    bt_editor(ui, preview, y);
    if (d->bangla) bt_strip(ui, d, y, h);
    else bt_letters(ui, d, y, h);
    if (v.screen == BT_WRITE_OPTIONS) {
        const char *items[] = {d->spell ? BT_STR_WRITE_WORDS : BT_STR_WRITE_SPELL,
                               BT_STR_MSG_CLOSE, BT_STR_KEY_CLEAR, BT_STR_WRITE_FORGET};
        bt_options(ui, items, 4, v.focus);
        bt_softkeys(ui, NULL, BT_STR_KEY_SELECT, BT_STR_KEY_CLOSE);
    } else if (d->symbols) bt_softkeys(ui, NULL, BT_STR_KEY_SELECT, BT_STR_KEY_CLOSE);
    else bt_softkeys(ui, l->small ? BT_STR_KEY_MORE : BT_STR_KEY_OPTIONS,
                     *d->input ? BT_STR_KEY_DONE : *d->text ? BT_STR_KEY_SEND : NULL,
                     *d->text || *d->input ? BT_STR_KEY_DELETE : BT_STR_KEY_BACK);
}

void bt_write_key(bt_core *core, uint64_t ms, bt_action action, bt_key key) {
    bt_stack *s = &core->stack;
    bt_view *v = bt_top(s);
    bt_draft *d = &core->messages.drafts[core->messages.recipient];
    if (v->screen == BT_WRITE_OPTIONS) {
        if (action != BT_PRESS && action != BT_REPEAT) return;
        if (key == BT_KEY_SOFT_RIGHT) { bt_pop(s); return; }
        int which = bt_choice(v, key, 4, action);
        if (which < 0) return;
        bt_pop(s);
        if (!which) {
            if (d->choices.count && !bt_accept(&core->messages, d, "")) return;
            d->input[0] = 0;
            d->bangla = true;
            d->spell = !d->spell;
        } else if (which == 1) bt_pop(s);
        else if (which == 2) *d = (bt_draft){.bangla = d->bangla, .spell = d->spell};
        else {
            core->messages.learned = (bt_choices){0};
            for (int i = 0; i < 3; ++i) {
                bt_draft *draft = &core->messages.drafts[i];
                if (draft->bangla && !draft->spell) {
                    draft->selected = 0;
                    bt_suggest(&draft->choices, draft->input, true, core->messages.dictionary);
                }
            }
        }
        return;
    }
    if (action == BT_HOLD && key == BT_KEY_SOFT_RIGHT) {
        *d = (bt_draft){.bangla = d->bangla, .spell = d->spell};
        return;
    }
    if (d->bangla && bt_bangla_key(&core->messages, d, ms, action, key)) return;
    if (!d->bangla && d->symbols) {
        if (action != BT_PRESS && action != BT_REPEAT) return;
        if (key == BT_KEY_LEFT || key == BT_KEY_RIGHT)
            d->tap = bt_move(d->tap, key == BT_KEY_LEFT ? -1 : 1, strlen(BT_STR_MSG_CHARS));
        else if (key == BT_KEY_SOFT_RIGHT) d->symbols = false;
        else if (key == BT_KEY_CENTRE || (key >= BT_KEY_1 && key <= BT_KEY_9)) {
            char text[] = {BT_STR_MSG_CHARS[key == BT_KEY_CENTRE ? d->tap : (int)key-'1'], 0};
            bt_append(d, text);
            d->symbols = false;
        }
        return;
    }
    if (action == BT_HOLD && key >= BT_KEY_0 && key <= BT_KEY_9) {
        d->commit = 0;
        char digit[] = {(char)key, 0};
        bt_append(d, digit);
        return;
    }
    if (action != BT_PRESS) return;
    d->full = false;
    if (key >= BT_KEY_0 && key <= BT_KEY_9) {
        bt_letter(d, key-BT_KEY_0, ms);
        return;
    }
    d->commit = 0;
    if (key == BT_KEY_SOFT_LEFT) bt_push(s, BT_WRITE_OPTIONS, 0);
    else if (key == BT_KEY_SOFT_RIGHT) {
        if (*d->text) bt_erase(core->ui.canvas.text, core->ui.l.row, d->text);
        else bt_pop(s);
    } else if (key == BT_KEY_CENTRE && *d->text) bt_push(s, BT_SENT, 0);
    else if (key == BT_KEY_STAR) { d->symbols = true; d->tap = 0; }
    else if (key == BT_KEY_HASH) {
        d->bangla = !d->bangla;
        d->spell = false;
    }
}
