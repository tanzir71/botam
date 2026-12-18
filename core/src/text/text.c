/* SPDX-License-Identifier: Apache-2.0 */
#include "text.h"
#include "hb/hb.h"
#include "stb_truetype.h"
#include <string.h>

extern const unsigned char bt_font_0[], bt_font_1[], bt_font_2[];
extern const size_t bt_font_len_0, bt_font_len_1, bt_font_len_2;
bool bt_bind(void *arena);

typedef struct {
    hb_font_t *font;
    stbtt_fontinfo raster;
} bt_face;

typedef struct {
    unsigned id, stamp;
    int x, y, w, h;
    uint8_t mask[576];
} bt_glyph;

struct bt_text {
    bt_face faces[3];
    hb_buffer_t *buffer;
    unsigned clock;
    bt_glyph cache[96 * 1024 / sizeof(bt_glyph)];
};

void bt_text_end(bt_text *t) {
    if (!t) return;
    for (int i = 0; i < 3; ++i) hb_font_destroy(t->faces[i].font);
    hb_buffer_destroy(t->buffer);
    bt_bind(NULL);
    bt_free(t);
}

bt_text *bt_text_init(bt_arena *a) {
    const uint8_t *bytes[] = {bt_font_0, bt_font_1, bt_font_2};
    size_t lengths[] = {bt_font_len_0, bt_font_len_1, bt_font_len_2};
    bt_text *t = bt_zero(a, 1, sizeof(*t));
    if (!t || !bt_bind(a)) {
        bt_free(t);
        return NULL;
    }
    t->buffer = hb_buffer_create();
    if (t->buffer == hb_buffer_get_empty()) goto fail;
    for (int i = 0; i < 3; ++i) {
        bt_face *f = &t->faces[i];
        f->raster.userdata = a;
        if (!stbtt_InitFont(&f->raster, bytes[i], 0)) goto fail;
        hb_blob_t *blob = hb_blob_create((const char *)bytes[i], lengths[i],
                                         HB_MEMORY_MODE_READONLY, NULL, NULL);
        hb_face_t *face = hb_face_create(blob, 0);
        hb_blob_destroy(blob);
        f->font = hb_font_create(face);
        hb_face_destroy(face);
        if (!hb_face_get_glyph_count(hb_font_get_face(f->font))) goto fail;
    }
    return t;
fail:
    bt_text_end(t);
    return NULL;
}

static bool bt_shape(bt_text *t, bt_style style, const char *s) {
    if (!t || !s || style.weight < 0 || style.weight > 2 || style.px < 1 ||
        style.px > 128 || strlen(s) > 4096) return false;
    hb_buffer_t *b = t->buffer;
    hb_buffer_reset(b);
    /* The process default language outlives a simulator arena. Always supply
     * the language of this run, including the mixed Latin/Bangla date. */
    bool bn = false;
    for (const unsigned char *p = (const unsigned char *)s; *p; ++p) {
        if (*p == 0xe0 && (p[1] == 0xa6 || p[1] == 0xa7)) bn = true;
    }
    hb_language_t language = hb_language_from_string(bn ? "bn" : "en", 2);
    if (!language) return false;
    hb_buffer_set_language(b, language);
    hb_buffer_set_script(b, bn ? HB_SCRIPT_BENGALI : HB_SCRIPT_LATIN);
    hb_buffer_set_direction(b, HB_DIRECTION_LTR);
    hb_buffer_add_utf8(b, s, -1, 0, -1);
    hb_font_t *font = t->faces[style.weight].font;
    hb_font_set_scale(font, style.px * 64, style.px * 64);
    return hb_shape_full(font, b, NULL, 0, NULL) && hb_buffer_allocation_successful(b);
}

static void bt_draw_glyph(bt_text *t, bt_style style, unsigned glyph, int x, int y,
                          uint16_t ink, bt_paint paint, void *ctx) {
    unsigned id = (style.weight << 24) | (style.px << 16) | glyph;
    bt_glyph *g = t->cache;
    for (size_t i = 0; i < sizeof(t->cache) / sizeof(*g); ++i) {
        bt_glyph *item = &t->cache[i];
        if (item->id == id) {
            item->stamp = ++t->clock;
            paint(ctx, x + item->x, y + item->y, item->w, item->h, item->mask, ink);
            return;
        }
        if (item->stamp < g->stamp) g = item;
    }
    stbtt_fontinfo *f = &t->faces[style.weight].raster;
    float scale = stbtt_ScaleForMappingEmToPixels(f, style.px);
    int w, h, dx, dy;
    uint8_t *mask = stbtt_GetGlyphBitmap(f, scale, scale, glyph, &w, &h, &dx, &dy);
    if (!mask) return;
    paint(ctx, x + dx, y + dy, w, h, mask, ink);
    if ((size_t)w * h <= sizeof(g->mask)) {
        *g = (bt_glyph){.id = id, .stamp = ++t->clock, .x = dx, .y = dy, .w = w, .h = h};
        memcpy(g->mask, mask, w * h);
    }
    stbtt_FreeBitmap(mask, f->userdata);
}

int bt_run(bt_text *t, bt_style style, const char *s, int x, int baseline,
           uint16_t ink, bt_paint paint, void *ctx) {
    if (!bt_shape(t, style, s)) return 0;
    unsigned n;
    hb_glyph_info_t *info = hb_buffer_get_glyph_infos(t->buffer, &n);
    hb_glyph_position_t *pos = hb_buffer_get_glyph_positions(t->buffer, NULL);
    int advance = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (paint) bt_draw_glyph(t, style, info[i].codepoint, x + (advance + pos[i].x_offset
                                 + 32) / 64, baseline - pos[i].y_offset / 64, ink, paint, ctx);
        advance += pos[i].x_advance;
    }
    return (advance + 32) / 64;
}

int bt_width(bt_text *t, bt_style style, const char *s) {
    return bt_run(t, style, s, 0, 0, 0, NULL, NULL);
}

void bt_erase(bt_text *t, bt_style style, char *text) {
    if (!*text || !bt_shape(t, style, text)) return;
    unsigned n;
    hb_glyph_info_t *info = hb_buffer_get_glyph_infos(t->buffer, &n);
    if (!n) return;
    size_t at = info[n-1].cluster;
    /* Some fonts split a conjunct after a visible hasanta. */
    while (at >= 3 && !memcmp(text+at-3, "\xe0\xa7\x8d", 3)) {
        at -= 3;
        if (!at) break;
        do { --at; } while (at && (text[at] & 0xc0) == 0x80);
    }
    text[at] = 0;
}

/* Byte offset for a left-to-right Latin or Bangla line. Only break between
 * HarfBuzz clusters. Prefer whitespace for wrapping; reserve the ellipsis. */
size_t bt_break(bt_text *t, bt_style style, const char *s, int width, bool ellipsis) {
    if (width <= 0 || !s) return 0;
    if (bt_width(t, style, s) <= width && strlen(s) <= 4096) return strlen(s);
    if (ellipsis) width -= bt_width(t, style, "…");
    if (!bt_shape(t, style, s)) return 0;
    unsigned n;
    hb_glyph_info_t *info = hb_buffer_get_glyph_infos(t->buffer, &n);
    hb_glyph_position_t *pos = hb_buffer_get_glyph_positions(t->buffer, NULL);
    size_t word = 0;
    int advance = 0;
    for (unsigned i = 0; i < n; ++i) {
        size_t at = info[i].cluster;
        if (s[at] == ' ') word = at;
        advance += pos[i].x_advance;
        if ((advance + 32) / 64 > width) return !ellipsis && word ? word : at;
    }
    return strlen(s);
}
