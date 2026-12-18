/* SPDX-License-Identifier: Apache-2.0
 * Runs the port tests on three things: the template, a small working port in
 * memory, and deliberately broken copies that the tests must catch. */
#include "bt_port_check.h"
#include "../../ports/template/bt_port_template.h"
#include <stdio.h>
#include <string.h>

typedef struct { char name[32]; unsigned char data[64]; size_t len; int used; } item;
typedef struct { item kv[4], files[4]; uint64_t clock; int ignore_replace, allow_dots, clock_back, wrong_size; } host;

static item *find(item *a, const char *n, int make) {
    for (int i = 0; i < 4; i++) if (a[i].used && strcmp(a[i].name, n) == 0) return &a[i];
    if (make) for (int i = 0; i < 4; i++) if (!a[i].used) { a[i].used = 1; a[i].len = 0; snprintf(a[i].name, sizeof a[i].name, "%s", n); return &a[i]; }
    return NULL;
}
static int put(item *it, const void *b, size_t n, int keep) {
    if (!it) return BT_E_NOMEM;
    size_t at = keep ? it->len : 0;
    if (at + n > sizeof it->data) return BT_E_NOMEM;
    memcpy(it->data + at, b, n); it->len = at + n; return BT_OK;
}
static uint64_t h_now(void *c) { host *h = c; if (h->clock_back && h->clock > 500) return 1; return ++h->clock; }
static int64_t h_unix(void *c) { (void)c; return 1797588960; }
static int32_t h_off(void *c) { (void)c; return 6 * 3600; }
static int h_kvget(void *c, const char *k, void *b, size_t cap, size_t *len) {
    host *h = c; item *i = find(h->kv, k, 0);
    if (!i) return BT_E_NOT_FOUND;
    *len = h->wrong_size ? cap : i->len;
    if (cap < i->len) return BT_E_NOMEM;
    memcpy(b, i->data, i->len); return BT_OK;
}
static int h_kvset(void *c, const char *k, const void *b, size_t n) { return put(find(((host *)c)->kv, k, 1), b, n, 0); }
static int h_del(item *a, const char *k) { item *i = find(a, k, 0); if (!i) return BT_E_NOT_FOUND; i->used = 0; return BT_OK; }
static int h_kvdel(void *c, const char *k) { return h_del(((host *)c)->kv, k); }
static int bad(host *h, const char *p) { return !h->allow_dots && strstr(p, "..") != NULL; }
static int h_read(void *c, const char *p, size_t off, void *b, size_t cap, size_t *len) {
    host *h = c; if (bad(h, p)) return BT_E_INVALID;
    item *i = find(h->files, p, 0); if (!i) return BT_E_NOT_FOUND;
    size_t n = off >= i->len ? 0 : i->len - off; if (n > cap) n = cap;
    memcpy(b, i->data + (n ? off : 0), n); *len = n; return BT_OK;
}
static int h_append(void *c, const char *p, const void *b, size_t n) { host *h = c; return bad(h, p) ? BT_E_INVALID : put(find(h->files, p, 1), b, n, 1); }
static int h_replace(void *c, const char *p, const void *b, size_t n) { host *h = c; return bad(h, p) ? BT_E_INVALID : put(find(h->files, p, 1), b, n, h->ignore_replace); }
static int h_remove(void *c, const char *p) { return h_del(((host *)c)->files, p); }
static int h_list(void *c, const char *d, void (*each)(void *, const char *, size_t), void *arg) {
    (void)d; host *h = c; for (int i = 0; i < 4; i++) if (h->files[i].used) each(arg, h->files[i].name, h->files[i].len); return BT_OK;
}
static int h_112(void *c, const char *n) { (void)c; return strcmp(n, "112") == 0; }
static int h_no112(void *c, const char *n) { (void)c; (void)n; return 0; }
static int h_noflush(void *c, int x, int y, int w, int h, const uint16_t *p, int s) { (void)c; (void)y; (void)h; (void)p; (void)s; return (x > 0 && w == 1) ? BT_E_IO : BT_OK; }

static void host_init(bt_port *p, host *h) {
    memset(h, 0, sizeof *h);
    bt_port_template_init(p, h);
    p->device.id = "host-in-memory";
    p->sys.now_ms = h_now; p->sys.unix_time = h_unix; p->sys.utc_offset_s = h_off;
    p->store = (bt_store){ h_kvget, h_kvset, h_kvdel, h_read, h_append, h_replace, h_remove, h_list };
    p->device.caps = BT_CAP_CALL; p->tel.is_emergency = h_112;
}

static void print(void *arg, bt_check_result res, const char *what) {
    int *n = arg; n[res]++;
    if (res != BT_CHECK_PASS || n[3]) printf("  %s  %s\n", res == BT_CHECK_PASS ? "pass" : res == BT_CHECK_FAIL ? "FAIL" : "skip", what);
}
static void quiet(void *arg, bt_check_result res, const char *what) { (void)what; ((int *)arg)[res]++; }

int main(int argc, char **argv) {
    bt_port p; host h; int bad_runs = 0;
    int n[4] = { 0, 0, 0, argc > 1 && strcmp(argv[1], "-v") == 0 };
    bt_port_template_init(&p, NULL);
    printf("template\n"); bad_runs += bt_port_check(&p, print, n) != 0;
    host_init(&p, &h);
    printf("host port\n"); bad_runs += bt_port_check(&p, print, n) != 0;
    printf("passed %d, failed %d, skipped %d\n", n[0], n[1], n[2]);

    int caught = 0, total = 0, q[3];
#define BROKEN(label, change) do { host_init(&p, &h); change; q[0] = q[1] = q[2] = 0; total++; \
        if (bt_port_check(&p, quiet, q) > 0) caught++; else printf("  MISSED broken port: %s\n", label); } while (0)
    BROKEN("old struct", p.struct_size = 4);
    BROKEN("wrong abi", p.abi = 99);
    BROKEN("no flush", p.display.flush = NULL);
    BROKEN("flush fails at the corner", p.display.flush = h_noflush);
    BROKEN("capability with no function", p.device.caps |= BT_CAP_TORCH; p.misc.torch = NULL);
    BROKEN("menu without USSD", p.device.caps |= BT_CAP_USSD_MENU);
    BROKEN("too little heap", p.device.core_heap_bytes = 1024);
    BROKEN("screen too large", p.device.width = 480);
    BROKEN("112 unknown", p.tel.is_emergency = h_no112);
    BROKEN("clock goes back", h.clock_back = 1);
    BROKEN("replace appends", h.ignore_replace = 1);
    BROKEN("path escape allowed", h.allow_dots = 1);
    BROKEN("wrong length", h.wrong_size = 1);
    printf("broken ports caught: %d of %d\n", caught, total);
    return bad_runs || caught != total;
}
