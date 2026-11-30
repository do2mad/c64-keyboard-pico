// C64 Keyboard Pico – settings (config menu), stored in flash
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_SETTINGS_H
#define C64KBP_SETTINGS_H

#include <stdint.h>

enum { BTN_LED = 0, BTN_EMU, BTN_COUNT };                     // what Prev / Next do
enum { ONOFF_OFF = 0, ONOFF_ON, ONOFF_AUTO, ONOFF_COUNT };    // AUTO = only with USB / cable power
enum { OLED_NONE = 0, OLED_091, OLED_096, OLED_130, OLED_COUNT };
enum { LINK_AUTO = 0, LINK_BT, LINK_CABLE, LINK_COUNT };          // menu "Verbindung"

#define LED_MODES      9        // 1..9 (see ledstrip.c)
#define LED_COUNT_MAX  60
#define DIM_COUNT      9        // display off after 10 s, 30 s, 45 s, 1, 1.5, 2, 3, 5 min, never
#define SLEEP_COUNT    5        // sleep mode after 5, 10, 20, 30 min, never

typedef struct {
    uint8_t magic;              // SETTINGS_MAGIC
    uint8_t btn_func;           // BTN_...
    uint8_t led_strip;          // ONOFF_...
    uint8_t led_mode;           // 1..LED_MODES
    uint8_t led_bright;         // 0..4 -> 8, 16, 32, 64, 128
    uint8_t led_count;          // 1..LED_COUNT_MAX
    uint8_t sound;              // 0 off, 1 on
    uint8_t oled;               // OLED_...
    uint8_t oled_flip;          // 0 / 1 (turned 180 degrees)
    uint8_t oled_dim;           // 0..DIM_COUNT-1
    uint8_t start_tune;         // 0 jingle (like the original firmware), 1 short chime
    uint8_t usb_kbd_off;        // 0 = USB keyboard on (default), 1 = only the USB console
    uint8_t sleep_sel;          // sleep mode: 1..SLEEP_COUNT (5, 10, 20, 30 min, never), 0 = default 10 min
    uint8_t sleep_tones_off;    // 0 = warning, sleep and wake-up tones on (default), 1 = off
    uint8_t link;               // LINK_... (0 = auto: detect line or cable power)
    uint8_t gp22_reset;         // 0 = GP22 cable detect (default), 1 = GP22 Shift Lock reset (!C64RES)
} settings_t;

extern settings_t cfg;

void settings_load(void);       // after the Bluetooth stack is up (uses its flash store)
void settings_save(void);
uint8_t settings_bright(void);  // 8..128
uint32_t settings_dim_ms(void); // 0 = never
uint32_t settings_sleep_min(void); // sleep mode after minutes, 0 = never

#endif
