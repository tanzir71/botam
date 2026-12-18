/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/parts.h"
#include "messages.h"

enum bt_screen {
    BT_HOME, BT_MENU, BT_OPTIONS, BT_PREVIEW, BT_LIGHT_STATE, BT_ABOUT, BT_DETAIL,
    BT_INBOX, BT_READER, BT_MSG_OPTIONS, BT_WRITE, BT_WRITE_OPTIONS, BT_SENT,
    BT_MONEY, BT_FORM, BT_CONFIRM, BT_PIN, BT_CHANGED, BT_LEDGER, BT_FINISHED,
    BT_LOG, BT_CONTACT, BT_DIAL, BT_OFFLINE
};
typedef struct {
    char digits[BT_MAX_NUMBER + 1];
    int person, contact, recent;
    bt_call_state state;
    uint32_t id;
    uint64_t since;
    bool mute, speaker, quiet, options, blocked, missed;
} bt_calls;
typedef struct {
    char name[97];
    unsigned ink, mark;
    bool logo;
    uint8_t mask[64 * 64];
} bt_brand;
typedef struct {
    char number[12], amount[8];
    int dots, note;
    bool replace[2], invalid, confirmed;
} bt_money;
struct bt_core {
    const bt_port *port;
    bt_arena arena;
    bt_ui ui;
    bt_keys keys;
    bt_stack stack;
    bt_view painted;
    bt_brand brand;
    bt_calls calls;
    bt_messages messages;
    bt_money money;
    bool torch, redraw;
    bt_event queue[32];
    unsigned count;
};
const char *bt_screen_name(bt_core *core);
const char *bt_money_name(bt_view v);
void bt_money_draw(bt_core *core, bt_view v);
void bt_money_key(bt_core *core, bt_action action, bt_key key);
void bt_render(bt_core *core);
void bt_handle(void *ctx, uint64_t ms, bt_action action, bt_key key);
void bt_start(bt_core *core, int minute, int rise, int set, int elapsed);
void bt_about(bt_core *core, bt_view v);
void bt_call_update(bt_core *core, const bt_event *event);
bool bt_call_key(bt_core *core, bt_key key);
void bt_call_draw(bt_core *core, bt_view view);
const char *bt_call_name(bt_core *core, bt_view view);
void bt_pair_row(bt_ui *ui, int y, int h, int index, const char *label, const char *value,
                 const uint8_t *icon, bool focus);
