// C64 Keyboard Pico – settings (config menu), stored in flash
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_SETTINGS_H
#define C64KBP_SETTINGS_H

#include <stdint.h>
#include <stdbool.h>

enum { BTN_LED = 0, BTN_EMU, BTN_COUNT };                     // what Prev / Next do
enum { ONOFF_OFF = 0, ONOFF_ON, ONOFF_AUTO, ONOFF_COUNT };    // AUTO = only with USB / cable power
enum { OLED_NONE = 0, OLED_091, OLED_096, OLED_130, OLED_COUNT };
enum { LINK_BT = 1, LINK_CABLE = 2, LINK_COUNT = 3 };              // menu "Betrieb" (0 = Bluetooth too)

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
    uint8_t link;               // LINK_CABLE = cable, otherwise Bluetooth (battery)
    uint8_t kernal_sel;         // KERNAL_SEL_MARK | current kernal (0..7) << 2 | list (0 = off, 1..3)
} settings_t;

extern settings_t cfg;

void settings_load(void);       // after the Bluetooth stack is up (uses its flash store)
void settings_save(void);
uint8_t settings_bright(void);  // 8..128
uint32_t settings_dim_ms(void); // 0 = never
uint32_t settings_sleep_min(void); // sleep mode after minutes, 0 = never

// Kernal switching via the Pico64 (RESTORE + Prev / Next), three name lists
#define KERNAL_NAME_LEN  12
#define KERNAL_SEL_MARK  0xA0       // bits 7..5: the byte is valid (older settings had 0 / 1 there), 8 kernals
#define KERNAL_SEL_MARK7 0xC0       // the same with 7 kernals (C64C 250469 switch: bank 0 = BASIC, 0.2.13)
uint8_t settings_kernal_list(void);          // 0 = off, 1..3
uint8_t settings_kernal_cur(void);           // 0..7 = kernal 1..8 (last chosen by this keyboard)
uint8_t settings_kernal_count(void);         // 8, or 7 with the C64C switch
void    settings_set_kernal(uint8_t list, uint8_t cur);
void    settings_set_kernal_count(uint8_t count);
const char *settings_kernal_name(uint8_t list, uint8_t k);   // list 1..3, k 0..7, "" = no name
void    settings_set_kernal_name(uint8_t list, uint8_t k, const char *name);
void    settings_save_kernal_names(uint8_t list);

// Profiles (0.2.15): one per coupled Pico64 (place 0..3) plus PROFILE_CABLE. A profile keeps what
// depends on the C64: kernal (list, 7 / 8, current), Prev/Next, LED strip on / effect / brightness.
// Everything else (display, sound, sleep, "Betrieb", kernal names) is the same for all.
#define PROFILES       5
#define PROFILE_CABLE  4
#define PROFILE_NAME_LEN 10
int  settings_profile_cur(void);             // -1 = none chosen yet
bool settings_profile_select(int p);         // true = switched (cfg now holds that profile)
bool settings_profile_known(int p);          // has its own settings
const char *settings_profile_name(int p);    // "" = no name
void settings_set_profile_name(int p, const char *name);
void settings_save_profile_name(int p);
void settings_profile_forget(int p);         // settings and name gone (the next use copies the current ones)

#endif
