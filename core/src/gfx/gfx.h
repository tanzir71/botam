/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/ui.h"

typedef struct {
    uint8_t *labels;
    unsigned errors;
    uint8_t serial, current;
} bt_audit;

typedef struct {
    bt_audit *audit;
    uint16_t *pixels;
    int w, h;
    bool dirty[400];
    bt_text *text;
} bt_canvas;

uint16_t bt_rgb(unsigned rgb);
void bt_rect(bt_canvas *c, int x, int y, int w, int h, uint16_t color);
void bt_round(bt_canvas *c, int x, int y, int w, int h, int r, uint16_t color);
void bt_circle(bt_canvas *c, int x, int y, int diameter, uint16_t color);
void bt_mask(void *ctx, int x, int y, int w, int h, const uint8_t *alpha, uint16_t color);
void bt_image(bt_canvas *c, int x, int y, int w, int h, const uint16_t *pixels);
int bt_flush(bt_canvas *c, const bt_port *port);
