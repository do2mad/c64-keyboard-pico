// C64 Keyboard Pico – settings (config menu), stored in flash
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// Stored with the BTstack TLV store (the flash sector BTstack uses on the Pico 2 W),
// like the USB output mode in usb_out.c.

#include "settings.h"

#include <stdio.h>
#include <string.h>
#include "btstack.h"
#include "btstack_tlv.h"

#define TLV_TAG         0x43364b50u     // 'C6KP'
#define SETTINGS_MAGIC  0xA2

settings_t cfg;

static void defaults(void) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.magic      = SETTINGS_MAGIC;
    cfg.btn_func   = BTN_LED;
    cfg.led_strip  = ONOFF_OFF;         // a LED strip on a battery makes no sense
    cfg.led_mode   = 1;
    cfg.led_bright = 2;                 // 32 like the original firmware
    cfg.led_count  = 23;
    cfg.sound      = 1;
    cfg.oled       = OLED_091;
    cfg.oled_dim   = 1;                 // 30 s
}

void settings_load(void) {
    defaults();
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    settings_t s;
    if (!tlv || tlv->get_tag(ctx, TLV_TAG, (uint8_t *)&s, sizeof(s)) != (int)sizeof(s)) return;
    if (s.magic != SETTINGS_MAGIC) return;
    if (s.btn_func >= BTN_COUNT || s.led_strip >= ONOFF_COUNT || s.led_mode < 1 || s.led_mode > LED_MODES ||
        s.led_bright > 4 || s.led_count < 1 || s.led_count > LED_COUNT_MAX || s.oled >= OLED_COUNT ||
        s.oled_dim >= DIM_COUNT || s.start_tune > 1 ||
        s.usb_kbd_off > 1 || s.sleep_sel > SLEEP_COUNT || s.sleep_tones_off > 1 ||
        s.link >= LINK_COUNT || s.gp22_reset > 1) return;
    cfg = s;
}

void settings_save(void) {
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (tlv) tlv->store_tag(ctx, TLV_TAG, (const uint8_t *)&cfg, sizeof(cfg));
    printf("settings saved\n");
}

uint8_t settings_bright(void) { return (uint8_t)(8u << cfg.led_bright); }

uint32_t settings_dim_ms(void) {
    static const uint32_t ms[DIM_COUNT] = { 10000, 30000, 45000, 60000, 90000, 120000, 180000, 300000, 0 };
    return ms[cfg.oled_dim];
}

uint32_t settings_sleep_min(void) {
    static const uint8_t min[SLEEP_COUNT] = { 5, 10, 20, 30, 0 };
    return cfg.sleep_sel ? min[cfg.sleep_sel - 1] : 10;
}
