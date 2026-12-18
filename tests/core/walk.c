/* SPDX-License-Identifier: Apache-2.0 */
#include "sim.h"
#include "apps/home.h"
#include "words.h"
#include <stdio.h>
#include <string.h>

static int bt_visit(bt_core *c, int screen, int focus) {
    c->stack.depth = 0;
    if (screen == BT_MSG_OPTIONS) bt_push(&c->stack, BT_INBOX, 1);
    if (screen == BT_WRITE_OPTIONS) bt_push(&c->stack, BT_WRITE, 0);
    if (screen != BT_HOME && !bt_push(&c->stack, screen, focus)) return 1;
    c->painted.screen = -1;
    uint8_t labels[240*320] = {0};
    bt_audit audit = {.labels = labels};
    c->ui.canvas.audit = &audit;
    unsigned missing = bt_missing(c->ui.canvas.text);
    bt_render(c);
    audit.errors += bt_missing(c->ui.canvas.text)-missing;
    c->ui.canvas.audit = NULL;
    if (audit.errors) {
        fprintf(stderr, "screen %d focus %d: %u layout errors\n", screen, focus, audit.errors);
        return 1;
    }
    return 0;
}

static int bt_walk(bt_core *c) {
    static const int counts[BT_SCREENS] = {
        [BT_MENU] = 9, [BT_OPTIONS] = 9, [BT_ABOUT] = 4, [BT_DETAIL] = 4,
        [BT_INBOX] = 6, [BT_READER] = 6, [BT_MSG_OPTIONS] = 4, [BT_WRITE_OPTIONS] = 4,
        [BT_MONEY] = 3, [BT_FORM] = 3, [BT_SETTINGS] = 14, [BT_COLOURS] = 6,
        [BT_LANGUAGE] = 16, [BT_SETUP] = 16, [BT_AUDIO] = 2, [BT_AFTER] = 3, [BT_WHEN] = 3,
        [BT_LICENCES] = 6, [BT_SKY_VIEW] = 5, [BT_QUIET] = 4, [BT_MODES] = 7,
        [BT_ROUTINES] = 11, [BT_NEXT] = 6, [BT_CLOCK] = 4, [BT_TOOLS] = 9,
        [BT_WEB] = 3, [BT_SERVER] = 3, [BT_PAGE] = 4, [BT_LINK] = 4, [BT_LOG] = 6,
        [BT_CONTACT] = 5
    };
    int errors = 0;
    c->web.text = false;
    c->messages.drafts[0].bangla = c->safe.value[BT_LANGUAGE] == 1;
    c->money = (bt_money){.number = "01700000000", .amount = "9999999", .dots = 5};
    c->day.edit = 59;
    c->flow.edit = 2;
    for (int page = 0; page < BT_SCREENS; ++page) {
        int n = counts[page] ? counts[page] : 1;
        for (int i = 0; i < n; ++i) errors += bt_visit(c, page, i);
    }
    c->web.text = true;
    errors += bt_visit(c, BT_PAGE, 3);
    for (int i = 0; i < 11; ++i) {
        c->flow.rule = i;
        errors += bt_visit(c, BT_RULE, 0);
    }
    c->flow.mode = 5;
    c->flow.end = 3600000;
    errors += bt_visit(c, BT_HOME, 0);
    c->flow.mode = 0;
    c->day.ringing = 1;
    errors += bt_visit(c, BT_HOME, 0);
    c->day.ringing = 0;
    c->safe.sos = 1;
    errors += bt_visit(c, BT_HOME, 0);
    c->safe.sos = 0;
    c->safe.alert = true;
    errors += bt_visit(c, BT_HOME, 0);
    c->safe.alert = false;
    c->calls.state = BT_CALL_INCOMING;
    errors += bt_visit(c, BT_HOME, 0);
    c->calls.person = 3;
    errors += bt_visit(c, BT_HOME, 0);
    c->calls.state = BT_CALL_ACTIVE;
    errors += bt_visit(c, BT_HOME, 0);
    c->calls = (bt_calls){.recent = -1};
    return errors;
}

int main(void) {
    int errors = 0;
    for (int small = 0; small < 2; ++small) {
        bt_sim *s = bt_sim_open(small ? 128 : 240, small ? 160 : 320);
        if (!s) return 1;
        bt_core *c = s->core;
        for (int lang = 0; lang < 2; ++lang) {
            bt_language(c, lang);
            for (int large = 0; large < 2; ++large) {
                bt_large(c, large);
                for (int night = 0; night < 2; ++night) {
                    c->safe.value[BT_NIGHT_VIEW] = night;
                    bt_palette(&c->ui, NULL, night);
                    fprintf(stderr, "%dx%d lang=%d large=%d night=%d\n",
                            c->ui.l.w, c->ui.l.h, lang, large, night);
                    errors += bt_walk(c);
                }
            }
        }
        bt_large(c, false);
        for (int lang = 2; lang < 16; ++lang) {
            bt_language(c, lang);
            if (bt_local(c->ui.canvas.text, BT_STR_MENU_WEB) == BT_STR_MENU_WEB) return 1;
            fprintf(stderr, "preview %d\n", lang);
            errors += bt_visit(c, BT_HOME, 0);
            for (int i = 0; i < 9; ++i) errors += bt_visit(c, BT_MENU, i);
        }
        bt_sim_close(s);
    }
    printf("%d screens + overlays, 16 walks, %d failures\n", BT_SCREENS, errors);
    return errors != 0;
}
