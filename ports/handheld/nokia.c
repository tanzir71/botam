/* SPDX-License-Identifier: Apache-2.0 */
#include "nokia.h"
#include "bt_port_template.h"
#include "syscode.h"
#include <stdlib.h>
#include <string.h>

#ifndef BT_HOST_TEST
/* The driver reads the map before sys_init probes the LCD. Select the SPI
 * protocol and, on the flip, the display pins before that first probe. */
void __real_scan_firmware(intptr_t address);
void __wrap_scan_firmware(intptr_t address) {
    sys_data.spi_mode = BT_SPI_MODE;
#ifdef BT_FLIP
    /* Pinned UMS9117 entry.c encodes --gpio_data -0x28,0x5f this way.
     * The driver requires the phone's own GPIO table in the pin map. */
    extern uint16_t gpio_data[];
    gpio_data[0] = 0x28;
    gpio_data[1] = (1u << 15) | 0x5f;
    gpio_data[2] = UINT16_MAX;
    sys_data.gpio_init = 1;
#endif
    __real_scan_firmware(address);
}
#endif

/* FPDoom calls these two hooks before main. Use its detected matrix and
 * logical key names; there are no hard-coded matrix positions. */
void lcd_appinit(void) {
    sys_data.display.w2 = sys_data.display.w1;
    sys_data.display.h2 = sys_data.display.h1;
    if (sys_data.lcd_id == BT_LCD_ID) {
        memset(sys_data.bl_extra, BT_BL_RGB, 3);
        sys_data.bl_extra[3] = BT_BL_WHITE;
    }
}

#define BT_CODE(number, name) BT_FP_##name = number,
enum { KEYPAD_ENUM(BT_CODE) };
#undef BT_CODE

void keytrn_init(void) {
    static const bt_key keys[64] = {
        [BT_FP_CENTER] = BT_KEY_CENTRE, [BT_FP_UP] = BT_KEY_UP, [BT_FP_DOWN] = BT_KEY_DOWN,
        [BT_FP_LEFT] = BT_KEY_LEFT, [BT_FP_RIGHT] = BT_KEY_RIGHT,
        [BT_FP_LSOFT] = BT_KEY_SOFT_LEFT, [BT_FP_RSOFT] = BT_KEY_SOFT_RIGHT,
        [BT_FP_DIAL] = BT_KEY_CALL, [BT_FP_STAR] = BT_KEY_STAR, [BT_FP_HASH] = BT_KEY_HASH,
        [BT_FP_VOLUP] = BT_KEY_VOL_UP, [BT_FP_VOLDOWN] = BT_KEY_VOL_DOWN,
        [BT_FP_CAMERA] = BT_KEY_CAMERA
    };
    uint8_t map[64];
    sys_getkeymap(map);
    for (int i = 0; i < 64; ++i) {
        unsigned code = map[i];
        bt_key key = code < 64 ? keys[code] : 0;
        if (code >= BT_FP_0 && code <= BT_FP_9) key = BT_KEY_0 + code - BT_FP_0;
        sys_data.keytrn[0][i] = key;
        sys_data.keytrn[1][i] = key;
    }
}

static uint64_t bt_now(void *ctx) {
    bt_handheld *phone = ctx;
    uint32_t now = sys_timer_ms();
    phone->clock += (uint32_t)(now - phone->last);
    phone->last = now;
    return phone->clock;
}

static int bt_panel_flush(void *ctx, int x, int y, int w, int h, const uint16_t *px, int stride) {
    bt_handheld *phone = ctx;
    if (!px || x < 0 || y < 0 || w <= 0 || h <= 0 || stride < w ||
        x > BT_PANEL_W-w || y > BT_PANEL_H-h) return BT_E_INVALID;
    for (int i = 0; i < h; ++i)
        memcpy(phone->panel + (y+i)*BT_PANEL_W+x, px+(size_t)i*stride, w*sizeof(*px));
    sys_start_refresh();
    sys_wait_refresh();
    return BT_OK;
}

static int bt_brightness(void *ctx, uint8_t percent) {
    (void)ctx;
    if (percent > 100) return BT_E_INVALID;
    sys_brightness(percent);
    return BT_OK;
}

int bt_handheld_init(bt_handheld *phone, bt_port *port) {
    if (!phone || !port || sys_data.lcd_id != BT_LCD_ID ||
        sys_data.display.w2 != BT_PANEL_W ||
        sys_data.display.h2 != BT_PANEL_H || !sys_data.keymap_addr) return BT_E_UNSUPPORTED;
    int centre = 0, back = 0;
    for (int i = 0; i < 64; ++i) {
        centre |= sys_data.keytrn[0][i] == BT_KEY_CENTRE;
        back |= sys_data.keytrn[0][i] == BT_KEY_SOFT_RIGHT;
    }
    if (!centre || !back) return BT_E_UNSUPPORTED;
    memset(phone, 0, sizeof(*phone));
    phone->last = sys_timer_ms();
    bt_port_template_init(port, phone);
    port->device = (bt_device){
        .id = BT_BOARD_ID, .width = BT_PANEL_W, .height = BT_PANEL_H,
        .ppi = BT_LCD_PPI, .core_heap_bytes = 4u << 20
    };
    port->sys.now_ms = bt_now;
    port->display = (bt_display){bt_panel_flush, bt_brightness};
    sys_framebuffer(phone->panel);
    sys_start();
    return BT_OK;
}

uint32_t bt_handheld_step(bt_core *core, const bt_port *port) {
    for (int i = 0; i < 16; ++i) {
        int key = 0;
        int type = sys_event(&key);
        if (type != EVENT_KEYDOWN && type != EVENT_KEYUP) break;
        if (!key) continue;
        bt_event event = {
            .type = BT_EV_KEY, .at_ms = bt_now(port->ctx),
            .u.key = {(bt_key)key, type == EVENT_KEYDOWN ? BT_KEY_ACTION_DOWN : BT_KEY_ACTION_UP}
        };
        bt_core_post(core, &event);
    }
    return bt_core_step(core);
}

#ifndef BT_HOST_TEST
/* libm uses newlib's errno accessor. In this single-threaded runtime a single
 * slot suffices. Linking newlib's reentrancy state also imports its stdio,
 * which has an incompatible FILE layout with the USB runtime. */
int *__errno(void) {
    static int value;
    return &value;
}

/* Limit the entire startup/runtime allocator, including the arena and LCD
 * buffer. The linker supplies the same limit inspected by the build. */
extern char __bt_heap_limit[];
void __real__malloc_init(void *addr, size_t bytes);
void __wrap__malloc_init(void *addr, size_t bytes) {
    size_t cap = (size_t)__bt_heap_limit;
    __real__malloc_init(addr, bytes < cap ? bytes : cap);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    bt_port port;
    size_t core_size = (bt_core_size()+31u) & ~(size_t)31;
    unsigned char *raw = malloc(31 + sizeof(bt_handheld) + core_size + BT_ARENA_BYTES);
    if (!raw) return 1;
    bt_handheld *phone = (void *)(((uintptr_t)raw+31u) & ~(uintptr_t)31);
    bt_core *core = (void *)(phone+1);
    void *heap = (unsigned char *)core+core_size;
    if (bt_handheld_init(phone, &port) != BT_OK ||
        bt_core_init(core, &port, heap, BT_ARENA_BYTES) != BT_OK) {
        free(raw);
        return 1;
    }
    for (;;) {
        uint32_t wait = bt_handheld_step(core, &port);
        if (wait) sys_wait_ms(wait > 5 ? 5 : wait);
    }
}
#endif
