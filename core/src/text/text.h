/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "arena.h"
#include <stdbool.h>

typedef struct bt_text bt_text;
typedef struct { int weight, px; } bt_style;
typedef void (*bt_paint)(void *, int, int, int, int, const uint8_t *, uint16_t);
bt_text *bt_text_init(bt_arena *a);
void bt_text_end(bt_text *t);
int bt_run(bt_text *t, bt_style style, const char *s, int x, int baseline,
           uint16_t ink, bt_paint paint, void *ctx);
int bt_width(bt_text *t, bt_style style, const char *s);
size_t bt_break(bt_text *t, bt_style style, const char *s, int width, bool ellipsis);
void bt_erase(bt_text *t, bt_style style, char *text);
