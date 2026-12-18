/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *first;
    size_t peak, used;
} bt_arena;

int bt_arena_init(bt_arena *a, void *mem, size_t len);
void *bt_alloc(void *arena, size_t bytes);
void bt_free(void *p);
void *bt_resize(void *arena, void *p, size_t bytes);
void *bt_zero(void *arena, size_t count, size_t size);
