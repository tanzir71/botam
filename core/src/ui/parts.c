/* SPDX-License-Identifier: Apache-2.0 */
#include "parts.h"
#include "icons.h"
#include <string.h>

void bt_palette(bt_ui *ui, const bt_theme *theme, bool night) {
    for (int i = 0; i < BT_COLORS; ++i) {
        ui->color[i] = bt_rgb(theme ? theme->rgb[i][night] : bt_default[i][night]);
    }
    ui->sky = bt_rgb(night ? BT_SKY_NIGHT : BT_SKY_MORNING);
}

void bt_label(bt_ui *ui, int x, int y, int w, int h, bt_style style, const char *s,
              bt_align align, int color) {
    if (!s || !s[0] || w <= 0) return;
    bt_canvas *c = &ui->canvas;
    int width = bt_width(c->text, style, s);
    if (width > w) return;
    if (align == BT_MIDDLE) x += (w - width) / 2;
    if (align == BT_RIGHT) x += w - width;
    int base = y + (h * 100 + style.px * 66 + 100) / 200;
    bt_run(c->text, style, s, x, base, ui->color[color], bt_mask, c);
}

void bt_status(bt_ui *ui, bool home, const char *title, const char *time) {
    const bt_layout *l = &ui->l;
    int h = l->status, w = l->w, size = l->small ? 12 : 16;
    int ink = home ? BT_TEXT_ON_STAGE : BT_TEXT_PRIMARY;
    uint16_t color = ui->color[ink];
    bt_canvas *c = &ui->canvas;
    bt_rect(c, 0, 0, w, h, home ? ui->sky : ui->color[BT_BG_SCREEN]);
    int pad = l->edge / 2;
    bt_mask(c, pad, (h - size) / 2, size, size,
            l->small ? bt_icon_cell_signal_full_12 : bt_icon_cell_signal_full_16, color);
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

void bt_softkeys(bt_ui *ui, const char *left, const char *middle, const char *right) {
    const bt_layout *l = &ui->l;
    int h = l->softkey, y = l->h - h, w = l->w;
    bt_rect(&ui->canvas, 0, y, w, h, ui->color[BT_BG_SCREEN]);
    bt_rect(&ui->canvas, 0, y, w, 1, ui->color[BT_LINE_HAIR]);
    bt_label(ui, l->edge, y, w / 3, h, l->soft, left, BT_LEFT, BT_TEXT_PRIMARY);
    bt_label(ui, 0, y, w, h, l->centre, middle, BT_MIDDLE, BT_TEXT_PRIMARY);
    bt_label(ui, 0, y, w - l->edge, h, l->soft, right, BT_RIGHT, BT_TEXT_PRIMARY);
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
    int center = y + (l->tile_label ? h * 5 / 12 : h / 2 + 1);
    bt_mask(c, x + (w - icon.size) / 2, center - icon.size / 2, icon.size, icon.size,
            icon.mask, ui->color[ink]);
    if (l->tile_label) {
        bt_style style = l->sub;
        if (bt_width(c->text, style, label) > w) style = l->meta;
        bt_label(ui, x, y + h / 2, w, h / 2, style, label, BT_MIDDLE, ink);
    }
}

/* Preserve the complete primary value. Reserve space for the time only
 * after measuring it. Return whether the time was drawn. */
bool bt_row(bt_ui *ui, int y, const char *label, const char *time, bt_icon icon,
            bool fresh, bool focus) {
    const bt_layout *l = &ui->l;
    bt_canvas *c = &ui->canvas;
    int ink = focus ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY;
    int h = l->home_row, x = l->edge, right = l->w - x;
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
        bt_label(ui, x, y, available, h, l->meta, time, BT_RIGHT,
                 focus ? BT_TEXT_ON_FOCUS_SOFT : BT_TEXT_SECONDARY);
    }
    if (width > available) style = l->sub;
    if (bt_width(c->text, style, label) > available) style = l->meta;
    if (bt_width(c->text, style, label) > available) {
        size_t n = bt_break(c->text, style, label, available, false);
        char first[BT_MAX_NUMBER + 1];
        if (!n || n >= sizeof(first)) return false;
        memcpy(first, label, n);
        first[n] = 0;
        bt_label(ui, x, y, available, h / 2, style, first, BT_LEFT, ink);
        bt_label(ui, x, y + h / 2, available, h / 2, style, label + n, BT_LEFT, ink);
    } else bt_label(ui, x, y, available, h, style, label, BT_LEFT, ink);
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
    if (visible > count) visible = count;
    int first = focus < visible ? 0 : focus - visible + 1;
    for (int i = 0; i < visible; ++i) {
        int y = l->h - l->softkey - (visible - i) * l->home_row;
        bt_row(ui, y, items[first + i], NULL, (bt_icon){0}, false, first + i == focus);
    }
}
