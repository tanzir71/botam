/* SPDX-License-Identifier: Apache-2.0 */
#include "arena.h"
#include <string.h>

typedef struct bt_block {
    _Alignas(max_align_t) size_t size;
    struct bt_block *prev, *next;
    bt_arena *owner;
} bt_block;

int bt_arena_init(bt_arena *a, void *mem, size_t len) {
    if (!mem || (uintptr_t)mem % _Alignof(bt_block) || len <= sizeof(bt_block)) return 0;
    *a = (bt_arena){.first = mem};
    *(bt_block *)mem = (bt_block){.size = len - sizeof(bt_block)};
    return 1;
}

void *bt_alloc(void *arena, size_t bytes) {
    bt_arena *a = arena;
    size_t mask = _Alignof(bt_block) - 1;
    if (!a || !bytes || bytes > SIZE_MAX - mask) return NULL;
    bytes = (bytes + mask) & ~mask;
    for (bt_block *b = a->first; b; b = b->next) {
        if (b->owner || b->size < bytes) continue;
        if (b->size - bytes > sizeof(*b)) {
            bt_block *tail = (void *)((uint8_t *)(b + 1) + bytes);
            *tail = (bt_block){b->size - bytes - sizeof(*b), b, b->next, NULL};
            if (tail->next) tail->next->prev = tail;
            b->next = tail;
            b->size = bytes;
        }
        b->owner = a;
        a->used += b->size + sizeof(*b);
        if (a->peak < a->used) a->peak = a->used;
        return b + 1;
    }
    return NULL;
}

static void bt_join(bt_block *b) {
    if (!b->next || b->next->owner) return;
    b->size += sizeof(*b) + b->next->size;
    b->next = b->next->next;
    if (b->next) b->next->prev = b;
}

void bt_free(void *p) {
    if (!p) return;
    bt_block *b = (bt_block *)p - 1;
    b->owner->used -= b->size + sizeof(*b);
    b->owner = NULL;
    bt_join(b);
    if (b->prev && !b->prev->owner) bt_join(b->prev);
}

void *bt_resize(void *arena, void *p, size_t bytes) {
    if (!p) return bt_alloc(arena, bytes);
    size_t old = ((bt_block *)p - 1)->size;
    if (bytes && bytes <= old) return p;
    void *q = bt_alloc(arena, bytes);
    if (q) memcpy(q, p, old);
    if (q || !bytes) bt_free(p);
    return q;
}

void *bt_zero(void *arena, size_t count, size_t size) {
    if (!size || count > SIZE_MAX / size) return NULL;
    void *p = bt_alloc(arena, count * size);
    return p ? memset(p, 0, count * size) : NULL;
}
