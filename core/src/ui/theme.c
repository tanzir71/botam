/* SPDX-License-Identifier: Apache-2.0 */
#include "ui.h"

/* Linear light scaled by 10^7, then weighted in ten-thousandths. */
static uint64_t bt_light(unsigned rgb) {
    return 2126ull * bt_linear[(rgb >> 16) & 255] + 7152ull * bt_linear[(rgb >> 8) & 255]
         + 722ull * bt_linear[rgb & 255] + 5000000000ull;
}

static bool bt_contrast(unsigned a, unsigned b, unsigned tenths) {
    uint64_t x = bt_light(a), y = bt_light(b);
    return x > y ? x * 10 >= y * tenths : y * 10 >= x * tenths;
}

static unsigned bt_mix(unsigned a, unsigned b, unsigned percent) {
    unsigned result = 0;
    for (int shift = 0; shift <= 16; shift += 8) {
        unsigned v = ((a >> shift) & 255) * (100 - percent) + ((b >> shift) & 255) * percent;
        unsigned q = v / 100;
        if (v % 100 > 50 || (v % 100 == 50 && (q & 1))) ++q;
        result |= q << shift;
    }
    return result;
}

static unsigned bt_until(unsigned a, unsigned b, unsigned x, unsigned y, unsigned want) {
    for (int i = 0; i <= 100; i += 2) {
        unsigned c = bt_mix(a, b, i);
        if (bt_contrast(c, x, want) && bt_contrast(c, y, want)) return c;
    }
    return b;
}

unsigned bt_tint(unsigned ink, unsigned mark, enum bt_sky sky) {
    static const unsigned tint[] = {0, 0xA04A6E, 0x12899B, 0x0E6F9E, 0x6F5F9C};
    static const int share[] = {45, 48, 50, 45, 54};
    for (int i = share[sky]; i > 0; i -= 2) {
        unsigned c = bt_mix(ink, tint[sky], i);
        if (bt_contrast(c, BT_DAY_BG_SCREEN, 70) && bt_contrast(c, mark, 30)) return c;
    }
    return ink;
}

enum bt_sky bt_sky_at(int minute, int rise, int set, int *progress) {
    *progress = -1;
    if (set <= rise || minute < rise - 40 || minute >= set + 40) return BT_NIGHT;
    int span = set - rise, elapsed = (minute - rise) * 1000;
    int value = elapsed / span, remainder = 2 * (elapsed % span);
    if (remainder > span || (remainder == span && (value & 1))) ++value;
    *progress = value < 0 ? 0 : value > 1000 ? 1000 : value;
    if (minute < rise + 30) return BT_DAWN;
    if (minute >= set - 40) return BT_DUSK;
    return minute < (rise + set) / 2 - 60 ? BT_MORNING : BT_DAY;
}

bool bt_night(int minute, int from, int to, int override) {
    if (override >= 0) return override != 0;
    return from < to ? minute >= from && minute < to : minute >= from || minute < to;
}

enum bt_refusal bt_derive(bt_theme *theme, unsigned ink, unsigned mark) {
    unsigned white = BT_DAY_BG_SCREEN, danger = BT_DAY_BG_DANGER;
    if (!bt_contrast(ink, white, 100)) return BT_LIGHT;
    unsigned r = ink >> 16, g = (ink >> 8) & 255, b = ink & 255;
    if (r > 60 && 5 * r > 8 * (g > b ? g : b)) return BT_RED;
    if (!bt_contrast(mark, ink, 45)) return BT_FAINT;
    unsigned deep = bt_mix(ink, 0, 45), lift = bt_mix(ink, white, 12);
    unsigned raised = bt_mix(white, ink, 8), notice = bt_mix(white, mark, 22);
    unsigned soft = bt_until(white, ink, white, raised, 50);
    *theme = (bt_theme){.rgb = {
        [BT_BG_SCREEN] = {white, deep}, [BT_BG_RAISED] = {raised, ink},
        [BT_BG_FOCUS] = {ink, white}, [BT_BG_STAGE] = {ink, ink},
        [BT_BG_NOTICE] = {notice, lift}, [BT_BG_DANGER] = {danger, danger},
        [BT_TEXT_PRIMARY] = {ink, white},
        [BT_TEXT_SECONDARY] = {soft, bt_until(ink, white, deep, ink, 50)},
        [BT_TEXT_ON_FOCUS] = {white, deep},
        [BT_TEXT_ON_FOCUS_SOFT] = {bt_until(ink, white, ink, ink, 50), soft},
        [BT_TEXT_ON_STAGE] = {white, white},
        [BT_ACCENT_MARK] = {mark, mark}, [BT_ACCENT_ON_FOCUS] = {mark, ink},
        [BT_STATE_IN] = {BT_DAY_STATE_IN, bt_until(BT_NIGHT_STATE_IN, white, deep, ink, 45)},
        [BT_STATE_OUT] = {BT_DAY_STATE_OUT, bt_until(BT_NIGHT_STATE_OUT, white, deep, ink, 45)},
        [BT_LINE_HAIR] = {bt_mix(white, ink, 18), lift}
    }};
    return BT_ACCEPT;
}
