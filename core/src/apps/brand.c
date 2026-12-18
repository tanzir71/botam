/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "icons.h"
#include "words.h"

static void bt_mark(bt_ui *ui, int size, int x, int y, int angle, int elapsed) {
    int r = size * BT_MARK_RING_RADIUS / BT_MARK_BOX;
    int line = (size * BT_MARK_RING_WIDTH + 100) / BT_MARK_BOX;
    int sun = size * BT_MARK_SUN_RADIUS / 100;
    int key = size * BT_MARK_KEY_RADIUS / 100;
    if (size < 40) {
        r = size * BT_MARK_SMALL_RING_RADIUS / BT_MARK_BOX;
        line = (size * BT_MARK_SMALL_RING_WIDTH + 100) / BT_MARK_BOX;
        key = size * BT_MARK_SMALL_KEY_RADIUS / 100;
        sun = size * BT_MARK_SMALL_SUN_RADIUS / 100;
    }
    bt_canvas *c = &ui->canvas;
    bt_circle(c, x - key/2, y - key/2, key, ui->color[BT_TEXT_ON_STAGE]);
    int arc = elapsed * 450 / BT_START_MS;
    int gap = size < 40 ? BT_MARK_SMALL_SUN_GAP_DEG : BT_MARK_SUN_GAP_DEG;
    if (arc > 360 - 2 * gap) arc = 360 - 2 * gap;
    uint16_t ring = ((ui->sky & 0xf7de) >> 1) + 0x8410;
    for (int i = 0; i < arc; ++i) {
        int a = (angle + gap + i) % 360;
        int dx = r * bt_sine[a] / 1000, dy = r * bt_sine[(a+90)%360] / 1000;
        bt_circle(c, x + dx - line/2, y - dy - line/2, line, ring);
    }
    if (elapsed >= BT_START_MS / 2) {
        int a = (angle + 360 - (BT_START_MS - elapsed) * 90 / BT_START_MS) % 360;
        bt_circle(c, x + r * bt_sine[a] / 1000 - sun/2,
                  y - r * bt_sine[(a+90)%360] / 1000 - sun/2, sun, ui->color[BT_ACCENT_MARK]);
    }
}

static void bt_logo(bt_ui *ui, const bt_brand *brand, int x, int top, int size) {
    for (int i = 0; i < size; ++i) {
        uint8_t row[48];
        for (int j = 0; j < size; ++j)
            row[j] = brand->mask[(i*64/size)*64 + j*64/size];
        bt_mask(&ui->canvas, x-size/2, top+i, size, 1, row, ui->color[BT_TEXT_ON_STAGE]);
    }
}

void bt_start(bt_core *core, int minute, int rise, int set, int elapsed) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    bt_brand *brand = &core->brand;
    int progress, x = l->w/2, y = l->h/2 - l->gap;
    enum bt_sky sky = bt_sky_at(minute, rise, set, &progress);
    uint16_t old = ui->sky;
    ui->sky = bt_rgb(bt_tint(brand->ink, brand->mark, sky));
    bt_rect(&ui->canvas, 0, 0, l->w, l->h, ui->sky);
    int size = l->w * BT_MARK_PERCENT / 100;
    if (size > l->body) size = l->body;
    if (brand->logo) {
        size = l->small ? 32 : 48;
        bt_logo(ui, brand, x, y-size, size);
    } else {
        bt_mark(ui, size, x, y, (minute / 4 + 180) % 360, elapsed);
    }
    if (brand->name[0]) {
        int top = y + (brand->logo ? l->gap : size/2);
        bt_style style = l->heading;
        if (bt_width(ui->canvas.text, style, brand->name) > l->w) style = l->meta;
        bt_label(ui, 0, top, l->w, l->home_row, style, brand->name, BT_MIDDLE, BT_TEXT_ON_STAGE);
    }
    ui->sky = old;
    core->painted.screen = -1;
}

void bt_pair_row(bt_ui *ui, int y, int h, int index, const char *label, const char *value,
                 const uint8_t *icon, bool focus) {
    const bt_layout *l = &ui->l;
    int x = l->edge, mid = h/2;
    int fg = focus ? BT_TEXT_ON_FOCUS : BT_TEXT_PRIMARY;
    int sub = focus ? BT_TEXT_ON_FOCUS_SOFT : BT_TEXT_SECONDARY;
    bt_rect(&ui->canvas, 0, y, l->w, h, ui->color[focus ? BT_BG_FOCUS : BT_BG_SCREEN]);
    if (index) {
        char digit[] = {(char)('0' + index), 0};
        bt_label(ui, x, y, l->meta.px, h, l->meta, digit, BT_LEFT,
                 focus ? BT_ACCENT_ON_FOCUS : sub);
        x += l->meta.px + l->gap/2;
    }
    if (icon && l->icon) {
        bt_mask(&ui->canvas, x, y + mid - l->icon/2, l->icon, l->icon, icon, ui->color[fg]);
        x += l->icon + l->gap;
    }
    int w = l->w - x - l->edge;
    bt_style style = bt_width(ui->canvas.text, l->sub, value) > w ? l->meta : l->sub;
    bt_label(ui, x, y+2, w, mid, l->row, label, BT_LEFT, fg);
    bt_label(ui, x, y+mid-2, w, mid, style, value, BT_LEFT, sub);
}

void bt_about(bt_core *core, bt_view v) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    const char *labels[] = {BT_STR_DEMO_MODEL, BT_STR_DEMO_SOFTWARE,
                            BT_STR_DEMO_SOURCE, BT_STR_DEMO_HELP};
    const char *detail[] = {core->brand.name[0] ? core->brand.name : BT_STR_DEMO_BRAND,
                            BT_STR_DEMO_VERSION, BT_STR_DEMO_LICENCE, BT_STR_DEMO_SITE};
    const uint8_t *icons[] = {bt_icon_phone_22, bt_icon_gear_six_22,
                              bt_icon_globe_22, bt_icon_chat_text_22};
    bt_status(ui, false, BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
    if (v.screen == BT_DETAIL) {
        int size = l->home_row;
        uint16_t old = ui->sky;
        ui->sky = ui->color[BT_BG_STAGE];
        bt_rect(&ui->canvas, 0, l->status, l->w, size, ui->sky);
        if (!v.focus && core->brand.logo)
            bt_logo(ui, &core->brand, l->w/2, l->status, size);
        else bt_mark(ui, size, l->w/2, l->status+size/2, BT_MARK_REST_ANGLE_DEG, BT_START_MS);
        ui->sky = old;
        bt_message(ui, labels[v.focus], detail[v.focus]);
        bt_label(ui, 0, l->h - l->softkey - l->status, l->w, l->status, l->meta,
                 l->small ? BT_STR_DEMO_BRAND : BT_STR_ABOUT_BUILT_WITH,
                 BT_MIDDLE, BT_TEXT_SECONDARY);
        bt_softkeys(ui, NULL, NULL, BT_STR_KEY_BACK);
        return;
    }
    bt_title(ui, l->small ? BT_STR_DEMO_ABOUT : BT_STR_ABOUT_TITLE, NULL);
    int count = l->list / l->row_two;
    int first = v.focus < count ? 0 : v.focus - count + 1;
    for (int i = first; i < 4 && i <= first + count; ++i) {
        int y = l->status + l->title + (i - first)*l->row_two;
        bt_pair_row(ui, y, l->row_two, i+1, labels[i], detail[i], icons[i], i == v.focus);
    }
    bt_softkeys(ui, l->small ? BT_STR_KEY_MORE : BT_STR_SAFE_LICENCES,
                BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
}
