// SPDX-License-Identifier: Apache-2.0
// HarfBuzz's allocator ABI has no context parameter. Bind its single-threaded
// caches to one live arena and release them before returning the arena.
#include <stddef.h>
extern "C" {
void *bt_alloc(void *, size_t);
void bt_free(void *);
void *bt_resize(void *, void *, size_t);
void *bt_zero(void *, size_t, size_t);
}

struct bt_binding {
    void *arena;
    void (*cleanup[32])();
    unsigned count;
};

static bt_binding &bt_library() {
    static bt_binding binding = {};
    return binding;
}

extern "C" bool bt_bind(void *arena) {
    auto &b = bt_library();
    if (arena && b.arena) return false;
    while (b.count) b.cleanup[--b.count]();
    b.arena = arena;
    return true;
}

static void bt_register(void (*fn)()) {
    auto &b = bt_library();
    if (b.count < 32) b.cleanup[b.count++] = fn;
}

#define HB_TINY
#define HB_CUSTOM_MALLOC
#define hb_atexit bt_register
#include "hb/harfbuzz.cc"

extern "C" void *hb_malloc_impl(size_t n) { return bt_alloc(bt_library().arena, n); }
extern "C" void *hb_calloc_impl(size_t n, size_t s) { return bt_zero(bt_library().arena, n, s); }
extern "C" void *hb_realloc_impl(void *p, size_t n) {
    return bt_resize(bt_library().arena, p, n);
}
extern "C" void hb_free_impl(void *p) { bt_free(p); }
