/* SPDX-License-Identifier: Apache-2.0 */
#include "bt_port_check.h"
#include <string.h>

typedef struct { bt_check_report report; void *arg; int fails; } run;

static int check(run *r, int ok, const char *what) {
    if (!ok) r->fails++;
    r->report(r->arg, ok ? BT_CHECK_PASS : BT_CHECK_FAIL, what);
    return ok;
}
static void skip(run *r, const char *what) { r->report(r->arg, BT_CHECK_SKIP, what); }

static void check_shape(run *r, const bt_port *p) {
    const bt_device *d = &p->device;
    check(r, d->id && d->id[0], "device has an id");
    check(r, d->width >= 128 && d->width <= 320 && d->height >= 128 && d->height <= 400,
          "screen is 128 to 320 wide and 128 to 400 high");
    check(r, d->ppi >= 80 && d->ppi <= 350, "ppi looks measured");
    check(r, d->core_heap_bytes >= 4u * 1024u * 1024u, "core gets at least 4 MB of heap");
    check(r, p->sys.now_ms && p->sys.unix_time && p->sys.utc_offset_s && p->sys.log, "clock and log are present");
    check(r, p->display.flush != NULL, "display.flush is present");

    const uint32_t c = d->caps;
    const bt_tel *t = &p->tel;
    check(r, !(c & BT_CAP_CALL) || (t->dial && t->silence && t->answer && t->hangup && t->dtmf &&
          t->mute && t->route && t->is_emergency), "CALL has its functions");
    check(r, !(c & BT_CAP_CALL_SCREEN) || ((c & BT_CAP_CALL) && t->allow), "CALL_SCREEN has allow, and CALL is on");
    check(r, !(c & BT_CAP_SMS) || p->sms.send, "SMS has its function");
    check(r, !(c & BT_CAP_USSD) || (p->ussd.start && p->ussd.cancel), "USSD has start and cancel");
    check(r, !(c & BT_CAP_USSD_MENU) || ((c & BT_CAP_USSD) && p->ussd.reply), "USSD_MENU has reply, and USSD is on");
    check(r, !(c & BT_CAP_WAKE_ALARM) || (p->sys.alarm_set && p->sys.alarm_clear), "WAKE_ALARM has its functions");
    check(r, !(c & BT_CAP_FM) || p->audio.fm_tune, "FM has its function");
    check(r, !(c & BT_CAP_TTS) || (p->audio.speak && p->audio.stop), "TTS has its functions");
    check(r, !(c & BT_CAP_TORCH) || p->misc.torch, "TORCH has its function");
    check(r, !(c & BT_CAP_VIBRATE) || p->misc.vibrate, "VIBRATE has its function");
    check(r, !(c & BT_CAP_HOTSPOT) || p->misc.hotspot, "HOTSPOT has its function");
    check(r, !(c & BT_CAP_LOCATION) || p->misc.location_once, "LOCATION has its function");
    check(r, !(c & BT_CAP_NET) || (p->net.open && p->net.write && p->net.close), "NET has its functions");
}

static void check_display(run *r, const bt_port *p) {
    static uint16_t line[320];
    const int w = p->device.width, h = p->device.height;
    int ok = 1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) line[x] = (uint16_t)(((x / 8 + y / 8) & 1) ? 0xFFFF : 0x0000);
        ok &= p->display.flush(p->ctx, 0, y, w, 1, line, w) == BT_OK;
    }
    check(r, ok, "flush takes every line");
    line[0] = 0xF800;
    ok = p->display.flush(p->ctx, 0, 0, 1, 1, line, 1) == BT_OK;
    ok &= p->display.flush(p->ctx, w - 1, h - 1, 1, 1, line, 1) == BT_OK;
    check(r, ok, "flush takes single pixels in both corners");
}

static void check_clock(run *r, const bt_port *p) {
    uint64_t a = p->sys.now_ms(p->ctx), b = a;
    for (int i = 0; i < 1000; i++) { uint64_t n = p->sys.now_ms(p->ctx); if (n < b) { b = 0; break; } b = n; }
    check(r, b >= a, "now_ms never goes back");
    int32_t o = p->sys.utc_offset_s(p->ctx);
    check(r, o >= -12 * 3600 && o <= 14 * 3600, "utc offset is possible");
}

typedef struct { int seen; size_t size; } listing;
static void on_file(void *arg, const char *name, size_t size) {
    listing *l = arg;
    if (strcmp(name, "btcheck.txt") == 0) { l->seen++; l->size = size; }
}

static void check_store(run *r, const bt_port *p) {
    const bt_store *s = &p->store;
    char buf[16]; size_t len = 99;
    if (!s->kv_get || s->kv_get(p->ctx, "btcheck.none", buf, sizeof buf, &len) == BT_E_UNSUPPORTED) {
        skip(r, "storage is not written yet, so nothing will survive a restart");
        return;
    }
    if (!check(r, s->kv_set && s->kv_del && s->read && s->append && s->replace && s->remove && s->list,
               "storage has all its functions")) return;
    check(r, s->kv_get(p->ctx, "btcheck.none", buf, sizeof buf, &len) == BT_E_NOT_FOUND, "missing key gives NOT_FOUND");
    check(r, s->kv_set(p->ctx, "btcheck", "12345", 5) == BT_OK, "key can be saved");
    len = 0; memset(buf, 0, sizeof buf);
    check(r, s->kv_get(p->ctx, "btcheck", buf, sizeof buf, &len) == BT_OK && len == 5 && memcmp(buf, "12345", 5) == 0, "key reads back");
    len = 0;
    check(r, s->kv_get(p->ctx, "btcheck", buf, 2, &len) == BT_E_NOMEM && len == 5, "small buffer gives NOMEM and the real size");
    check(r, s->kv_set(p->ctx, "btcheck", "9", 1) == BT_OK && s->kv_get(p->ctx, "btcheck", buf, sizeof buf, &len) == BT_OK && len == 1, "saving again replaces");
    check(r, s->kv_del(p->ctx, "btcheck") == BT_OK && s->kv_get(p->ctx, "btcheck", buf, sizeof buf, &len) == BT_E_NOT_FOUND, "key can be removed");

    const char *f = "btcheck.txt";
    (void)s->remove(p->ctx, f);
    check(r, s->read(p->ctx, f, 0, buf, sizeof buf, &len) == BT_E_NOT_FOUND, "missing file gives NOT_FOUND");
    check(r, s->append(p->ctx, f, "ab", 2) == BT_OK && s->append(p->ctx, f, "cd", 2) == BT_OK, "append makes and extends a file");
    len = 0;
    check(r, s->read(p->ctx, f, 1, buf, 2, &len) == BT_OK && len == 2 && memcmp(buf, "bc", 2) == 0, "read starts at an offset");
    len = 99;
    check(r, s->read(p->ctx, f, 4, buf, sizeof buf, &len) == BT_OK && len == 0, "read at the end gives nothing");
    check(r, s->replace(p->ctx, f, "xyz", 3) == BT_OK && s->read(p->ctx, f, 0, buf, sizeof buf, &len) == BT_OK && len == 3 && memcmp(buf, "xyz", 3) == 0, "replace swaps the content");
    listing l = { 0, 0 };
    check(r, s->list(p->ctx, "", on_file, &l) == BT_OK && l.seen == 1 && l.size == 3, "list shows the file once with its size");
    check(r, s->read(p->ctx, "../secret", 0, buf, sizeof buf, &len) == BT_E_INVALID, "a path with .. is refused");
    check(r, s->remove(p->ctx, f) == BT_OK && s->read(p->ctx, f, 0, buf, sizeof buf, &len) == BT_E_NOT_FOUND, "file can be removed");
}

static void check_phone(run *r, const bt_port *p) {
    if (p->device.caps & BT_CAP_CALL) {
        check(r, p->tel.is_emergency(p->ctx, "112") == 1, "112 is an emergency number");
        check(r, p->tel.is_emergency(p->ctx, "01700000000") == 0, "an ordinary number is not");
    } else skip(r, "calls are off");
    if (!(p->device.caps & BT_CAP_SMS)) skip(r, "messages are off");
    if (!(p->device.caps & BT_CAP_USSD_MENU)) skip(r, "USSD menus are off, so Money only dials the code");
    if (p->device.caps & BT_CAP_WAKE_ALARM) {
        int64_t now = p->sys.unix_time(p->ctx);
        int ok = p->sys.alarm_set(p->ctx, 0xB7u, now + 86400) == BT_OK && p->sys.alarm_set(p->ctx, 0xB7u, now + 90000) == BT_OK;
        check(r, ok && p->sys.alarm_clear(p->ctx, 0xB7u) == BT_OK, "an alarm can be set, moved and cleared");
    } else skip(r, "alarms from sleep are off");
}

int bt_port_check(const bt_port *port, bt_check_report report, void *arg) {
    run r = { report, arg, 0 };
    if (!check(&r, port->abi == BT_PORT_ABI, "abi matches") ||
        !check(&r, port->struct_size == sizeof(bt_port), "struct_size matches")) return r.fails;
    check_shape(&r, port);
    if (r.fails) return r.fails;   /* calling a missing function would crash */
    check_clock(&r, port);
    check_display(&r, port);
    check_store(&r, port);
    check_phone(&r, port);
    return r.fails;
}
