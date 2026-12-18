/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "botam/port.h"

/* The build selects one exact board, including its panel and wiring. */
enum { BT_PANEL_W = BT_LCD_WIDTH, BT_PANEL_H = BT_LCD_HEIGHT, BT_ARENA_BYTES = 3840 * 1024 };

typedef struct {
    uint64_t clock;
    uint32_t last;
    _Alignas(32) uint16_t panel[BT_PANEL_W * BT_PANEL_H];
} bt_handheld;

int bt_handheld_init(bt_handheld *phone, bt_port *port);
uint32_t bt_handheld_step(bt_core *core, const bt_port *port);
