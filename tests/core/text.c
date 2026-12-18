/* SPDX-License-Identifier: Apache-2.0 */
#include "text/text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void bt_count(void *ctx, int x, int y, int w, int h, const uint8_t *mask, uint16_t ink) {
    (void)x; (void)y; (void)ink;
    for (int i = 0; i < w * h; ++i) *(int *)ctx += mask[i] != 0;
}

int main(void) {
    size_t size = 4 * 1024 * 1024;
    void *heap = malloc(size);
    if (!heap) return 1;
    for (int pass = 0; pass < 2; ++pass) {
        bt_arena arena;
        if (!bt_arena_init(&arena, heap, size)) return 1;
        bt_text *t = bt_text_init(&arena);
        if (!t) return 1;
        for (int i = 0; i < 3; ++i) {
            bt_style style = {i, 18};
            int pixels = 0;
            int w = bt_run(t, style, "Menu দুর্যোগ ঘূর্ণিঝড়", 0, 0, 1, bt_count, &pixels);
            if (!w || !pixels || bt_break(t, style, "Menu Menu", bt_width(t, style, "Menu "),
                                          false) != 4) return 1;
            const char *samples[] = {"ক্ষ Menu", "র্য Menu"};
            for (int j = 0; j < 2; ++j) {
                for (int x = 1; x < 48; ++x) {
                    size_t n = bt_break(t, style, samples[j], x, true);
                    if (n && n < 9) return 1;
                }
            }
        }
        bt_text_end(t);
        printf("Latin/Bangla: peak %zu bytes, retained %zu\n", arena.peak, arena.used);
        if (arena.used) return 1;
    }
    free(heap);
    return 0;
}
