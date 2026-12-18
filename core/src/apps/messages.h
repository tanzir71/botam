/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/parts.h"

typedef struct {
    char text[512];
    int digit, tap;
    uint64_t commit;
    bool full, numbers, symbols;
} bt_draft;

typedef struct {
    bt_draft drafts[3];
    int recipient, taught, edge, scroll, max_scroll;
    uint64_t hint_until;
    bool reading, blocked;
} bt_messages;

const char *bt_msg_name(bt_core *core, bt_view v);
void bt_msg_draw(bt_core *core, bt_view v);
void bt_msg_key(bt_core *core, uint64_t ms, bt_action action, bt_key key);
void bt_msg_scam(bt_core *core);
void bt_compose(bt_core *core, int recipient);
uint32_t bt_msg_tick(bt_core *core, uint64_t now, uint32_t next);
void bt_write_draw(bt_core *core);
void bt_write_key(bt_core *core, uint64_t ms, bt_action action, bt_key key);
