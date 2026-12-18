/* SPDX-License-Identifier: Apache-2.0 */
#include "apps/home.h"
#include <string.h>

size_t bt_core_size(void) { return sizeof(bt_core); }

int bt_core_init(bt_core *core, const bt_port *port, void *heap, size_t len) {
    if (!core || !port || port->abi != BT_PORT_ABI || port->struct_size < sizeof(*port) ||
        !port->display.flush || !port->sys.now_ms) return BT_E_INVALID;
    *core = (bt_core){.port = port, .redraw = true, .calls.recent = -1};
    int w = port->device.width, h = port->device.height;
    if (!bt_layout_init(&core->ui.l, w, h)) return BT_E_INVALID;
    if (len > port->device.core_heap_bytes) len = port->device.core_heap_bytes;
    if (len > (4u << 20)) len = 4u << 20;
    if (!bt_arena_init(&core->arena, heap, len)) return BT_E_NOMEM;
    bt_canvas *c = &core->ui.canvas;
    c->w = w;
    c->h = h;
    c->pixels = bt_zero(&core->arena, w * h, sizeof(*c->pixels));
    if (!c->pixels) return BT_E_NOMEM;
    c->text = bt_text_init(&core->arena);
    if (!c->text) {
        bt_free(c->pixels);
        c->pixels = NULL;
        return BT_E_NOMEM;
    }
    bt_palette(&core->ui, NULL, false);
    core->brand.ink = BT_DAY_BG_STAGE;
    core->brand.mark = BT_DAY_ACCENT_MARK;
    core->keys = (bt_keys){.emit = bt_handle, .ctx = core};
    core->day = (bt_day){.minute = {315, 990, 10}, .station = 892};
    core->safe.value[BT_SKY_VIEW] = BT_MORNING;
    core->safe.value[BT_GUARD_VIEW] = 1;
    core->flow = (bt_flow){.duration = {0,20,480,438,60,60,120}, .hint = BT_HINT_S*1000,
                           .visits = 1, .home = true};
    return BT_OK;
}

static void bt_drain(bt_core *core) {
    while (core->count) {
        /* A simulated answer or dial can post another event synchronously. */
        bt_event e = core->queue[0];
        memmove(core->queue, core->queue + 1, --core->count * sizeof(bt_event));
        core->queue[core->count] = (bt_event){0};
        if (e.type == BT_EV_CALL) bt_call_update(core, &e);
        else bt_input(&core->keys, e.at_ms, e.u.key.key, e.u.key.action);
    }
}

void bt_core_post(bt_core *core, const bt_event *ev) {
    if (!ev || (ev->type != BT_EV_KEY && ev->type != BT_EV_CALL)) return;
    if (core->count == sizeof(core->queue) / sizeof(*core->queue)) bt_drain(core);
    bt_event *copy = &core->queue[core->count++];
    *copy = *ev;
    /* This preview only knows two synthetic callers. Never retain a borrowed number. */
    if (copy->type == BT_EV_CALL) copy->u.call.number = NULL;
}

uint32_t bt_core_step(bt_core *core) {
    const bt_port *p = core->port;
    bt_drain(core);
    uint32_t next = bt_tick(&core->keys, p->sys.now_ms(p->ctx));
    next = bt_msg_tick(core, p->sys.now_ms(p->ctx), next);
    next = bt_day_tick(core, p->sys.now_ms(p->ctx), next);
    next = bt_safe_tick(core, p->sys.now_ms(p->ctx), next);
    next = bt_flow_tick(core, p->sys.now_ms(p->ctx), next);
    next = bt_web_tick(core, p->sys.now_ms(p->ctx), next);
    if (core->calls.state == BT_CALL_ACTIVE) {
        uint32_t second = 1000 - (p->sys.now_ms(p->ctx) - core->calls.since) % 1000;
        if (second < next) next = second;
        core->redraw = true;
    }
    if (core->redraw) {
        core->redraw = false;
        bt_render(core);
    }
    if (bt_flush(&core->ui.canvas, p) != BT_OK) return 0;
    return next;
}

void bt_core_shutdown(bt_core *core) {
    bt_text_end(core->ui.canvas.text);
    bt_free(core->ui.canvas.pixels);
    memset(core, 0, sizeof(*core));
}
