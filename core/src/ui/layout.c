/* SPDX-License-Identifier: Apache-2.0 */
#include "ui.h"

static int bt_fit(int height, int row) {
    static const int offsets[] = {0, 1, -1, 2, -2, 3, -3};
    for (int i = 0; i < 7; ++i) {
        int r = row + offsets[i];
        int cut = 100 * (height % r);
        if (cut >= 30 * r && cut <= 86 * r) return r;
    }
    return row;
}

bool bt_layout_init(bt_layout *l, int w, int h) {
    if (w < 128 || w > 320 || h < 128 || h > 400) return false;
    bool small = w < 220 || h < 220;
#define BT_SIZE(k) (small ? BT_SMALL_##k : BT_MAIN_##k)
#define BT_TYPE(k) (small ? (bt_style)BT_SMALL_TYPE_##k : (bt_style)BT_MAIN_TYPE_##k)
    *l = (bt_layout){
        .w = w, .h = h, .small = small, .status = BT_SIZE(STATUS), .title = BT_SIZE(TITLE),
        .softkey = BT_SIZE(SOFTKEY), .edge = BT_SIZE(EDGE), .gap = BT_SIZE(GAP),
        .dot = BT_SIZE(NEW_DOT), .icon = small ? 0 : BT_MAIN_ICON_ROW,
        .field = BT_SIZE(FIELD), .radius = BT_SIZE(RADIUS_FIELD), .home_row = BT_SIZE(ROW_ONE),
        .clock = BT_TYPE(CLOCK), .row = BT_TYPE(ROW), .sub = BT_TYPE(SUB), .meta = BT_TYPE(META),
        .bar = BT_TYPE(STATUS), .soft = BT_TYPE(SOFTKEY), .centre = BT_TYPE(SOFTKEY_CENTRE),
        .heading = BT_TYPE(TITLE), .name = small ? (bt_style)BT_SMALL_TYPE_TITLE :
                                                   (bt_style)BT_MAIN_TYPE_NAME,
        .amount = BT_TYPE(AMOUNT)
    };
    l->body = h - l->status - l->softkey;
    l->list = l->body - l->title;
    l->row_one = bt_fit(l->list, l->home_row);
    l->row_two = bt_fit(l->list, BT_SIZE(ROW_TWO));
    l->tw = w / 3;
    l->th = l->body / 3;
    l->tile_icon = BT_SIZE(ICON_TILE) - (l->th < (small ? 34 : 74) ? 6 : 0);
    l->tile_label = l->th >= (small ? 54 : 58);
    l->home_rows = (l->body - BT_SIZE(HOME_CLOCK_MIN)) / l->home_row;
    if (l->home_rows > 4) l->home_rows = 4;
    l->home_clock = l->body - l->home_rows * l->home_row;
    return true;
}
