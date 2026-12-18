/* SPDX-License-Identifier: Apache-2.0 */
/* Session-only, flat storage. No host filesystem calls. */
#include "sim.h"
#include <string.h>

static int bt_valid(const char *key) {
    return key && *key && !strstr(key, "..") && !strpbrk(key, "/\\") &&
           strlen(key) < sizeof(((bt_record *)0)->name);
}

static bt_record *bt_find(bt_record *records, const char *key, int create) {
    bt_record *empty = NULL;
    for (int i = 0; i < 8; ++i) {
        if (!strcmp(records[i].name, key)) return &records[i];
        if (!records[i].name[0]) empty = &records[i];
    }
    return create ? empty : NULL;
}

static int bt_write(bt_record *records, const char *key, const void *src, size_t n, int add) {
    if (!bt_valid(key) || (!src && n)) return BT_E_INVALID;
    bt_record *r = bt_find(records, key, 1);
    if (!r) return BT_E_NOMEM;
    size_t offset = add ? r->len : 0;
    if (n > sizeof(r->data) - offset) return BT_E_NOMEM;
    memcpy(r->name, key, strlen(key) + 1);
    if (n) memcpy(r->data + offset, src, n);
    r->len = offset + n;
    return BT_OK;
}

static int bt_erase(bt_record *records, const char *key) {
    if (!bt_valid(key)) return BT_E_INVALID;
    bt_record *r = bt_find(records, key, 0);
    if (!r) return BT_E_NOT_FOUND;
    memset(r, 0, sizeof(*r));
    return BT_OK;
}

static int bt_get(void *ctx, const char *key, void *dst, size_t cap, size_t *n) {
    if (!bt_valid(key) || !n || (!dst && cap)) return BT_E_INVALID;
    bt_record *r = bt_find(((bt_sim *)ctx)->keys, key, 0);
    if (!r) return BT_E_NOT_FOUND;
    *n = r->len;
    if (cap < *n) return BT_E_NOMEM;
    if (*n) memcpy(dst, r->data, *n);
    return BT_OK;
}

static int bt_set(void *ctx, const char *key, const void *src, size_t n) {
    return bt_write(((bt_sim *)ctx)->keys, key, src, n, 0);
}

static int bt_del(void *ctx, const char *key) {
    return bt_erase(((bt_sim *)ctx)->keys, key);
}

static int bt_read(void *ctx, const char *key, size_t off, void *dst, size_t cap, size_t *n) {
    if (!bt_valid(key) || !n || (!dst && cap)) return BT_E_INVALID;
    bt_record *r = bt_find(((bt_sim *)ctx)->files, key, 0);
    if (!r) return BT_E_NOT_FOUND;
    *n = off < r->len ? r->len - off : 0;
    if (*n > cap) *n = cap;
    if (*n) memcpy(dst, r->data + off, *n);
    return BT_OK;
}

static int bt_append(void *ctx, const char *key, const void *src, size_t n) {
    return bt_write(((bt_sim *)ctx)->files, key, src, n, 1);
}

static int bt_replace(void *ctx, const char *key, const void *src, size_t n) {
    return bt_write(((bt_sim *)ctx)->files, key, src, n, 0);
}

static int bt_remove(void *ctx, const char *key) {
    return bt_erase(((bt_sim *)ctx)->files, key);
}

static int bt_list(void *ctx, const char *dir, void (*each)(void *, const char *, size_t),
                   void *arg) {
    if (!dir || *dir || !each) return BT_E_INVALID;
    bt_record *r = ((bt_sim *)ctx)->files;
    for (int i = 0; i < 8; ++i) if (*r[i].name) each(arg, r[i].name, r[i].len);
    return BT_OK;
}

void bt_storage(bt_port *p) {
    p->store = (bt_store){bt_get, bt_set, bt_del, bt_read, bt_append,
                          bt_replace, bt_remove, bt_list};
}
