/* SPDX-License-Identifier: Apache-2.0 */
#include "home.h"
#include "words.h"
#include <string.h>

/* Offline sample. Neither the typed address nor the example pairing screen
 * can open a socket. Drop the address as soon as the editor closes. */
static const char *const bt_web_titles[] = {
    BT_STR_MENU_WEB, BT_STR_WEB_SERVER_TITLE, BT_STR_WEB_MY_SERVER, BT_STR_WEB_ADDRESS,
    BT_STR_WEB_OPENING, BT_STR_WEB_SAMPLE, BT_STR_WEB_SAMPLE, BT_STR_WEB_FAILED
};
static const char *const bt_links[] = {
    BT_STR_WEB_RAIL, BT_STR_WEB_ROAD, BT_STR_WEB_RIVER, BT_STR_WEB_DATE
};
static const char *const bt_facts[] = {
    BT_STR_WEB_RAIL_TEXT, BT_STR_WEB_ROAD_TEXT, BT_STR_WEB_RIVER_TEXT, BT_STR_WEB_DATE_TEXT
};

const char *bt_web_name(bt_core *c, bt_view v) {
    if (v.screen == BT_LINK) return bt_links[v.focus];
    if (v.screen == BT_PAGE && c->web.text) return BT_STR_WEB_TEXT_ONLY;
    return bt_web_titles[v.screen-BT_WEB];
}

static void bt_page(bt_core *c, bt_view v, int y, int bottom) {
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    bt_web *web = &c->web;
    bt_style style = web->text ? l->row : l->sub;
    int h = style.px+l->gap/2;
    int lines = bt_wrap(ui, 0, 0, BT_STR_WEB_PAGE, style, 0, 0, false);
    int start = lines*h+l->gap;
    int last = start+(v.focus+1)*l->home_row;
    int visible = bottom-y-l->status;
    if (last-web->scroll > visible) web->scroll = last-visible;
    if (last-l->home_row < web->scroll || !v.focus)
        web->scroll = last > visible ? last-visible : 0;
    int skip = (web->scroll+h-1)/h;
    bt_wrap(ui, y+skip*h-web->scroll, bottom-l->status, BT_STR_WEB_PAGE,
            style, BT_TEXT_PRIMARY, skip, true);
    for (int i = 0; i < 4; ++i) {
        int row = y+start+i*l->home_row-web->scroll;
        if (row >= y && row+l->home_row <= bottom-l->status)
            bt_row(ui, row, bt_links[i], NULL, (bt_icon){0}, false, i == v.focus);
    }
    bt_label(ui, 0, bottom-l->status, l->w, l->status, l->meta, BT_STR_WEB_ARROWS,
             BT_MIDDLE, BT_TEXT_SECONDARY);
}

void bt_web_draw(bt_core *c, bt_view v) {
    bt_ui *ui = &c->ui;
    const bt_layout *l = &ui->l;
    bt_web *w = &c->web;
    int y = l->status+l->title, bottom = l->h-l->softkey;
    const char *left = NULL, *middle = BT_STR_KEY_OPEN, *right = BT_STR_KEY_BACK;
    const char *body = NULL;
    const char *title = bt_web_name(c, v);
    if (l->small && v.screen == BT_SERVER) title = BT_STR_WEB_SHORT_SERVER;
    if (l->small && v.screen == BT_ADDRESS) title = BT_STR_WEB_SHORT_ADDRESS;
    if (l->small && v.screen == BT_WEB_ERROR) title = BT_STR_WEB_SHORT_ERROR;
    bt_page_title(ui, title, BT_STR_WEB_DATA);
    if (v.screen >= BT_LOADING) {
        bt_label(ui, l->edge, y, l->w-2*l->edge, l->status, l->meta,
                 w->failed ? BT_STR_DAY_SAMPLE : BT_STR_WEB_HOST, BT_LEFT, BT_TEXT_SECONDARY);
        y += l->status;
    }
    switch (v.screen) {
    case BT_WEB: {
        const char *items[] = {BT_STR_WEB_SAMPLE, BT_STR_WEB_ADDRESS, BT_STR_WEB_SERVER_TITLE};
        if (!w->demo) { body = BT_STR_WEB_OFF; middle = NULL; break; }
        bt_list_draw(ui, items+w->unpinned, 3-w->unpinned, v.focus, 0);
        left = w->unpinned ? BT_STR_WEB_ADD : BT_STR_WEB_REMOVE;
        if (l->small) left = w->unpinned ? BT_STR_WEB_SHORT_ADD : BT_STR_WEB_SHORT_REMOVE;
        break;
    }
    case BT_SERVER: {
        const char *items[] = {BT_STR_WEB_MY_SERVER, BT_STR_WEB_SHARED_SERVER, BT_STR_WEB_KEEP_OFF};
        int base = bottom-3*l->home_row;
        bt_wrap(ui, y, base, BT_STR_WEB_DEMO, l->meta, BT_TEXT_PRIMARY, 0, true);
        for (int i = 0; i < 3; ++i)
            bt_row(ui, base+i*l->home_row, items[i], NULL, (bt_icon){0}, false, v.focus == i);
        middle = BT_STR_KEY_SELECT;
        break;
    }
    case BT_PAIR:
        bt_row(ui, y, BT_STR_WEB_SERVER, NULL, (bt_icon){0}, false, false);
        bt_row(ui, y+l->home_row, BT_STR_WEB_PAIR, NULL, (bt_icon){0}, false, true);
        y += 2*l->home_row;
        body = BT_STR_WEB_CODE_NOTE;
        middle = BT_STR_KEY_NEXT;
        break;
    case BT_ADDRESS:
        body = w->address.text;
        bottom -= l->home_row;
        bt_label(ui, 0, bottom, l->w, l->home_row, l->meta, BT_STR_WEB_SHORTCUTS,
                 BT_MIDDLE, BT_TEXT_SECONDARY);
        if (*body) right = BT_STR_KEY_DELETE;
        break;
    case BT_LOADING:
        bt_readout(ui, BT_STR_WEB_OPENING, BT_STR_WEB_SO_FAR);
        middle = BT_STR_KEY_STOP;
        break;
    case BT_PAGE:
        bt_page(c, v, y, bottom);
        left = w->text ? BT_STR_KEY_PICTURES : BT_STR_WEB_TEXT_ONLY;
        if (l->small && !w->text) left = BT_STR_WEB_SHORT_TEXT;
        break;
    case BT_LINK: body = bt_facts[v.focus]; middle = BT_STR_KEY_OK; break;
    case BT_WEB_ERROR: body = BT_STR_WEB_OFF; middle = BT_STR_KEY_RETRY; break;
    }
    if (body) bt_wrap(ui, y+l->gap/2, bottom, body, l->sub, BT_TEXT_PRIMARY, 0, true);
    bt_softkeys(ui, left, middle, right);
}

static void bt_load(bt_core *c, uint64_t ms) {
    bt_stack *s = &c->stack;
    if (bt_top(s)->screen != BT_WEB) bt_pop(s);
    if (bt_top(s)->screen == BT_SERVER) bt_pop(s);
    c->web.chosen = true;
    c->web.scroll = 0;
    if (bt_push(s, BT_LOADING, 0)) c->web.due = ms+850;
}

void bt_web_key(bt_core *c, bt_view *v, bt_key key, bt_action action, uint64_t ms) {
    bt_web *w = &c->web;
    bt_stack *s = &c->stack;
    bt_draft *d = &w->address;
    bool ok = key == BT_KEY_CENTRE, back = key == BT_KEY_SOFT_RIGHT;
    if (v->screen == BT_ADDRESS && action == BT_HOLD && back) {
        *d = (bt_draft){0};
        return;
    }
    if (action != BT_PRESS && action != BT_REPEAT) return;
    if (key == BT_KEY_END) {
        s->depth = 0;
        w->due = 0;
        *d = (bt_draft){0};
    } else if (back && v->screen == BT_ADDRESS && *d->text) {
        d->commit = 0;
        d->text[strlen(d->text)-1] = 0;
    } else if (back || (ok && (v->screen == BT_LOADING || v->screen == BT_LINK))) {
        w->due = 0;
        bt_pop(s);
    } else if (v->screen == BT_WEB && w->demo) {
        if (key == BT_KEY_SOFT_LEFT) {
            w->unpinned = !w->unpinned;
            v->focus = 0;
            return;
        }
        int i = bt_choice(v, key, 3-w->unpinned, action);
        if (i < 0) return;
        i += w->unpinned;
        w->failed = false;
        if (i == 1) bt_push(s, BT_ADDRESS, 0);
        else if (i == 2 || !w->chosen) bt_push(s, BT_SERVER, 0);
        else bt_load(c, ms);
    } else if (v->screen == BT_SERVER) {
        int i = bt_choice(v, key, 3, action);
        if (!i) bt_push(s, BT_PAIR, 0);
        if (i == 1) bt_load(c, ms);
        if (i == 2) { w->chosen = false; bt_pop(s); }
    } else if (v->screen == BT_PAIR && ok) bt_load(c, ms);
    else if (v->screen == BT_ADDRESS) {
        if (ok) {
            w->failed = strcmp(d->text, BT_STR_WEB_HOST) != 0;
            *d = (bt_draft){0};
            if (w->chosen) bt_load(c, ms);
            else *v = (bt_view){BT_SERVER, 0};
        } else if (strlen(d->text) < 24) {
            if (key >= '0' && key <= '9') bt_letter(d, key-'0', ms);
            else if (key == BT_KEY_STAR || key == BT_KEY_HASH) {
                d->commit = 0;
                bt_append(d, key == BT_KEY_STAR ? BT_STR_WEB_PREFIX : BT_STR_WEB_SUFFIX);
            }
        }
    } else if (v->screen == BT_PAGE) {
        if (key == BT_KEY_SOFT_LEFT) { w->text = !w->text; w->scroll = 0; }
        else if (ok) bt_push(s, BT_LINK, v->focus);
        else if (key == BT_KEY_LEFT || key == BT_KEY_UP) {
            if (v->focus) --v->focus;
        } else if ((key == BT_KEY_RIGHT || key == BT_KEY_DOWN) && v->focus < 3) ++v->focus;
    } else if (v->screen == BT_WEB_ERROR && ok) *v = (bt_view){BT_ADDRESS, 0};
}

uint32_t bt_web_tick(bt_core *c, uint64_t now, uint32_t next) {
    bt_web *w = &c->web;
    if (!w->due) return next;
    if (w->due > now) return w->due-now < next ? w->due-now : next;
    for (unsigned i = 0; i <= c->stack.depth; ++i)
        if (c->stack.views[i].screen == BT_LOADING)
            c->stack.views[i].screen = w->failed ? BT_WEB_ERROR : BT_PAGE;
    w->due = 0;
    c->redraw = true;
    return next;
}
