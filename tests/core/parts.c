/* SPDX-License-Identifier: Apache-2.0 */
#include "ui/parts.h"
#include <stdio.h>
#include <stdlib.h>

static int bt_count(void *ctx, int x, int y, int w, int h, const uint16_t *px, int stride) {
    (void)x; (void)y; (void)px; (void)stride;
    *(int *)ctx += w * h;
    return BT_OK;
}

int main(void) {
    uint16_t pixels[128 * 160] = {0};
    bt_ui ui = {.canvas = {.pixels = pixels, .w = 128, .h = 160}};
    bt_canvas *c = &ui.canvas;
    bt_layout_init(&ui.l, c->w, c->h);
    bt_palette(&ui, NULL, false);
    int flushed = 0;
    bt_port port = {.display.flush = bt_count, .ctx = &flushed};
    uint16_t image = 123;
    uint8_t alpha = 255;
    bt_rect(c, -2, -2, 1, 1, 1);
    bt_round(c, 0, 0, 0, 0, 4, 1);
    bt_circle(c, 128, 160, 1, 1);
    bt_mask(c, 0, -1, 1, 1, &alpha, image);
    bt_image(c, -1, 0, 1, 1, &image);
    bt_flush(c, &port);
    if (flushed) return 1;
    bt_rect(c, -1, -1, 2, 2, image);
    bt_round(c, 1, 0, 1, 1, 4, image);
    bt_circle(c, 2, 0, 1, image);
    bt_mask(c, 3, 0, 1, 1, &alpha, image);
    bt_image(c, 4, 0, 1, 1, &image);
    for (int i = 0; i < 5; ++i) if (pixels[i] != image) return 1;
    bt_flush(c, &port);
    if (flushed != c->w) return 1;
    bt_stack stack = {0};
    if (!bt_push(&stack, 1, 4) || !bt_push(&stack, 2, 0) || !bt_pop(&stack) ||
        bt_top(&stack)->focus != 4 || bt_move(999, 1, 1000)) return 1;
    bt_arena a;
    void *heap = malloc(1024 * 1024);
    if (!bt_arena_init(&a, heap, 1024 * 1024)) return 1;
    c->text = bt_text_init(&a);
    if (!c->text) return 1;
    const char *digits = "+00000000000000";
    if (bt_row(&ui, 20, digits, "10:42", (bt_icon){0}, false, true)) return 1;
    bt_flush(c, &port);
    flushed = 0;
    bt_row(&ui, 20, digits, NULL, (bt_icon){0}, false, false);
    bt_row(&ui, 20 + ui.l.home_row, digits, NULL, (bt_icon){0}, false, true);
    bt_flush(c, &port);
    printf("focus: %d pixels for two rows\n", flushed);
    if (flushed != 2 * c->w * ui.l.home_row) return 1;
    bt_text_end(c->text);
    free(heap);
    return 0;
}
