/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/parts.h"

enum bt_screen { BT_HOME, BT_MENU, BT_OPTIONS, BT_PREVIEW, BT_LIGHT_STATE };
struct bt_core {
    const bt_port *port;
    bt_arena arena;
    bt_ui ui;
    bt_keys keys;
    bt_stack stack;
    bt_view painted;
    bool torch, redraw;
    bt_event queue[32];
    unsigned count;
};
const char *bt_screen_name(bt_core *core);
void bt_render(bt_core *core);
void bt_handle(void *ctx, uint64_t ms, bt_action action, bt_key key);
