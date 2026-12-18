/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "botam/port.h"
#include "tokens.h"
#include "text/text.h"

typedef struct {
    int w, h, status, title, softkey, edge, gap, dot, icon, field, radius, home_row;
    int body, list, row_one, row_two, tw, th, tile_icon, home_rows, home_clock;
    bool small, tile_label;
    bt_style clock, row, sub, meta, bar, soft, centre, heading;
} bt_layout;
bool bt_layout_init(bt_layout *l, int w, int h);

typedef struct { unsigned rgb[BT_COLORS][2]; } bt_theme;
enum bt_refusal { BT_ACCEPT, BT_LIGHT, BT_RED, BT_FAINT };
enum bt_refusal bt_derive(bt_theme *theme, unsigned ink, unsigned mark);

typedef enum { BT_PRESS, BT_REPEAT, BT_HOLD, BT_SOS } bt_action;
typedef void (*bt_emit)(void *, uint64_t, bt_action, bt_key);
typedef struct {
    uint64_t due;
    bt_key key;
    bt_action action;
} bt_held;
typedef struct {
    bt_held held[16];
    bt_emit emit;
    void *ctx;
} bt_keys;
void bt_input(bt_keys *keys, uint64_t ms, bt_key key, bt_key_action action);
uint32_t bt_tick(bt_keys *keys, uint64_t ms);

typedef struct { int screen, focus; } bt_view;
typedef struct { bt_view views[8]; unsigned depth; } bt_stack;
bt_view *bt_top(bt_stack *s);
bool bt_push(bt_stack *s, int screen, int focus);
bool bt_pop(bt_stack *s);
int bt_move(int index, int delta, int count);
