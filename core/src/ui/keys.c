/* SPDX-License-Identifier: Apache-2.0 */
#include "ui.h"

static bool bt_arrow(bt_key key) {
    return key >= BT_KEY_UP && key <= BT_KEY_RIGHT;
}

/* A release exactly on a repeat boundary cancels that repeat. Holds are
 * inclusive. Drain timers in time order even when the port wakes up late. */
static uint32_t bt_due(bt_keys *k, uint64_t now, bt_key releasing) {
    for (;;) {
        bt_held *first = NULL;
        for (unsigned i = 0; i < sizeof(k->held) / sizeof(*k->held); ++i) {
            bt_held *h = &k->held[i];
            if (!h->key || !h->due) continue;
            if (h->key == releasing && h->action == BT_REPEAT && h->due == now) continue;
            if (!first || h->due < first->due) first = h;
        }
        if (!first) return UINT32_MAX;
        if (first->due > now) return (uint32_t)(first->due - now);
        k->emit(k->ctx, first->due, first->action, first->key);
        if (first->action == BT_REPEAT) {
            first->due += BT_REPEAT_NEXT_MS;
        } else if (first->action == BT_HOLD && first->key == BT_KEY_5) {
            first->action = BT_SOS;
            first->due += BT_SOS_HOLD_MS - BT_HOLD_MS;
        } else first->due = 0;
    }
}

uint32_t bt_tick(bt_keys *keys, uint64_t ms) {
    return bt_due(keys, ms, 0);
}

void bt_input(bt_keys *keys, uint64_t ms, bt_key key, bt_key_action action) {
    if (!key) return;
    bt_due(keys, ms, action == BT_KEY_ACTION_UP ? key : 0);
    bt_held *slot = NULL;
    for (unsigned i = 0; i < sizeof(keys->held) / sizeof(*keys->held); ++i) {
        bt_held *h = &keys->held[i];
        if (!h->key) slot = h;
        if (h->key != key) continue;
        if (action == BT_KEY_ACTION_UP) {
            if (h->due && h->action == BT_HOLD) keys->emit(keys->ctx, ms, BT_PRESS, key);
            *h = (bt_held){0};
        }
        return;
    }
    if (!slot || action != BT_KEY_ACTION_DOWN) return;
    if (bt_arrow(key)) {
        *slot = (bt_held){ms + BT_REPEAT_FIRST_MS, key, BT_REPEAT};
        keys->emit(keys->ctx, ms, BT_PRESS, key);
    } else *slot = (bt_held){ms + BT_HOLD_MS, key, BT_HOLD};
}

bt_view *bt_top(bt_stack *s) { return &s->views[s->depth]; }

bool bt_push(bt_stack *s, int screen, int focus) {
    if (s->depth + 1 >= sizeof(s->views) / sizeof(*s->views)) return false;
    s->views[++s->depth] = (bt_view){screen, focus};
    return true;
}

bool bt_pop(bt_stack *s) {
    if (!s->depth) return false;
    --s->depth;
    return true;
}

int bt_move(int index, int delta, int count) {
    if (count <= 0) return 0;
    int n = (int)(((int64_t)index + delta) % count);
    return n < 0 ? n + count : n;
}
