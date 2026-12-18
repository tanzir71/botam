/* SPDX-License-Identifier: Apache-2.0 */
#include "ui/ui.h"
#include "text/phonetic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const bt_arrows[] = {"up", "down", "left", "right"};

static void bt_report(void *ctx, uint64_t ms, bt_action action, bt_key key) {
    (void)ctx;
    static const char *const names[] = {"press", "repeat", "hold", "sos"};
    char digit[2] = {(char)key, 0};
    printf("%llu %s %s\n", (unsigned long long)ms, names[action],
           key >= BT_KEY_UP ? bt_arrows[key - BT_KEY_UP] : digit);
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    if (argc == 4 && !strcmp(argv[1], "spell")) {
        char word[BT_WORD_MAX];
        bt_spell(word, argv[2], 0);
        puts(word);
    } else if (argc == 4 && (!strcmp(argv[1], "choices") || !strcmp(argv[1], "one_press"))) {
        bt_dictionary dict;
        bt_choices out;
        uint8_t data[1024];
        size_t n = strlen(argv[3])/2;
        if (n > sizeof(data)) return 1;
        for (size_t i = 0; i < n; ++i)
            if (sscanf(argv[3]+2*i, "%2hhx", &data[i]) != 1) return 1;
        if (!bt_dictionary_load(&dict, data, n)) return 1;
        bt_suggest(&out, argv[2], !strcmp(argv[1], "one_press"), dict);
        for (int i = 0; i < out.count; ++i) puts(out.words[i]);
    } else if (!strcmp(argv[1], "keys")) {
        bt_keys keys = {.emit = bt_report};
        for (int i = 2; i + 2 < argc; i += 3) {
            bt_key key = argv[i + 2][0];
            for (int j = 0; j < 4; ++j) {
                if (!strcmp(bt_arrows[j], argv[i + 2])) key = BT_KEY_UP + j;
            }
            bt_input(&keys, strtoull(argv[i], NULL, 10), key,
                     !strcmp(argv[i + 1], "down") ? BT_KEY_ACTION_DOWN : BT_KEY_ACTION_UP);
        }
    } else if (argc == 8 && !strcmp(argv[1], "sun")) {
        int rise, set;
        if (!bt_sun(atof(argv[2]), atof(argv[3]), atoi(argv[4]), atoi(argv[5]),
                    atoi(argv[6]), atoi(argv[7]), &rise, &set)) return 1;
        printf("%d %d\n", rise, set);
    } else if (argc == 5 && !strcmp(argv[1], "sky")) {
        int progress;
        int sky = bt_sky_at(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), &progress);
        printf("%d %d\n", sky, progress);
    } else if (argc == 6 && !strcmp(argv[1], "colours")) {
        printf("%s\n", bt_night(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), atoi(argv[5]))
                       ? "night" : "day");
    } else if (argc == 4 && !strcmp(argv[1], "tints")) {
        for (int i = BT_NIGHT; i <= BT_DUSK; ++i)
            printf("#%06X\n", bt_tint(strtoul(argv[2], NULL, 16), strtoul(argv[3], NULL, 16), i));
    } else if (argc == 4 && !strcmp(argv[1], "layout")) {
        bt_layout l;
        if (!bt_layout_init(&l, atoi(argv[2]), atoi(argv[3]))) return 1;
        printf("%d %d %d %d %d %d %d %d %d %d %d\n", l.small, l.body, l.list, l.row_one,
               l.row_two, l.tw, l.th, l.tile_icon, l.tile_label, l.home_rows, l.home_clock);
    } else if (argc == 4 && !strcmp(argv[1], "theme")) {
        bt_theme t;
        int rc = bt_derive(&t, strtoul(argv[2], NULL, 16), strtoul(argv[3], NULL, 16));
        if (rc) printf("%d\n", rc);
        else for (int i = 0; i < BT_COLORS; ++i) {
            printf("#%06X #%06X\n", t.rgb[i][0], t.rgb[i][1]);
        }
    } else return 1;
    return 0;
}
