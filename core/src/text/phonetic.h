/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { BT_SOUND_MAX = 24, BT_WORD_MAX = 224, BT_CHOICES = 12, BT_PACK_MAX = 120000 };
typedef struct {
    char words[BT_CHOICES][BT_WORD_MAX];
    char latin[BT_CHOICES][BT_SOUND_MAX+1];
    int count;
} bt_choices;
typedef struct { const uint8_t *data; size_t len; } bt_dictionary;
bool bt_dictionary_load(bt_dictionary *out, const uint8_t *data, size_t len);
size_t bt_unpack(bt_dictionary dict, size_t at, char word[BT_WORD_MAX]);
void bt_suggest(bt_choices *out, const char *input, bool digits, bt_dictionary dict);
void bt_spell(char out[BT_WORD_MAX], const char *latin, int variant);
