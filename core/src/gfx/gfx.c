/* SPDX-License-Identifier: Apache-2.0 */
#include "gfx.h"
#include <string.h>

uint16_t bt_rgb(unsigned rgb) {
    return ((rgb >> 8) & 0xf800) | ((rgb >> 5) & 0x7e0) | ((rgb >> 3) & 31);
}

static uint16_t bt_blend(uint16_t a, uint16_t b, unsigned weight) {
    unsigned inv = 255 - weight;
    unsigned r = ((a >> 11) * inv + (b >> 11) * weight + 127) / 255;
    unsigned g = (((a >> 5) & 63) * inv + ((b >> 5) & 63) * weight + 127) / 255;
    unsigned blue = ((a & 31) * inv + (b & 31) * weight + 127) / 255;
    return (r << 11) | (g << 5) | blue;
}

static void bt_blit(bt_canvas *c, int x, int y, int w, int h, uint16_t color,
                    const uint8_t *alpha, const uint16_t *src) {
    bt_audit *a = c->audit;
    if (a && a->current && (x < 0 || y < 0 || x+w > c->w || y+h > c->h))
        ++a->errors;
    if (w <= 0 || h <= 0 || x >= c->w || y >= c->h || x <= -w || y <= -h) return;
    int end = w > c->w - x ? c->w : x + w;
    int bottom = h > c->h - y ? c->h : y + h;
    for (int j = y < 0 ? 0 : y; j < bottom; ++j) {
        if (a && !alpha) memset(a->labels+j*c->w+(x < 0 ? 0 : x), 0, end-(x < 0 ? 0 : x));
        for (int i = x < 0 ? 0 : x; i < end; ++i) {
            size_t at = (size_t)(j - y) * w + i - x;
            if (a && alpha && a->current && alpha[at] > 100) {
                uint8_t *label = a->labels + j*c->w+i;
                if (*label && *label != a->current) ++a->errors;
                *label = a->current;
            }
            uint16_t *p = c->pixels + j * c->w + i;
            uint16_t value = alpha ? bt_blend(*p, color, alpha[at]) : src ? src[at] : color;
            if (*p != value) {
                *p = value;
                c->dirty[j] = true;
            }
        }
    }
}

void bt_rect(bt_canvas *c, int x, int y, int w, int h, uint16_t color) {
    bt_blit(c, x, y, w, h, color, NULL, NULL);
}

void bt_mask(void *ctx, int x, int y, int w, int h, const uint8_t *alpha, uint16_t color) {
    if (alpha) bt_blit(ctx, x, y, w, h, color, alpha, NULL);
}

void bt_image(bt_canvas *c, int x, int y, int w, int h, const uint16_t *pixels) {
    if (pixels) bt_blit(c, x, y, w, h, 0, NULL, pixels);
}

void bt_round(bt_canvas *c, int x, int y, int w, int h, int r, uint16_t color) {
    if (h <= 0 || w <= 0 || x >= c->w || y >= c->h || x <= -w || y <= -h) return;
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;
    if (r < 0 || r > 400) return;
    for (int j = y < 0 ? -y : 0; j < h && j + y < c->h; ++j) {
        int edge = j < h / 2 ? j : h - j - 1;
        int inset = 0;
        if (edge < r) {
            int dy = 2 * (r - edge) - 1;
            int dx = 2 * r - 1;
            while (dx * dx + dy * dy > 4 * r * r) {
                dx -= 2;
                ++inset;
            }
        }
        bt_rect(c, x + inset, y + j, w - 2 * inset, 1, color);
    }
}

void bt_circle(bt_canvas *c, int x, int y, int diameter, uint16_t color) {
    bt_round(c, x, y, diameter, diameter, diameter / 2, color);
}

int bt_flush(bt_canvas *c, const bt_port *port) {
    for (int y = 0; y < c->h;) {
        if (!c->dirty[y]) {
            ++y;
            continue;
        }
        int start = y;
        while (y < c->h && c->dirty[y]) ++y;
        int rc = port->display.flush(port->ctx, 0, start, c->w, y - start,
                                     c->pixels + start * c->w, c->w);
        if (rc != BT_OK) return rc;
        memset(c->dirty + start, 0, (y - start) * sizeof(bool));
    }
    return BT_OK;
}
