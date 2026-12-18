/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/parts.h"

enum bt_screen {
    BT_HOME, BT_MENU, BT_OPTIONS, BT_PREVIEW, BT_LIGHT_STATE, BT_ABOUT, BT_DETAIL
};
typedef struct {
    char name[97];
    unsigned ink, mark;
    bool logo;
    uint8_t mask[64 * 64];
} bt_brand;
struct bt_core {
    const bt_port *port;
    bt_arena arena;
    bt_ui ui;
    bt_keys keys;
    bt_stack stack;
    bt_view painted;
    bt_brand brand;
    bool torch, redraw;
    bt_event queue[32];
    unsigned count;
};
const char *bt_screen_name(bt_core *core);
void bt_render(bt_core *core);
void bt_handle(void *ctx, uint64_t ms, bt_action action, bt_key key);
void bt_start(bt_core *core, int minute, int rise, int set, int elapsed);
void bt_about(bt_core *core, bt_view v);
void bt_pair_row(bt_ui *ui, int y, int h, int index, const char *label, const char *value,
                 const uint8_t *icon, bool focus);
