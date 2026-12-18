/* SPDX-License-Identifier: Apache-2.0
 * Botam port template. Copy this folder, rename it, and fill in one block at a time.
 *
 * It compiles and passes the port tests as it stands, because every feature is
 * switched off. Work in this order, and run tests/port/ after each step:
 *
 *   1. display, keys, sys        you can see and use every screen
 *   2. store                     settings and messages survive a restart
 *   3. sms, tel                  it is a phone
 *   4. alarms, audio, ussd       it is a good phone
 *   5. the rest                  only what your hardware has
 *
 * Turn on a BT_CAP_ bit only when that block works. Botam hides what is off.
 * Never log numbers, names, message text or a reply marked BT_USSD_SECRET.
 */
#include "bt_port_template.h"

#define NOT_YET() do { (void)ctx; return BT_E_UNSUPPORTED; } while (0)

/* ---- 1. clock, power ---- */
static uint64_t now_ms(void *ctx) { (void)ctx; return 0; /* monotonic, must count during sleep */ }
static int64_t unix_time(void *ctx) { (void)ctx; return 0; /* 0 means not known yet */ }
static int32_t utc_offset_s(void *ctx) { (void)ctx; return 0; }
static int alarm_set(void *ctx, uint32_t id, int64_t unix_utc) { (void)id; (void)unix_utc; NOT_YET(); }
static int alarm_clear(void *ctx, uint32_t id) { (void)id; NOT_YET(); }
static void log_line(void *ctx, int level, const char *msg) { (void)ctx; (void)level; (void)msg; }
static int power_off(void *ctx) { NOT_YET(); }

/* ---- 1. screen ---- */
static int flush(void *ctx, int x, int y, int w, int h, const uint16_t *px, int stride) {
    (void)x; (void)y; (void)w; (void)h; (void)px; (void)stride;
    (void)ctx;
    return BT_OK; /* send the rectangle to the panel, then return */
}
static int backlight(void *ctx, uint8_t percent) { (void)percent; NOT_YET(); }

/* ---- 2. storage ---- */
static int kv_get(void *ctx, const char *key, void *buf, size_t cap, size_t *len) {
    (void)key; (void)buf; (void)cap; (void)len; NOT_YET();
}
static int kv_set(void *ctx, const char *key, const void *buf, size_t len) {
    (void)key; (void)buf; (void)len; NOT_YET();
}
static int kv_del(void *ctx, const char *key) { (void)key; NOT_YET(); }
static int file_read(void *ctx, const char *path, size_t off, void *buf, size_t cap, size_t *len) {
    (void)path; (void)off; (void)buf; (void)cap; (void)len; NOT_YET();
}
static int file_append(void *ctx, const char *path, const void *buf, size_t len) {
    (void)path; (void)buf; (void)len; NOT_YET();
}
static int file_replace(void *ctx, const char *path, const void *buf, size_t len) {
    (void)path; (void)buf; (void)len; NOT_YET(); /* write a new file, then rename */
}
static int file_remove(void *ctx, const char *path) { (void)path; NOT_YET(); }
static int file_list(void *ctx, const char *dir, void (*each)(void *, const char *, size_t), void *arg) {
    (void)dir; (void)each; (void)arg; NOT_YET();
}

/* ---- 3. calls: BT_CAP_CALL ---- */
static int dial(void *ctx, uint8_t sim, const char *number) { (void)sim; (void)number; NOT_YET(); }
static int allow(void *ctx, uint32_t call) { (void)call; NOT_YET(); }
static int silence(void *ctx, uint32_t call) { (void)call; NOT_YET(); }
static int answer(void *ctx, uint32_t call) { (void)call; NOT_YET(); }
static int hangup(void *ctx, uint32_t call) { (void)call; NOT_YET(); }
static int dtmf(void *ctx, uint32_t call, char digit) { (void)call; (void)digit; NOT_YET(); }
static int mute(void *ctx, int on) { (void)on; NOT_YET(); }
static int route(void *ctx, bt_route r) { (void)r; NOT_YET(); }
static int is_emergency(void *ctx, const char *number) { (void)number; NOT_YET(); }

/* ---- 3. messages: BT_CAP_SMS ---- */
static int sms_send(void *ctx, uint8_t sim, const char *to, const char *text, uint32_t token) {
    (void)sim; (void)to; (void)text; (void)token; NOT_YET();
}

/* ---- 4. USSD: BT_CAP_USSD, and BT_CAP_USSD_MENU if a session can be answered ---- */
static int ussd_start(void *ctx, uint8_t sim, const char *code) { (void)sim; (void)code; NOT_YET(); }
static int ussd_reply(void *ctx, uint8_t sim, const char *text, uint32_t flags) {
    (void)sim; (void)text; (void)flags; NOT_YET();
}
static int ussd_cancel(void *ctx, uint8_t sim) { (void)sim; NOT_YET(); }

/* ---- 4. sound ---- */
static int play_file(void *ctx, const char *path, int loop, uint32_t token) {
    (void)path; (void)loop; (void)token; NOT_YET();
}
static int speak(void *ctx, const char *lang, const char *text, uint32_t token) {
    (void)lang; (void)text; (void)token; NOT_YET();
}
static int audio_stop(void *ctx) { NOT_YET(); }
static int volume(void *ctx, uint8_t percent) { (void)percent; NOT_YET(); }
static int record_start(void *ctx, const char *path) { (void)path; NOT_YET(); }
static int record_stop(void *ctx) { NOT_YET(); }
static int fm_tune(void *ctx, uint32_t khz) { (void)khz; NOT_YET(); }

/* ---- 5. extras ---- */
static int torch(void *ctx, int on) { (void)on; NOT_YET(); }
static int vibrate(void *ctx, uint32_t ms) { (void)ms; NOT_YET(); }
static int hotspot(void *ctx, int on, const char *name, const char *password) {
    (void)on; (void)name; (void)password; NOT_YET();
}
static int location_once(void *ctx) { NOT_YET(); }
static int net_open(void *ctx, const char *host, uint16_t port, const char *sha256_pin, uint32_t *id) {
    (void)host; (void)port; (void)sha256_pin; (void)id; NOT_YET();
}
static int net_write(void *ctx, uint32_t id, const void *buf, size_t len) {
    (void)id; (void)buf; (void)len; NOT_YET();
}
static int net_close(void *ctx, uint32_t id) { (void)id; NOT_YET(); }

void bt_port_template_init(bt_port *p, void *ctx) {
    *p = (bt_port){
        .abi = BT_PORT_ABI,
        .struct_size = sizeof(bt_port),
        .ctx = ctx,
        .device = { .id = "maker-model-board", .width = 240, .height = 320, .ppi = 167,
                    .sims = 2, .caps = 0, .core_heap_bytes = 4u * 1024u * 1024u },
        .sys = { now_ms, unix_time, utc_offset_s, alarm_set, alarm_clear, log_line, power_off },
        .display = { flush, backlight },
        .store = { kv_get, kv_set, kv_del, file_read, file_append, file_replace, file_remove, file_list },
        .tel = { dial, allow, silence, answer, hangup, dtmf, mute, route, is_emergency },
        .sms = { sms_send },
        .ussd = { ussd_start, ussd_reply, ussd_cancel },
        .audio = { play_file, speak, audio_stop, volume, record_start, record_stop, fm_tune },
        .misc = { torch, vibrate, hotspot, location_once },
        .net = { net_open, net_write, net_close },
    };
}
