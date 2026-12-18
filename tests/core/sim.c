/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "bt_port_check.h"
#include "apps/home.h"
#include <stdio.h>
#include <string.h>

static void bt_press(bt_sim *s, bt_key key) {
    bt_sim_step(s, s->clock+10, key, 0);
    bt_sim_step(s, s->clock+30, key, 1);
}

static int bt_check_calls(bt_sim *s) {
    bt_core *core = s->core;
    bt_sim_step(s, s->clock, BT_KEY_CENTRE, 0);
    if (bt_sim_ring(s, 0) != BT_OK) return 1;
    bt_sim_step(s, s->clock+30, BT_KEY_CENTRE, 1);
    if (s->call != BT_CALL_INCOMING) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (!core->calls.quiet || s->call != BT_CALL_INCOMING) return 1;
    bt_sim_step(s, s->clock+8000, 0, 0);
    if (!core->calls.missed || core->calls.state || core->stack.depth) return 1;
    bt_press(s, BT_KEY_CALL);
    bt_press(s, BT_KEY_DOWN);
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (bt_top(&core->stack)->screen != BT_CONTACT || core->calls.contact != 1) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_7);
    bt_press(s, BT_KEY_1);
    if (bt_sim_ring(s, 0) != BT_OK) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    bt_press(s, BT_KEY_CALL);
    if (s->call != BT_CALL_ACTIVE) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_SOFT_RIGHT);
    if (s->route != BT_ROUTE_SPEAKER || !s->mute) return 1;
    bt_press(s, BT_KEY_END);
    if (bt_top(&core->stack)->screen != BT_DIAL || strcmp(core->calls.digits, "71") ||
        s->route != BT_ROUTE_EARPIECE || s->mute) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_sim_step(s, s->clock+500, 0, 0);
    if (s->call != BT_CALL_ACTIVE) return 1;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_END);
    if (core->calls.digits[0] || core->stack.depth) return 1;
    for (int i = 0; i < 2; ++i) {
        bt_press(s, BT_KEY_CENTRE);
        bt_press(s, i ? BT_KEY_4 : BT_KEY_2);
        bt_stack before = core->stack;
        if (bt_sim_ring(s, 1) != BT_OK) return 1;
        bt_sim_step(s, s->clock, 0, 0);
        if (s->call != BT_CALL_INCOMING || core->calls.person != 3) return 1;
        bt_press(s, i ? BT_KEY_SOFT_LEFT : BT_KEY_SOFT_RIGHT);
        if (core->calls.state || memcmp(&core->stack, &before, sizeof(before))) return 1;
        bt_press(s, BT_KEY_END);
    }
    if (bt_sim_ring(s, 1) == BT_OK) return 1;
    /* Simulator only: its own emergency path must refuse a fake connection. */
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_CALL);
    if (bt_top(&core->stack)->screen != BT_OFFLINE || core->calls.state) return 1;
    for (int i = 0; i < 8; ++i) if (s->files[i].len || s->keys[i].len) return 1;
    puts("call controls, interruption, no automatic answer or storage, simulated emergency: OK");
    return 0;
}

static int bt_check_messages(bt_sim *s) {
    bt_core *c = s->core;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_2);
    bt_press(s, BT_KEY_1);
    if (!c->messages.hint_until) return 1;
    bt_sim_step(s, s->clock+6000, 0, 0);
    if (c->messages.hint_until) return 1;
    for (int i = 0; i < 6; ++i) bt_press(s, BT_KEY_RIGHT);
    if (c->messages.edge != 1) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_4);
    bt_press(s, BT_KEY_4);
    bt_sim_step(s, s->clock+900, 0, 0);
    for (int i = 0; i < 3; ++i) bt_press(s, BT_KEY_4);
    bt_draft *d = &c->messages.drafts[0];
    if (strcmp(d->text, "hi") || bt_sim_ring(s, 0)) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    if (!bt_sim_scam(s)) return 1;
    bt_press(s, BT_KEY_END);
    if (bt_top(&c->stack)->screen != BT_WRITE || strcmp(d->text, "hi")) return 1;
    strcpy(d->text, "aক্তি");
    bt_press(s, BT_KEY_SOFT_RIGHT);
    if (strcmp(d->text, "a")) return 1;
    if (bt_sim_scam(s)) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (!bt_sim_scam(s)) return 1;
    puts("message hints, multi-tap, interrupted draft, joined deletion and scam block: OK");
    return 0;
}

static bool bt_contains(const void *data, size_t len, const char *needle) {
    size_t n = strlen(needle);
    const unsigned char *bytes = data;
    for (size_t i = 0; i+n <= len; ++i)
        if (bytes[i] == (unsigned char)*needle && !memcmp(bytes+i, needle, n)) return true;
    return false;
}

static void bt_log_probe(void *ctx, int level, const char *msg) {
    (void)level;
    (void)msg;
    ((bt_sim *)ctx)->alarm_id = UINT32_MAX;
}

static int bt_check_money(bt_sim *s) {
    bt_core *c = s->core;
    bt_stack *stack = &c->stack;
    const char *probe = "93726184"; /* Synthetic marker, never printed. */
    s->port.sys.log = bt_log_probe;
    s->alarm_id = 0;
    bt_press(s, BT_KEY_END);
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_5);
    bt_press(s, BT_KEY_1);
    bt_press(s, BT_KEY_0);
    bt_press(s, BT_KEY_CENTRE);
    if (!c->money.invalid || bt_top(stack)->screen != BT_FORM) return 1;
    bt_press(s, BT_KEY_7);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_CONFIRM || c->money.confirmed) return 1;
    bt_press(s, BT_KEY_SOFT_LEFT);
    if (bt_top(stack)->screen != BT_FORM) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_PIN || !c->money.confirmed) return 1;
    for (int i = 0; probe[i]; ++i) {
        bt_press(s, (bt_key)probe[i]);
        if (c->money.dots != i+1 || c->count || strcmp(bt_sim_title(s), "PIN field, not read"))
            return 1;
    }
    if (bt_sim_ring(s, 0)) return 1;
    bt_sim_step(s, s->clock, 0, 0);
    bt_press(s, BT_KEY_END);
    if (bt_top(stack)->screen != BT_PIN || c->money.dots != 8) return 1;
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_FINISHED || c->money.dots || c->money.confirmed) return 1;
    if (bt_contains(c, bt_core_size(), probe) || bt_contains(s, sizeof(*s), probe) ||
        bt_contains(s->heap, s->port.device.core_heap_bytes, probe) ||
        bt_contains(s->screen, c->ui.l.w*c->ui.l.h*2, probe) || s->alarm_id == UINT32_MAX)
        return 1;
    for (int i = 0; i < 8; ++i) if (s->files[i].len || s->keys[i].len) return 1;
    bt_press(s, BT_KEY_CENTRE);
    bt_press(s, BT_KEY_3);
    bt_press(s, BT_KEY_CENTRE);
    if (bt_top(stack)->screen != BT_CHANGED || c->money.confirmed) return 1;
    puts("confirm, PIN dots, call interruption, changed menu, memory/storage/log scan: OK");
    return 0;
}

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
        bt_sim_start(s, 642, 2026, 12, 18, 250);
        bt_sim_step(s, s->clock + 300, 0, 0);
        if (s->core->painted.screen != BT_HOME || bt_check_calls(s)) return 1;
        if (bt_check_messages(s)) return 1;
        if (bt_check_money(s)) return 1;
        bt_sim_close(s);
    }
    return 0;
}
