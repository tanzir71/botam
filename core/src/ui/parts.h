/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "gfx/gfx.h"

typedef struct {
    bt_canvas canvas;
    bt_layout l;
    uint16_t color[BT_COLORS], sky;
    void (*read_label)(void *ctx, const char *text);
    void *reader;
} bt_ui;

typedef struct { const uint8_t *mask; int size; } bt_icon;
typedef enum { BT_LEFT, BT_MIDDLE, BT_RIGHT } bt_align;
void bt_palette(bt_ui *ui, const bt_theme *theme, bool night);
void bt_label(bt_ui *ui, int x, int y, int w, int h, bt_style style, const char *s,
              bt_align align, int color);
void bt_status(bt_ui *ui, bool home, const char *title, const char *time);
void bt_clock(bt_ui *ui, const char *time, const char *date, const char *rise, const char *set);
void bt_clear_screen(bt_ui *ui);
void bt_message(bt_ui *ui, const char *title, const char *detail);
const char *bt_row_label(bt_ui *ui, const char *label, const char *brief);
void bt_title(bt_ui *ui, const char *title, const char *position);
void bt_softkeys(bt_ui *ui, const char *left, const char *middle, const char *right);
void bt_tile(bt_ui *ui, int index, bool focus, bt_icon icon, const char *label);
bool bt_row(bt_ui *ui, int y, const char *label, const char *time, bt_icon icon,
            bool fresh, bool focus);
void bt_field(bt_ui *ui, int y, const char *text);
void bt_notice(bt_ui *ui, int y, const char *text);
void bt_options(bt_ui *ui, const char *const *items, int count, int focus);
int bt_wrap(bt_ui *ui, int top, int bottom, const char *text, bt_style style, int color,
            int skip, bool paint);
void bt_page_title(bt_ui *ui, const char *title, const char *position);
int bt_choice(bt_view *v, bt_key key, int count, bt_action action);
