/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "bt_port_check.h"
#include "apps/home.h"
#include <stdio.h>

static void bt_report(void *ctx, bt_check_result result, const char *what) {
    int *counts = ctx;
    ++counts[result];
    if (result == BT_CHECK_FAIL) fprintf(stderr, "failed: %s\n", what);
}

int main(void) {
    for (int small = 0; small <= 1; ++small) {
        bt_sim *s = bt_sim_open(small ? 128 : 240, small ? 160 : 320);
        if (!s) return 1;
        int counts[3] = {0};
        if (bt_port_check(&s->port, bt_report, counts)) return 1;
        printf("sim %d: %d passed, %d failed, %d skipped\n", s->port.device.width,
               counts[0], counts[1], counts[2]);
        if (counts[2] != 2) return 1;
        bt_sim_step(s, 0, BT_KEY_CENTRE, 0);
        bt_sim_step(s, 100, BT_KEY_CENTRE, 1);
        bt_view *view = bt_top(&s->core->stack);
        if (view->screen != BT_MENU || view->focus != 4) return 1;
        s->pixels = 0;
        bt_sim_step(s, 200, BT_KEY_RIGHT, 0);
        bt_sim_step(s, 300, BT_KEY_RIGHT, 1);
        if (view->focus != 5) return 1;
        bt_layout l = s->core->ui.l;
        if (!s->pixels || s->pixels > (unsigned)(l.w * (l.th + (small ? l.status : 0)))) return 1;
        bt_sim_step(s, 400, BT_KEY_SOFT_RIGHT, 0);
        bt_sim_step(s, 500, BT_KEY_SOFT_RIGHT, 1);
        if (bt_top(&s->core->stack)->screen != BT_HOME) return 1;
        bt_sim_close(s);
    }
    return 0;
}
