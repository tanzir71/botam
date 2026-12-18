/* SPDX-License-Identifier: Apache-2.0 */
#include "parts.h"
#include "icons.h"
#include "words.h"
#include <stdio.h>
#include <string.h>

void bt_palette(bt_ui *ui, const bt_theme *theme, bool night) {
    for (int i = 0; i < BT_COLORS; ++i) {
        ui->color[i] = bt_rgb(theme ? theme->rgb[i][night] : bt_default[i][night]);
    }
    ui->sky = bt_rgb(night ? BT_SKY_NIGHT : BT_SKY_MORNING);
}

void bt_clear_screen(bt_ui *ui) {
    bt_rect(&ui->canvas, 0, 0, ui->l.w, ui->l.h, ui->color[BT_BG_SCREEN]);
}

void bt_message(bt_ui *ui, const char *title, const char *detail) {
    const bt_layout *l = &ui->l;
    int mid = l->status + l->body / 2;
    bt_label(ui, 0, mid - l->home_row, l->w, l->home_row, l->heading, title,
             BT_MIDDLE, BT_TEXT_PRIMARY);
    bt_label(ui, 0, mid, l->w, l->home_row, l->sub, detail, BT_MIDDLE, BT_TEXT_SECONDARY);
}

void bt_clock(bt_ui *ui, const char *time, const char *date, const char *rise, const char *set) {
    const bt_layout *l = &ui->l;
    bt_canvas *c = &ui->canvas;
    int w = l->w, top = l->status, height = l->home_clock;
    int middle = top + height / 2;
    bt_rect(c, 0, top, w, height, ui->sky);
    bool line = !l->small && height >= l->clock.px + l->status * 2;
    int clock_y = middle - (line ? l->status - 1 : l->meta.px - 3);
    bt_label(ui, 0, clock_y - l->clock.px / 2, w, l->clock.px, l->clock, time,
             BT_MIDDLE, BT_TEXT_ON_STAGE);
    int date_y = clock_y + l->clock.px / 2 + l->gap;
    bt_label(ui, 0, date_y - l->status / 2, w, l->status, l->small ? l->meta : l->sub,
             date, BT_MIDDLE, BT_TEXT_ON_STAGE);
    /* The fixed preview time is 247 of 640 daylight minutes after sunrise. */
    int y = top + height - (line ? l->status - 3 : 1);
    int x = line ? w * 29 / 100 : 0;
    int span = w - 2 * x, sun = x + span * 247 / 640;
    if (!line) {
        bt_rect(c, 0, y - 1, sun, 2, ui->color[BT_ACCENT_MARK]);
        return;
    }
    bt_label(ui, 0, y - l->status / 2, x - l->gap, l->status, l->bar, rise,
             BT_RIGHT, BT_TEXT_ON_STAGE);
    bt_label(ui, w - x + l->gap, y - l->status / 2, x - l->gap, l->status, l->bar, set,
             BT_LEFT, BT_TEXT_ON_STAGE);
    bt_rect(c, x, y - 1, span, 2, ui->color[BT_TEXT_ON_FOCUS_SOFT]);
    bt_rect(c, x, y - 1, sun - x, 2, ui->color[BT_TEXT_ON_STAGE]);
    bt_circle(c, sun - l->dot / 2, y - l->dot / 2, l->dot, ui->color[BT_ACCENT_MARK]);
}

void bt_label(bt_ui *ui, int x, int y, int w, int h, bt_style style, const char *s,
              bt_align align, int color) {
    if (!s || !s[0]) return;
    bt_canvas *c = &ui->canvas;
    int width = bt_width(c->text, style, s);
    while (width > w && style.px > 8) {
        --style.px;
        width = bt_width(c->text, style, s);
    }
    if (width > w || !width || y < 0 || y+h > c->h) {
        if (c->audit) ++c->audit->errors;
        if (width > w) return;
    }
    if (align == BT_MIDDLE) x += (w - width) / 2;
    if (align == BT_RIGHT) x += w - width;
    if (ui->read_label) ui->read_label(ui->reader, bt_local(c->text, s));
    int base = y + (h * 100 + style.px * 66 + 100) / 200;
    /* Thai tone marks may stack above a vowel in the status line. */
    if (!y && strstr(bt_local(c->text, s), "\xe0\xb8")) base += 2;
    if (c->audit) c->audit->current = ++c->audit->serial;
    bt_run(c->text, style, s, x, base, ui->color[color], bt_mask, c);
    if (c->audit) c->audit->current = 0;
}

void bt_status(bt_ui *ui, bool home, const char *title, const char *time) {
    const bt_layout *l = &ui->l;
    int h = l->status, w = l->w, size = l->small ? 12 : 16;
    int signal = l->small ? 12 : 14;
    int ink = home ? BT_TEXT_ON_STAGE : BT_TEXT_PRIMARY;
    uint16_t color = ui->color[ink];
    bt_canvas *c = &ui->canvas;
    bt_rect(c, 0, 0, w, h, home ? ui->sky : ui->color[BT_BG_SCREEN]);
    int pad = l->edge / 2;
    bt_mask(c, pad + 1, (h - signal) / 2, signal, signal,
            l->small ? bt_icon_cell_signal_full_12 : bt_icon_cell_signal_full_14, color);
    bt_mask(c, w - pad - size, (h - size) / 2, size, size,
            l->small ? bt_icon_battery_high_12 : bt_icon_battery_high_16, color);
    int x = pad + size + l->gap / 2;
    bt_style style = l->bar;
    if (l->small) style = (bt_style)BT_SMALL_TYPE_STATUS_TITLE;
    int available = w - 2 * x;
    if (time) {
        bt_label(ui, x, 0, available, h, l->bar, time, BT_RIGHT, ink);
        available -= bt_width(c->text, l->bar, time) + l->gap;
    }
    bt_label(ui, x, 0, available, h, style, title, BT_LEFT, ink);
}

void bt_title(bt_ui *ui, const char *title, const char *position) {
    const bt_layout *l = &ui->l;
    if (!l->title) {
        bt_status(ui, false, title, position);
        return;
    }
    int w = l->w - 2 * l->edge;
    bt_label(ui, l->edge, l->status, w, l->title, l->meta, position, BT_RIGHT, BT_TEXT_SECONDARY);
    if (position) w -= bt_width(ui->canvas.text, l->meta, position) + l->gap;
    bt_label(ui, l->edge, l->status, w, l->title, l->heading, title, BT_LEFT, BT_TEXT_PRIMARY);
}

void bt_page_title(bt_ui *ui, const char *title, const char *position) {
    if (ui->l.small) bt_status(ui, false, title, position);
    else {
        bt_status(ui, false, BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
        bt_title(ui, title, position);
    }
}

/* Count or paint whole lines, keeping the last baseline above the hint strip. */
int bt_wrap(bt_ui *ui, int top, int bottom, const char *text, bt_style style, int color,
            int skip, bool paint) {
    const bt_layout *l = &ui->l;
    int count = 0, width = l->w - 2*l->edge, h = style.px + l->gap/2;
    text = bt_local(ui->canvas.text, text);
    while (*text) {
        char line[256];
        size_t n = bt_break(ui->canvas.text, style, text, width, false);
        if (!n || n >= sizeof(line)) break;
        if (paint && count >= skip && top+h <= bottom) {
            memcpy(line, text, n);
            line[n] = 0;
            bt_label(ui, l->edge, top, width, h, style, line, BT_LEFT, color);
            top += h;
        }
        ++count;
        text += n;
        while (*text == ' ') ++text;
    }
    return count;
}

int bt_choice(bt_view *v, bt_key key, int count, bt_action action) {
    if (key == BT_KEY_UP || key == BT_KEY_DOWN) {
        int delta = key == BT_KEY_UP ? -1 : 1;
        if (action != BT_REPEAT || (v->focus+delta >= 0 && v->focus+delta < count))
            v->focus = bt_move(v->focus, delta, count);
    } else if (key == BT_KEY_CENTRE) return v->focus;
    else if (key >= BT_KEY_1 && key <= BT_KEY_9 && (int)key - '0' <= count)
        return (v->focus = key - BT_KEY_1);
    return -1;
}

void bt_softkeys(bt_ui *ui, const char *left, const char *middle, const char *right) {
    const bt_layout *l = &ui->l;
    int h = l->softkey, y = l->h - h, w = l->w;
    bt_rect(&ui->canvas, 0, y, w, h, ui->color[BT_BG_SCREEN]);
    bt_rect(&ui->canvas, 0, y, w, 1, ui->color[BT_LINE_HAIR]);
    int side = w/3;
    bt_label(ui, 1, y, side-2, h, l->soft, left, BT_LEFT, BT_TEXT_PRIMARY);
    bt_label(ui, side, y, w-2*side, h, l->centre, middle, BT_MIDDLE, BT_TEXT_PRIMARY);
    bt_label(ui, w-side, y, side-2, h, l->soft, right, BT_RIGHT, BT_TEXT_PRIMARY);
}

void bt_tile(bt_ui *ui, int index, bool focus, bt_icon icon, const char *label) {
    const bt_layout *l = &ui->l;
    int w = l->tw, h = l->th, x = index % 3 * w, y = l->status + index / 3 * h;
    int ink = focus ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY;
    int digit = focus ? BT_ACCENT_ON_FOCUS : BT_TEXT_SECONDARY;
    bt_canvas *c = &ui->canvas;
    bt_rect(c, x, y, w, h, ui->color[focus ? BT_BG_FOCUS : BT_BG_SCREEN]);
    char key[] = {(char)('1' + index), 0};
    int dx = x + l->edge * 3 / 4;
    int dh = l->small ? l->status : l->sub.px + l->gap;
    bt_label(ui, dx, y, w, dh, l->small ? l->meta : l->sub, key, BT_LEFT, digit);
    if (focus) bt_rect(c, dx, y + dh - 3, l->gap, 2, ui->color[digit]);
    int center = y + (l->tile_label ? h * 5 / 12 + 1 : h / 2 + 1);
    bt_mask(c, x + (w - icon.size) / 2, center - icon.size / 2, icon.size, icon.size,
            icon.mask, ui->color[ink]);
    if (l->tile_label) {
        bt_style style = l->sub;
        if (bt_width(c->text, style, label) > w) style = l->meta;
        bt_label(ui, x, y + h / 2 - 1, w, h / 2, style, label, BT_MIDDLE, ink);
    }
}

const char *bt_row_label(bt_ui *ui, const char *label, const char *brief) {
    const bt_layout *l = &ui->l;
    int space = l->w - 2 * l->edge - (l->icon ? l->icon + l->gap : 0);
    return bt_width(ui->canvas.text, l->row, label) <= space ? label : brief;
}

/* Preserve the complete primary value. Reserve space for the time only
 * after measuring it. Return whether the time was drawn. */
bool bt_row(bt_ui *ui, int y, const char *label, const char *time, bt_icon icon,
            bool fresh, bool focus) {
    const bt_layout *l = &ui->l;
    bt_canvas *c = &ui->canvas;
    int ink = focus ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY;
    int h = l->home_row, x = l->edge, right = l->w - x;
    label = bt_local(c->text, label);
    bool rtl = bt_rtl(label);
    bt_rect(c, 0, y, l->w, h, ui->color[focus ? BT_BG_FOCUS : BT_BG_SCREEN]);
    if (l->icon && icon.mask) {
        bt_mask(c, x, y + (h - icon.size) / 2, icon.size, icon.size, icon.mask, ui->color[ink]);
        x += icon.size + l->gap;
    }
    if (fresh) {
        bt_circle(c, right - l->dot, y + (h - l->dot) / 2, l->dot, ui->color[BT_ACCENT_MARK]);
        right -= l->dot + l->gap;
    }
    bt_style style = l->row;
    int available = right - x, width = bt_width(c->text, style, label);
    bool show = time && width + l->gap + bt_width(c->text, l->meta, time) <= available;
    if (show) {
        bt_label(ui, x, y, available, h, l->meta, time, rtl ? BT_LEFT : BT_RIGHT,
                 focus ? BT_TEXT_ON_FOCUS_SOFT : BT_TEXT_SECONDARY);
    }
    if (width > available) style = l->sub;
    if (bt_width(c->text, style, label) > available) style = l->meta;
    if (!rtl && bt_width(c->text, style, label) > available && h >= 2*style.px) {
        size_t n = bt_break(c->text, style, label, available, false);
        char first[256];
        if (!n || n >= sizeof(first)) return false;
        memcpy(first, label, n);
        first[n] = 0;
        bt_label(ui, x, y, available, h / 2, style, first, BT_LEFT, ink);
        bt_label(ui, x, y + h / 2, available, h / 2, style, label + n, BT_LEFT, ink);
    } else bt_label(ui, x, y, available, h, style, label, rtl ? BT_RIGHT : BT_LEFT, ink);
    return show;
}

void bt_field(bt_ui *ui, int y, const char *text) {
    const bt_layout *l = &ui->l;
    bt_round(&ui->canvas, l->edge, y, l->w - 2 * l->edge, l->field, l->radius,
             ui->color[BT_BG_RAISED]);
    bt_label(ui, 0, y, l->w, l->field, l->row, text, BT_MIDDLE, BT_TEXT_PRIMARY);
}

void bt_notice(bt_ui *ui, int y, const char *text) {
    const bt_layout *l = &ui->l;
    bt_rect(&ui->canvas, 0, y, l->w, l->row_one, ui->color[BT_BG_NOTICE]);
    bt_label(ui, 0, y, l->w, l->row_one, l->sub, text, BT_MIDDLE, BT_TEXT_PRIMARY);
}

void bt_options(bt_ui *ui, const char *const *items, int count, int focus) {
    const bt_layout *l = &ui->l;
    int visible = l->body / l->home_row;
    if (visible > 5) visible = 5;
    if (visible > count) visible = count;
    int first = focus < visible ? 0 : focus - visible + 1;
    bt_rect(&ui->canvas, 0, l->h - l->softkey - visible * l->home_row - 2,
            l->w, 2, ui->color[BT_LINE_HAIR]);
    for (int i = 0; i < visible; ++i) {
        int y = l->h - l->softkey - (visible - i) * l->home_row;
        char row[128];
        const char *label = bt_local(ui->canvas.text, items[first+i]);
        if (count > 1 && count <= 4) {
            snprintf(row, sizeof(row), "%d  %s", i+1, label);
            label = row;
        }
        bt_row(ui, y, label, NULL, (bt_icon){0}, false, first+i == focus);
    }
}
