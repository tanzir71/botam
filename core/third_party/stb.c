/* SPDX-License-Identifier: Apache-2.0 */
#include <stddef.h>
void *bt_alloc(void *, size_t);
void bt_free(void *);
#define STBTT_malloc(n, ctx) bt_alloc(ctx, n)
#define STBTT_free(p, ctx) bt_free(p)
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
