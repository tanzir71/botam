/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "ui/parts.h"
#include "messages.h"

enum bt_screen {
    BT_HOME, BT_MENU, BT_OPTIONS, BT_PREVIEW, BT_LIGHT_STATE, BT_ABOUT, BT_DETAIL,
    BT_INBOX, BT_READER, BT_MSG_OPTIONS, BT_WRITE, BT_WRITE_OPTIONS, BT_SENT,
    BT_MONEY, BT_FORM, BT_CONFIRM, BT_PIN, BT_CHANGED, BT_LEDGER, BT_FINISHED,
    BT_SETTINGS, BT_COLOURS, BT_LANGUAGE, BT_GUARD_VIEW, BT_PEOPLE, BT_SIZE_VIEW,
    BT_NIGHT_VIEW, BT_QUICK, BT_LOCK_VIEW, BT_LICENCES, BT_SKY_VIEW, BT_SETUP, BT_UNLOCK,
    BT_QUIET, BT_MODES, BT_DURATION, BT_WHILE, BT_ROUTINES, BT_RULE, BT_WHEN,
    BT_COST, BT_REPLY_VIEW, BT_HISTORY, BT_REPEAT_OFFER, BT_PRAYER, BT_POWER_CUT,
    BT_NEXT, BT_AFTER, BT_SAY, BT_REMIND_AT, BT_VOICE_AT, BT_MORNING_VIEW, BT_MEANING,
    BT_CLOCK, BT_ALARM_EDIT, BT_REMINDER, BT_TIMER, BT_PRAYERS, BT_AUDIO, BT_RADIO,
    BT_CARD, BT_TOOLS, BT_VOICE, BT_CALC, BT_NOTES, BT_HOTSPOT, BT_SAVE_NAME,
    BT_WEB, BT_SERVER, BT_PAIR, BT_ADDRESS, BT_LOADING, BT_PAGE, BT_LINK, BT_WEB_ERROR,
    BT_LOG, BT_CONTACT, BT_DIAL, BT_OFFLINE, BT_SCREENS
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
typedef struct {
    int minute[3], edit, station, track, ringing, show_time;
    uint64_t due[3], now;
    bool playing[2], hotspot, voice, voice_reminder;
    int a, b, op;
    bt_draft note, name;
} bt_day;
typedef struct {
    int value[BT_UNLOCK], seconds, sos;
    bool alert, saved, hint, chosen;
    uint64_t teach, until;
} bt_safe;
typedef struct {
    uint64_t end, offer, light, hint, last[11];
    int mode, missed, rule, edit, duration[7], days[11], log[11], runs, used, visits;
    int offer_page;
    bool enabled[11], paused, alternate, arrived, asked, home;
} bt_flow;
typedef struct {
    bt_draft address;
    uint64_t due;
    bool demo, chosen, text, unpinned, failed;
    int scroll;
} bt_web;
struct bt_core {
    const char *const *languages;
    const char *const *preview[14];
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
    bt_day day;
    bt_safe safe;
    bt_flow flow;
    bt_web web;
    bool torch, redraw;
    bt_event queue[32];
    unsigned count;
};
void bt_language(bt_core *c, int language);
void bt_large(bt_core *c, bool large);
const char *bt_screen_name(bt_core *core);
const char *bt_web_name(bt_core *c, bt_view v);
void bt_web_draw(bt_core *c, bt_view v);
void bt_web_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms);
uint32_t bt_web_tick(bt_core *c, uint64_t now, uint32_t next);
void bt_flow_draw(bt_core *c, bt_view v);
const char *bt_flow_name(bt_core *c, bt_view v);
void bt_flow_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms);
uint32_t bt_flow_tick(bt_core *c, uint64_t now, uint32_t next);
void bt_flow_event(bt_core *c, int screen);
void bt_offer(bt_core *c, int screen, int focus);
void bt_flow_home(bt_core *c);
const char *bt_safe_name(bt_core *c, int screen);
void bt_safe_draw(bt_core *c, bt_view v);
void bt_safe_open(bt_core *c, int page);
bool bt_safe_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms);
uint32_t bt_safe_tick(bt_core *c, uint64_t now, uint32_t next);
void bt_list_draw(bt_ui *ui, const char *const *items, int n, int focus, int reserved);
int bt_pick(bt_ui *ui, bt_view *v, int n, int reserved, bt_key key, bt_action action);
const char *bt_day_name(bt_core *c, int screen);
void bt_day_draw(bt_core *c, bt_view v);
void bt_day_key(bt_core *c, bt_key key, bt_action action, uint64_t ms);
uint32_t bt_day_tick(bt_core *c, uint64_t now, uint32_t next);
void bt_day_open(bt_core *c, int screen);
void bt_time_text(char out[16], int minute);
void bt_readout(bt_ui *ui, const char *value, const char *hint);
void bt_letter(bt_draft *d, int digit, uint64_t ms);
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
