/* SPDX-License-Identifier: Apache-2.0 */
#pragma once
#include "botam/port.h"
#include <stdbool.h>

typedef struct {
    char name[64];
    uint8_t data[1024];
    size_t len;
} bt_record;

typedef struct {
    bt_port port;
    bt_core *core;
    uint8_t *words;
    void *heap;
    uint16_t *screen;
    uint64_t clock;
    unsigned pixels;
    int64_t alarm;
    uint32_t alarm_id;
    bt_record files[8], keys[8];
    bt_call_state call;
    uint64_t change_at;
    uint32_t call_id;
    int mute, torch;
    bt_route route;
    bool read_requested;
    char spoken[2048];
} bt_sim;

void bt_storage(bt_port *port);
int bt_sim_key(const char *name);
bt_sim *bt_sim_open(int w, int h);
void bt_sim_close(bt_sim *sim);
uint32_t bt_sim_step(bt_sim *sim, unsigned ms, int key, int up);
uint16_t *bt_sim_pixels(bt_sim *sim);
const char *bt_sim_title(bt_sim *sim);
void bt_sim_enable_reader(bt_sim *sim);
char *bt_sim_read(bt_sim *sim, int force);
int bt_sim_language(bt_sim *sim);
int bt_sim_brand(bt_sim *s, unsigned ink, unsigned mark, const char *name, int logo);
uint8_t *bt_sim_logo(bt_sim *s);
void bt_sim_start(bt_sim *s, int minute, int year, int month, int day, int elapsed);
int bt_sim_ring(bt_sim *s, int unknown);
int bt_sim_scam(bt_sim *s);
int bt_sim_demo(bt_sim *s, int kind);
uint8_t *bt_sim_words(bt_sim *s);
int bt_sim_install(bt_sim *s, size_t len);
