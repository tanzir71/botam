/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include "icons.h"
#include <string.h>

enum { BT_LETTERS = sizeof(bt_alphabet)/sizeof(*bt_alphabet) };

static void bt_digits(char *out, const char *latin) {
    for (; *latin; ++latin)
        for (int k = 2; k <= 9; ++k)
            if (strchr(bt_latin[k], *latin)) *out++ = (char)('0'+k);
    *out = 0;
}

static void bt_promote(bt_choices *c, const char *word, const char *latin) {
    int i = 0;
    while (i < c->count && strcmp(c->words[i], word)) ++i;
    if (i == BT_CHOICES) --i;
    if (i == c->count) ++c->count;
    memmove(c->words[1], c->words[0], i*sizeof(c->words[0]));
    memmove(c->latin[1], c->latin[0], i*sizeof(c->latin[0]));
    strcpy(c->words[0], word);
    strcpy(c->latin[0], latin);
}

static void bt_lookup(bt_messages *m, bt_draft *d) {
    d->selected = 0;
    bt_dictionary dict = d->spell ? (bt_dictionary){0} : m->dictionary;
    bt_suggest(&d->choices, d->input, !d->spell, dict);
    if (d->spell || !*d->input) return;
    for (int i = m->learned.count-1; i >= 0; --i) {
        char keys[BT_SOUND_MAX+1];
        bt_digits(keys, m->learned.latin[i]);
        if (!strcmp(keys, d->input))
            bt_promote(&d->choices, m->learned.words[i], m->learned.latin[i]);
    }
}

bool bt_accept(bt_messages *m, bt_draft *d, const char *suffix) {
    if (!*d->input) return bt_append(d, suffix);
    if (!d->choices.count) return false;
    const char *word = d->choices.words[d->selected];
    if (strlen(d->text)+strlen(word)+strlen(suffix) >= sizeof(d->text)) {
        d->full = true;
        return false;
    }
    if (d->spell) bt_promote(&m->learned, word, d->input);
    bt_append(d, word);
    bt_append(d, suffix);
    d->commit = 0;
    d->input[0] = 0;
    d->choices.count = 0;
    d->selected = 0;
    return true;
}

bool bt_bangla_key(bt_messages *m, bt_draft *d, uint64_t ms, bt_action action, bt_key key) {
    bool arrow = key == BT_KEY_LEFT || key == BT_KEY_RIGHT;
    int delta = key == BT_KEY_LEFT ? -1 : 1;
    if (d->symbols) {
        if (arrow) d->tap = bt_move(d->tap, delta, BT_LETTERS);
        if (key == BT_KEY_DOWN || key == BT_KEY_UP)
            d->tap = bt_move(d->tap, key == BT_KEY_DOWN ? 5 : -5, BT_LETTERS);
        if (action == BT_PRESS && (key == BT_KEY_CENTRE || key == BT_KEY_SOFT_RIGHT)) {
            if (key == BT_KEY_CENTRE) bt_append(d, bt_alphabet[d->tap]);
            d->symbols = false;
        }
        return true;
    }
    if (action == BT_HOLD && key >= BT_KEY_0 && key <= BT_KEY_9) {
        char digit[4] = {0};
        memcpy(digit, &BT_STR_WRITE_DIGITS[3*(key-BT_KEY_0)], 3);
        bt_accept(m, d, digit);
        return true;
    }
    if (action != BT_PRESS && action != BT_REPEAT) return true;
    d->full = false;
    size_t n = strlen(d->input);
    if (key >= BT_KEY_2 && key <= BT_KEY_9) {
        int digit = key-BT_KEY_0;
        bool cycle = d->spell && n && d->commit > ms && d->digit == digit;
        if (cycle) --n;
        if (n == BT_SOUND_MAX) { d->full = true; return true; }
        d->digit = digit;
        d->tap = cycle ? (d->tap+1) % strlen(bt_latin[digit]) : 0;
        d->input[n] = d->spell ? bt_latin[digit][d->tap] : (char)key;
        d->input[n+1] = 0;
        if (d->spell) d->commit = ms + BT_MULTITAP_COMMIT_MS;
        bt_lookup(m, d);
        return true;
    }
    d->commit = 0;
    if (arrow) d->selected = bt_move(d->selected, delta, d->choices.count);
    else if (key == BT_KEY_SOFT_RIGHT && n) {
        d->input[n-1] = 0;
        bt_lookup(m, d);
    } else if (key == BT_KEY_0) bt_accept(m, d, " ");
    else if (key == BT_KEY_1) bt_accept(m, d, BT_STR_WRITE_STOP);
    else if (key == BT_KEY_CENTRE && n) bt_accept(m, d, "");
    else if (key == BT_KEY_STAR) {
        if (bt_accept(m, d, "")) { d->symbols = true; d->tap = 0; }
    } else if (key == BT_KEY_HASH) {
        if (d->choices.count && !bt_accept(m, d, "")) return true;
        d->input[0] = 0;
        return false;
    } else return false;
    return true;
}

void bt_strip(bt_ui *ui, bt_draft *d, int y, int h) {
    const bt_layout *l = &ui->l;
    int w = l->w-2*l->edge;
    bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[BT_BG_RAISED]);
    const char *label = d->symbols ? BT_STR_MSG_SYMBOLS :
                        d->spell ? BT_STR_WRITE_SPELL : BT_STR_WRITE_LANGUAGE;
    if (*d->input) label = d->choices.count ? d->choices.latin[d->selected] : d->input;
    if (d->full) label = BT_STR_MSG_FULL;
    const char *mode = l->small ? BT_STR_WRITE_SHORT : BT_STR_WRITE_EN;
    if (d->symbols) mode = NULL;
    int available = w-(mode ? bt_width(ui->canvas.text, l->meta, mode)+l->gap : 0);
    if (*d->input && !d->full)
        while (*label && bt_width(ui->canvas.text, l->meta, label) > available) ++label;
    bt_label(ui, l->edge, y, available, l->status, l->meta, label, BT_LEFT, BT_TEXT_SECONDARY);
    bt_label(ui, l->edge, y, w, l->status, l->meta, mode, BT_RIGHT, BT_TEXT_SECONDARY);
    y += l->status;
    h -= l->status;
    int count = d->symbols ? BT_LETTERS : d->choices.count;
    if (!count) {
        if (*d->input) bt_label(ui, 0, y, l->w, h, l->sub, BT_STR_WRITE_BLANK,
                                BT_MIDDLE, BT_TEXT_PRIMARY);
        else if (d->spell)
            bt_wrap(ui, y, y+h, BT_STR_WRITE_SPELL_HINT, l->meta, BT_TEXT_SECONDARY, 0, true);
        return;
    }
    if (count > 1) {
        bt_mask(&ui->canvas, 0, y+(h-12)/2, 12, 12, bt_icon_caret_left_12,
                ui->color[BT_TEXT_PRIMARY]);
        bt_mask(&ui->canvas, l->w-12, y+(h-12)/2, 12, 12, bt_icon_caret_right_12,
                ui->color[BT_TEXT_PRIMARY]);
    }
    int x = 12;
    for (int i = 0; i < count; ++i) {
        int p = ((d->symbols ? d->tap : d->selected)+i)%count;
        const char *word = d->symbols ? bt_alphabet[p] : d->choices.words[p];
        bt_style style = l->row;
        int width = bt_width(ui->canvas.text, style, word) + 2*l->gap;
        if (width > l->w-24) {
            style = l->sub;
            width = bt_width(ui->canvas.text, style, word) + l->gap;
        }
        if (x+width > l->w-12) {
            if (!i) bt_wrap(ui, y, y+h, word, l->meta, BT_TEXT_PRIMARY, 0, true);
            break;
        }
        if (!i) bt_rect(&ui->canvas, x, y+2, width, h-4, ui->color[BT_BG_FOCUS]);
        bt_label(ui, x, y, width, h, style, word, BT_MIDDLE,
                 i ? BT_TEXT_PRIMARY : BT_TEXT_ON_FOCUS);
        x += width;
    }
}
