/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "icons.h"
#include "words.h"

static const char *const bt_apps[] = {
    BT_STR_MENU_CALLS, BT_STR_MENU_MESSAGES, BT_STR_MENU_CONTACTS,
    BT_STR_MENU_WEB, BT_STR_MENU_MONEY, BT_STR_MENU_MUSIC,
    BT_STR_MENU_CLOCK, BT_STR_MENU_TOOLS, BT_STR_MENU_SETTINGS
};

static bt_icon bt_symbol(int index, int size) {
#define BT_ICONS(s) {bt_icon_phone_##s, bt_icon_chat_text_##s, bt_icon_address_book_##s, \
                     bt_icon_globe_##s, bt_icon_wallet_##s, bt_icon_radio_##s, \
                     bt_icon_clock_##s, bt_icon_toolbox_##s, bt_icon_gear_six_##s}
    static const uint8_t *const masks[][9] = {
        BT_ICONS(14), BT_ICONS(20), BT_ICONS(24), BT_ICONS(30)
    };
    int row = size == 14 ? 0 : size == 20 ? 1 : size == 24 ? 2 : 3;
    return (bt_icon){masks[row][index], size};
}

static bool bt_priority(bt_core *c, int page) {
    return c->safe.alert || c->safe.sos || c->safe.hint ||
           (!c->day.ringing && !c->calls.state && page >= BT_SETTINGS && page <= BT_UNLOCK);
}

const char *bt_screen_name(bt_core *core) {
    bt_view v = *bt_top(&core->stack);
    if (bt_priority(core, v.screen)) return bt_safe_name(core, v.screen);
    if (core->day.ringing) return bt_day_name(core, v.screen);
    if (core->calls.state || v.screen >= BT_LOG) return bt_call_name(core, v);
    if (v.screen >= BT_WEB) return bt_web_name(core, v);
    if (v.screen >= BT_CLOCK) return bt_day_name(core, v.screen);
    if (v.screen >= BT_QUIET) return bt_flow_name(core, v);
    if (v.screen >= BT_INBOX && v.screen <= BT_SENT) return bt_msg_name(core, v);
    if (v.screen >= BT_MONEY && v.screen <= BT_FINISHED) return bt_money_name(v);
    switch (v.screen) {
    case BT_HOME: return BT_STR_DEMO_HOME;
    case BT_ABOUT: case BT_DETAIL: return BT_STR_ABOUT_TITLE;
    case BT_LIGHT_STATE: return core->torch ? BT_STR_DEMO_LIGHT : BT_STR_DEMO_DARK;
    default: return bt_apps[v.focus];
    }
}

static void bt_home(bt_core *core) {
    bt_ui *ui = &core->ui;
    const bt_layout *l = &ui->l;
    const char *labels[] = {
        l->small ? BT_STR_HOME_CALLED : BT_STR_HOME_MISSED, BT_STR_HOME_NEW_MESSAGES,
        bt_row_label(ui, BT_STR_DEMO_WARNING, BT_STR_DEMO_WARNING_SHORT),
        BT_STR_HOME_ALARM_TOMORROW
    };
    const char *times[] = {BT_STR_DEMO_WHEN, NULL, NULL, BT_STR_DEMO_SUNSET};
    if (core->calls.missed) {
        times[0] = BT_STR_DEMO_NOW;
        if (core->calls.recent == 3) labels[0] = BT_STR_DEMO_STRANGER;
    }
    static const uint8_t *const icons[] = {
        bt_icon_phone_x_22, bt_icon_chat_text_22, bt_icon_cloud_lightning_22, bt_icon_alarm_22
    };
    bt_status(ui, true, BT_STR_DEMO_NETWORK, NULL);
    char time[16];
    bt_time_text(time, (642+core->day.now/60000)%1440);
    bt_clock(ui, time, l->small ? BT_STR_DEMO_DATE_SHORT : BT_STR_DEMO_DATE,
             BT_STR_DEMO_SUNRISE, BT_STR_DEMO_SUNSET);
    if (core->flow.mode) { bt_flow_home(core); return; }
    if (core->flow.arrived && core->calls.missed && core->calls.recent == 0)
        labels[0] = BT_STR_FLOW_ARRIVED;
    for (int i = 0; i < l->home_rows-1; ++i) {
        bt_row(ui, l->status + l->home_clock + i * l->home_row, labels[i], times[i],
               (bt_icon){icons[i], l->icon}, i < 2, false);
    }
    int y = l->h-l->softkey-l->home_row;
    if (core->flow.hint) bt_notice(ui, y, BT_STR_FLOW_HOME);
    else bt_row(ui, y, BT_STR_FLOW_SHORT, BT_STR_SAFE_QUICK, (bt_icon){0}, false, false);
    bt_softkeys(ui, BT_STR_KEY_TORCH, BT_STR_KEY_MENU,
                l->small ? BT_STR_KEY_NAMES : BT_STR_KEY_CONTACTS);
}

static void bt_menu(bt_ui *ui, int focus) {
    const bt_layout *l = &ui->l;
    const char *title = l->small ? (l->tile_label ? BT_STR_KEY_MENU : bt_apps[focus])
                                  : BT_STR_DEMO_CARRIER;
    bt_status(ui, false, title, BT_STR_DEMO_CLOCK);
    for (int i = 0; i < 9; ++i) {
        bt_tile(ui, i, i == focus, bt_symbol(i, l->tile_icon), bt_apps[i]);
    }
    bt_softkeys(ui, l->small ? BT_STR_KEY_MORE : BT_STR_KEY_OPTIONS,
                BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
}

void bt_render(bt_core *core) {
    bt_ui *ui = &core->ui;
    bt_view v = *bt_top(&core->stack);
    bt_view old = core->painted;
    if (bt_priority(core, v.screen)) {
        core->painted.screen = -1;
        bt_safe_draw(core, v);
        return;
    }
    if (!core->day.ringing && !core->calls.state && v.screen >= BT_WEB && v.screen < BT_LOG) {
        core->painted.screen = -1;
        bt_clear_screen(ui);
        bt_web_draw(core, v);
        return;
    }
    if (core->day.ringing || (!core->calls.state && v.screen >= BT_CLOCK && v.screen < BT_WEB)) {
        core->painted.screen = -1;
        bt_clear_screen(ui);
        bt_day_draw(core, v);
        return;
    }
    if (core->calls.state || v.screen >= BT_LOG) {
        core->painted.screen = -1;
        bt_clear_screen(ui);
        bt_call_draw(core, v);
        return;
    }
    core->painted = v;
    if (v.screen >= BT_MONEY && v.screen <= BT_FINISHED) {
        bt_clear_screen(ui);
        bt_money_draw(core, v);
        return;
    }
    if (v.screen == BT_MENU && old.screen == BT_MENU) {
        if (old.focus == v.focus) return;
        if (ui->l.small && !ui->l.tile_label) {
            bt_status(ui, false, bt_apps[v.focus], BT_STR_DEMO_CLOCK);
        }
        bt_tile(ui, old.focus, false, bt_symbol(old.focus, ui->l.tile_icon), bt_apps[old.focus]);
        bt_tile(ui, v.focus, true, bt_symbol(v.focus, ui->l.tile_icon), bt_apps[v.focus]);
        return;
    }
    bt_clear_screen(ui);
    if (v.screen >= BT_QUIET && v.screen <= BT_MEANING) {
        bt_flow_draw(core, v);
        return;
    }
    if (v.screen >= BT_INBOX && v.screen <= BT_SENT) {
        bt_msg_draw(core, v);
        return;
    }
    switch (v.screen) {
    case BT_HOME: bt_home(core); break;
    case BT_MENU: bt_menu(ui, v.focus); break;
    case BT_ABOUT: case BT_DETAIL: bt_about(core, v); break;
    case BT_OPTIONS:
        bt_menu(ui, v.focus);
        bt_options(ui, bt_apps, 9, v.focus);
        bt_softkeys(ui, NULL, BT_STR_KEY_OPEN, BT_STR_KEY_BACK);
        break;
    default:
        bt_status(ui, false, BT_STR_DEMO_CARRIER, BT_STR_DEMO_CLOCK);
        bt_message(ui, bt_screen_name(core), BT_STR_DEMO_LIMIT);
        bt_softkeys(ui, NULL, NULL, BT_STR_KEY_BACK);
        break;
    }
}

void bt_handle(void *ctx, uint64_t ms, bt_action action, bt_key key) {
    bt_core *core = ctx;
    bt_stack *s = &core->stack;
    bt_view *v = bt_top(s);
    const bt_port *p = core->port;
    if (bt_safe_key(core, v, key, action, ms)) {
        core->redraw = true;
        return;
    }
    if (!core->day.ringing && !core->calls.state && v->screen >= BT_WEB && v->screen < BT_LOG) {
        bt_web_key(core, v, key, action, ms);
        core->redraw = true;
        return;
    }
    if (core->day.ringing || (!core->calls.state && v->screen >= BT_CLOCK && v->screen < BT_WEB)) {
        bt_day_key(core, key, action, ms);
        core->redraw = true;
        return;
    }
    if (!core->calls.state && ((v->screen >= BT_QUIET && v->screen <= BT_MEANING) ||
        (v->screen == BT_HOME && ((key == BT_KEY_HASH && action == BT_HOLD) ||
         (core->flow.mode && key == BT_KEY_SOFT_RIGHT && action == BT_PRESS))))) {
        bt_flow_key(core, v, key, action, ms);
        core->redraw = true;
        return;
    }
    if (core->calls.state || v->screen >= BT_LOG ||
        (v->screen == BT_HOME && action == BT_PRESS &&
         (key == BT_KEY_CALL || key == BT_KEY_SOFT_RIGHT ||
          (key >= BT_KEY_0 && key <= BT_KEY_9)))) {
        if ((action == BT_PRESS || action == BT_REPEAT) && bt_call_key(core, key))
            core->redraw = true;
        return;
    }
    if (v->screen >= BT_MONEY && v->screen <= BT_FINISHED) {
        bt_money_key(core, action, key);
        core->redraw = true;
        return;
    }
    if (v->screen >= BT_INBOX && v->screen <= BT_SENT) {
        bt_msg_key(core, ms, action, key);
        core->redraw = true;
        return;
    }
    if (v->screen == BT_HOME && ((key == BT_KEY_SOFT_LEFT && action == BT_PRESS) ||
        (key == BT_KEY_0 && action == BT_HOLD))) {
        if (!(p->device.caps & BT_CAP_TORCH) || !p->misc.torch ||
            p->misc.torch(p->ctx, !core->torch) != BT_OK) return;
        core->torch = !core->torch;
        core->flow.light = 0;
        bt_push(s, BT_LIGHT_STATE, 0);
    } else if (action != BT_PRESS && action != BT_REPEAT) return;
    else if (key == BT_KEY_END) s->depth = 0;
    else if (v->screen == BT_HOME) {
        if (key == BT_KEY_CENTRE) bt_push(s, BT_MENU, BT_MAIN_MENU_DEFAULT_KEY - 1);
        else return;
    } else if (key == BT_KEY_SOFT_RIGHT) bt_pop(s);
    else if (v->screen == BT_ABOUT) {
        if (key == BT_KEY_SOFT_LEFT) bt_push(s, BT_LICENCES, 0);
        else if (key == BT_KEY_DOWN || key == BT_KEY_UP)
            v->focus = bt_move(v->focus, key == BT_KEY_DOWN ? 1 : -1, 4);
        else if (key == BT_KEY_CENTRE || (key >= BT_KEY_1 && key <= BT_KEY_4)) {
            if (key != BT_KEY_CENTRE) v->focus = key - BT_KEY_1;
            bt_push(s, BT_DETAIL, v->focus);
        } else return;
    } else if (v->screen == BT_MENU || v->screen == BT_OPTIONS) {
        if (key == BT_KEY_CENTRE || (key >= BT_KEY_1 && key <= BT_KEY_9)) {
            if (key != BT_KEY_CENTRE) v->focus = key - BT_KEY_1;
            if (v->focus == 8) bt_push(s, BT_SETTINGS, 0);
            else if (v->focus == 0) bt_push(s, BT_LOG, 0);
            else if (v->focus == 1) bt_safe_open(core, BT_INBOX);
            else if (v->focus == 3) bt_push(s, BT_WEB, 0);
            else if (v->focus == 4) bt_safe_open(core, BT_MONEY);
            else if (v->focus >= 5) bt_day_open(core, v->focus == 5 ? BT_AUDIO :
                                                v->focus == 6 ? BT_CLOCK : BT_TOOLS);
            else if (v->focus == 2) {
                core->calls.contact = 0;
                bt_push(s, BT_CONTACT, 0);
            } else bt_push(s, BT_PREVIEW, v->focus);
        } else if (key == BT_KEY_SOFT_LEFT && v->screen == BT_MENU) {
            bt_push(s, BT_OPTIONS, v->focus);
        } else {
            int step = v->screen == BT_MENU ? 3 : 1;
            int delta = key == BT_KEY_UP ? -step : key == BT_KEY_DOWN ? step :
                        key == BT_KEY_LEFT ? -1 : key == BT_KEY_RIGHT ? 1 : 0;
            if (!delta) return;
            if (action == BT_REPEAT && (v->focus + delta < 0 || v->focus + delta > 8)) return;
            v->focus = bt_move(v->focus, delta, 9);
        }
    } else return;
    core->redraw = true;
}
