/* SPDX-License-Identifier: Apache-2.0 */
#include "phonetic.h"
#include <string.h>

typedef struct {
    const char *latin;
    int n, vowel;
    const char *full[4], *sign[4], *before;
} bt_sound;
typedef struct {
    const char *text;
    int kind, count;
    const char *latin[3], *digits[3];
} bt_token;
#include "sounds.h"

static int bt_split(const char *latin, const bt_sound **sounds) {
    int count = 0;
    while (*latin && count < BT_SOUND_MAX) {
        const bt_sound *best = NULL;
        size_t longest = 0;
        for (size_t i = 0; i < sizeof(bt_sounds)/sizeof(*bt_sounds); ++i) {
            const bt_sound *s = &bt_sounds[i];
            size_t len = strlen(s->latin);
            if (len > longest && !strncmp(latin, s->latin, len)) {
                best = s;
                longest = len;
            }
        }
        if (!best) return 0;
        sounds[count++] = best;
        latin += longest;
    }
    return count;
}

static bool bt_join(const char *prev, const char *next) {
    char pair[16];
    strcpy(pair, prev);
    strcat(pair, next);
    for (size_t j = 0; j < sizeof(bt_joins)/sizeof(*bt_joins); ++j)
        if (!strcmp(pair, bt_joins[j])) return true;
    return false;
}

static void bt_build(char *out, const bt_sound **sounds, int n, int pick, int which, int loose) {
    const char *prev = NULL;
    *out = 0;
    for (int i = 0; i < n; ++i) {
        const bt_sound *s = sounds[i], *after = i+1 < n ? sounds[i+1] : NULL;
        int k = i == pick ? which : 0;
        const char *c = s->full[k];
        bool join = false;
        if (s->vowel) {
            if (prev) c = s->sign[k];
            else if (*out && !k && !strcmp(s->latin, "o")) c = BT_O_AFTER_VOWEL;
            prev = NULL;
        } else {
            if (!k && after && after->vowel && !strcmp(s->latin, "ng")) c = BT_NG_BEFORE_VOWEL;
            if (!k && after && *after->before && !strcmp(s->latin, "n")) c = after->before;
            if (prev && i != loose) {
                if (!k && !strcmp(s->latin, "y")) { c = "য"; join = true; }
                else join = bt_join(prev, c);
            }
            prev = strstr(BT_NO_SIGN, c) ? NULL : c+strlen(c)-3;
        }
        if (strlen(out) + (join ? 3 : 0) + strlen(c) >= BT_WORD_MAX) { *out = 0; return; }
        if (join) strcat(out, "্");
        strcat(out, c);
    }
}

void bt_spell(char out[BT_WORD_MAX], const char *latin, int variant) {
    const bt_sound *sounds[BT_SOUND_MAX];
    int n = bt_split(latin, sounds);
    int i = n-1;
    while (i >= 0 && sounds[i]->n == 1) --i;
    bt_build(out, sounds, n, i, i < 0 ? 0 : variant % sounds[i]->n, -1);
}

bool bt_dictionary_load(bt_dictionary *out, const uint8_t *data, size_t len) {
    *out = (bt_dictionary){0};
    if (!data || !len || len > BT_PACK_MAX) return false;
    unsigned size = 0;
    for (size_t i = 0; i < len; ++i) {
        if ((data[i] & 127) >= sizeof(bt_tokens)/sizeof(*bt_tokens) || ++size > BT_SOUND_MAX)
            return false;
        if (data[i] & 128) size = 0;
    }
    if (size) return false;
    *out = (bt_dictionary){data, len};
    return true;
}

/* Match a prefix before expanding the remaining sounds. The high bit marks the
 * last token. A plain hasanta consumes no key; ya- and ba-phala have tokens. */
static bool bt_match(const uint8_t *p, const char *input, bool digits, char *latin, int *budget) {
    if (--*budget < 0) return false;
    const bt_token *t = &bt_tokens[*p & 127];
    bool last = (*p & 128) != 0;
    const bt_token *next = last ? NULL : &bt_tokens[p[1] & 127];
    int options = 1;
    if (t->kind == 1) {
        if (last) options = 2;
        else if (next->kind != 2 && strncmp(next->text, "্", 3)) options = 3;
    }
    for (int i = 0; i < t->count; ++i) {
        const char *form = digits ? t->digits[i] : t->latin[i];
        size_t len = strlen(form);
        if (strncmp(form, input, len)) continue;
        for (int j = 0; j < options; ++j) {
            char extra = last ? (j ? 'o' : 0) : j == 0 ? 'o' : j == 1 ? 0 : 'a';
            if (options == 1) extra = 0;
            if (extra && input[len] != (digits ? (extra == 'o' ? '6' : '2') : extra)) continue;
            size_t used = len + !!extra;
            if (last ? input[used] != 0 :
                !bt_match(p+1, input+used, digits, latin+used, budget)) continue;
            memcpy(latin, t->latin[i], len);
            if (extra) latin[len] = extra;
            if (last) latin[used] = 0;
            return true;
        }
    }
    return false;
}

size_t bt_unpack(bt_dictionary dict, size_t at, char word[BT_WORD_MAX]) {
    *word = 0;
    while (at < dict.len) {
        uint8_t token = dict.data[at++];
        strcat(word, bt_tokens[token & 127].text);
        if (token & 128) return at;
    }
    return 0;
}

static void bt_offer(bt_choices *out, const char *word, const char *latin) {
    if (!*word || out->count == BT_CHOICES) return;
    for (int i = 0; i < out->count; ++i)
        if (!strcmp(word, out->words[i])) return;
    strcpy(out->words[out->count], word);
    strcpy(out->latin[out->count++], latin);
}

void bt_suggest(bt_choices *out, const char *input, bool digits, bt_dictionary dict) {
    out->count = 0;
    if (!*input || strlen(input) > BT_SOUND_MAX) return;
    char word[BT_WORD_MAX], latin[BT_SOUND_MAX+1];
    for (size_t i = 0; i < dict.len && out->count < BT_CHOICES;) {
        size_t start = i;
        while (!(dict.data[i++] & 128)) {}
        int budget = 400;
        if (!bt_match(dict.data+start, input, digits, latin, &budget)) continue;
        bt_unpack(dict, start, word);
        bt_offer(out, word, latin);
    }
    if (digits) return;
    const bt_sound *sounds[BT_SOUND_MAX];
    int n = bt_split(input, sounds);
    bt_build(word, sounds, n, -1, 0, -1);
    for (int i = 1; i < out->count; ++i) {
        if (strcmp(out->words[i], word)) continue;
        memmove(out->words[1], out->words[0], i*BT_WORD_MAX);
        strcpy(out->words[0], word);
        break;
    }
    bt_offer(out, word, input);
    for (int i = n-1; i >= 0; --i) {
        if (sounds[i]->n < 2) continue;
        for (int k = 1; k < sounds[i]->n; ++k) {
            bt_build(word, sounds, n, i, k, -1);
            bt_offer(out, word, input);
        }
        break;
    }
    for (int i = n-1; i > 0; --i) {
        if (sounds[i]->vowel || sounds[i-1]->vowel) continue;
        bt_build(word, sounds, n, -1, 0, i);
        bt_offer(out, word, input);
        break;
    }
    if (out->count > 6) out->count = 6;
}
