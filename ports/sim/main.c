/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "apps/home.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 3) return 1;
    int w = atoi(argv[1]), h = atoi(argv[2]);
    bt_sim *s = bt_sim_open(w, h);
    if (!s) return 1;
    FILE *pack = fopen("build/bn.words", "rb");
    if (pack) {
        uint8_t *bytes = bt_sim_words(s);
        if (bytes) {
            size_t n = fread(bytes, 1, BT_PACK_MAX, pack);
            if (fgetc(pack) == EOF && !ferror(pack)) bt_sim_install(s, n);
        }
        fclose(pack);
    }
    char action[8], name[24];
    unsigned ms;
    int rc;
    while ((rc = scanf("%u %7s %23s", &ms, action, name)) == 3) {
        if (!strcmp(action, "ring") && ms >= s->clock) {
            bt_sim_step(s, ms, 0, 0);
            if (bt_sim_ring(s, !strcmp(name, "unknown")) != BT_OK) break;
            bt_sim_step(s, ms, 0, 0);
            continue;
        }
        int key = bt_sim_key(name);
        if (!key || ms < s->clock || (strcmp(action, "down") && strcmp(action, "up"))) break;
        bt_sim_step(s, ms, key, !strcmp(action, "up"));
    }
    int ok = rc == EOF;
    if (ok) {
        fprintf(stderr, "%dx%d, peak arena %zu bytes\n", w, h, s->core->arena.peak);
        for (int i = 0; i < w * h; ++i) {
            uint16_t p = s->screen[i];
            putchar((p >> 11) * 255 / 31);
            putchar(((p >> 5) & 63) * 255 / 63);
            putchar((p & 31) * 255 / 31);
        }
    }
    bt_sim_close(s);
    return ok && !ferror(stdout) ? 0 : 1;
}
