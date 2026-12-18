/* SPDX-License-Identifier: Apache-2.0 */
#include "nokia.h"
#include "apps/home.h"
#include "bt_port_check.h"
#include "syscode.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The driver ABI exports one sys_data. The host fixture only uses RAM. */
struct sys_data sys_data;

int sys_getkeymap(uint8_t *map) {
    memset(map, 0xff, 64);
#define BT_FIXTURE(number, name) map[number] = number;
    KEYPAD_ENUM(BT_FIXTURE)
#undef BT_FIXTURE
    return 1;
}

void sys_start(void) { sys_data.init_done = 1; }
void sys_brightness(unsigned percent) { sys_data.brightness = percent; }
void sys_framebuffer(void *data) { sys_data.framebuf = data; }
void sys_start_refresh(void) { assert(!sys_data.user[0]); sys_data.user[0] = 1; }
void sys_wait_refresh(void) { assert(sys_data.user[0]); sys_data.user[0] = 0; }
uint32_t sys_timer_ms(void) { return sys_data.chip_id; }

int sys_event(int *key) {
    if (!sys_data.user[1]) return EVENT_END;
    *key = sys_data.keytrn[0][sys_data.user[1]];
    if (!sys_data.user[2]++) return EVENT_KEYDOWN;
    sys_data.user[1] = sys_data.user[2] = 0;
    return EVENT_KEYUP;
}

static void bt_press(bt_core *core, bt_port *port, bt_key key) {
    for (int i = 1; i < 64; ++i)
        if (sys_data.keytrn[0][i] == key) sys_data.user[1] = i;
    assert(sys_data.user[1]);
    sys_data.chip_id += 80;
    bt_handheld_step(core, port);
}

static void bt_report(void *ctx, bt_check_result result, const char *what) {
    (void)ctx;
    if (result == BT_CHECK_FAIL) fprintf(stderr, "%s\n", what);
}

int main(void) {
    bt_handheld phone;
    bt_port port;
    short fixture = 0;
    sys_data.display.w1 = BT_PANEL_W;
    sys_data.display.h1 = BT_PANEL_H;
    sys_data.lcd_id = 0x773503;
    lcd_appinit();
    assert(!memcmp(sys_data.bl_extra, (uint8_t[]){14, 14, 14, 0}, 4));
    assert(bt_handheld_init(&phone, &port) == BT_E_UNSUPPORTED);
    sys_data.keymap_addr = &fixture;
    assert(bt_handheld_init(&phone, &port) == BT_E_UNSUPPORTED);
    keytrn_init();
    sys_data.lcd_id = 0;
    assert(bt_handheld_init(&phone, &port) == BT_E_UNSUPPORTED);
    sys_data.lcd_id = 0x773503;
    assert(bt_handheld_init(&phone, &port) == BT_OK);
    assert(!port.device.caps && sys_data.framebuf == (void *)phone.panel);
    assert(!bt_port_check(&port, bt_report, NULL));
    assert(port.display.backlight(&phone, 52) == BT_OK && sys_data.brightness == 52);
    assert(port.display.backlight(&phone, 101) == BT_E_INVALID);
    uint16_t patch[] = {1, 2, 0, 3, 4};
    assert(port.display.flush(&phone, 1, 0, 2, 2, patch, 3) == BT_OK);
    assert(phone.panel[1] == 1 && phone.panel[BT_PANEL_W+2] == 4);
    assert(port.display.flush(&phone, 127, 0, 2, 2, patch, 3) == BT_E_INVALID);
    sys_data.chip_id = UINT32_MAX;
    assert(port.sys.now_ms(&phone) == UINT32_MAX);
    sys_data.chip_id = 1;
    assert(port.sys.now_ms(&phone) == UINT64_C(4294967297));
    /* Start the UI at zero so the two Home renders show the same initial hint. */
    assert(bt_handheld_init(&phone, &port) == BT_OK && port.sys.now_ms(&phone) == 0);
    bt_core core;
    void *heap = malloc(BT_ARENA_BYTES);
    assert(heap && bt_core_init(&core, &port, heap, BT_ARENA_BYTES) == BT_OK);
    bt_handheld_step(&core, &port);
    uint16_t home[BT_PANEL_W*BT_PANEL_H];
    memcpy(home, phone.panel, sizeof(home));
    bt_press(&core, &port, BT_KEY_CENTRE);
    assert(bt_top(&core.stack)->screen == BT_MENU && memcmp(home, phone.panel, sizeof(home)));
    bt_press(&core, &port, BT_KEY_DOWN);
    assert(bt_top(&core.stack)->focus == 7);
    bt_press(&core, &port, BT_KEY_SOFT_RIGHT);
    assert(bt_top(&core.stack)->screen == BT_HOME && !memcmp(home, phone.panel, sizeof(home)));
    printf("Handheld host: port, panel, clock wrap, Home/Menu/Back OK. Core peak %zu bytes\n",
           core.arena.peak);
    bt_core_shutdown(&core);
    free(heap);
    return 0;
}
