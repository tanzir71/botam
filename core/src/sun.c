/* SPDX-License-Identifier: Apache-2.0 */
#include "ui/ui.h"

/* NOAA's short equations, calculated once per local date outside the renderer.
 * Reduce to a quarter turn before evaluating sine. No platform math library. */
#define BT_PI 3.141592653589793
#define BT_RAD (BT_PI / 180)
static double bt_sin(double x) {
    while (x > BT_PI) x -= 2 * BT_PI;
    while (x < -BT_PI) x += 2 * BT_PI;
    if (x > BT_PI / 2) x = BT_PI - x;
    if (x < -BT_PI / 2) x = -BT_PI - x;
    double term = x, sum = x;
    for (int i = 2; i <= 16; i += 2) {
        term *= -x * x / (i * (i + 1));
        sum += term;
    }
    return sum;
}

static double bt_cos(double x) { return bt_sin(x + BT_PI / 2); }

bool bt_sun(double lat, double lon, int year, int month, int day, int offset,
            int *rise, int *set) {
    if (!(lat > -90 && lat < 90 && lon >= -180 && lon <= 180) ||
        month < 1 || month > 12 || day < 1 || day > 31 || offset < -840 || offset > 840)
        return false;
    int n = 275 * month / 9 - (month + 9) / 12 * (1 + (year % 4 + 2) / 3) + day - 30;
    double g = 2 * BT_PI / 365 * (n - 0.5);
    double eq = 229.18 * (0.000075 + 0.001868 * bt_cos(g) - 0.032077 * bt_sin(g)
                         - 0.014615 * bt_cos(2*g) - 0.040849 * bt_sin(2*g));
    double dec = 0.006918 - 0.399912 * bt_cos(g) + 0.070257 * bt_sin(g)
               - 0.006758 * bt_cos(2*g) + 0.000907 * bt_sin(2*g)
               - 0.002697 * bt_cos(3*g) + 0.00148 * bt_sin(3*g);
    double la = lat * BT_RAD;
    double c = (bt_cos(90.833 * BT_RAD) - bt_sin(la)*bt_sin(dec)) / (bt_cos(la)*bt_cos(dec));
    if (c < -1 || c > 1) return false;
    double lo = 0, hi = 180;
    for (int i = 0; i < 32; ++i) {
        double mid = (lo + hi) / 2;
        if (bt_cos(mid * BT_RAD) > c) lo = mid;
        else hi = mid;
    }
    double noon = 720 - 4 * lon - eq + offset;
    *rise = (int)(noon - 4 * lo + (noon < 4 * lo ? -0.5 : 0.5));
    *set = (int)(noon + 4 * lo + (noon < -4 * lo ? -0.5 : 0.5));
    return true;
}
