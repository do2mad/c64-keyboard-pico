// C64 Keyboard Pico – display, Prev / Next keys and the config menu
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_UI_H
#define C64KBP_UI_H

#include <stdbool.h>
#include "kb.h"

void ui_init(const char *version, bool quiet);   // after settings_load(); quiet = no start-up tune
/** Message on the display (display on), shown for a few seconds. */
void ui_message(const char *a, const char *b);
/** Battery voltage in volts, 0 when powered by USB or the cable (measured every few s). */
float ui_battery_v(void);
/** Like ui_battery_v(), but also with the menu "Verbindung: Kabel" (only 0 with USB) - battery empty check. */
float ui_battery_raw_v(void);
/** Every 1 ms with the debounced keyboard state. Returns true while the keys must not go
 *  to the C64 / computer - since v0.2.6 never (the menu is worked with Prev / Next only). */
bool ui_tick(const kb_state_t *keys);
bool ui_menu_open(void);
/** RESTORE + Prev / Next chose a kernal: returns 0..7 once (main sends RESTORE + digit), else -1. */
int ui_take_kernal(void);
/** RESTORE + Next / Prev with the kernal keys off (C64 Ultimate): key code C_M / C_F once, else -1. */
int ui_take_c64u_key(void);
/** RESTORE as it goes out (held back while the kernal keys may follow, see ui.c). */
bool ui_restore_out(void);
/** RESTORE is held back: the digits 1..8 do not go out either (RESTORE + digit = kernal). */
bool ui_digits_held_back(void);
/** A short RESTORE is due (RESTORE released before the hold-back time, no Prev / Next). */
bool ui_take_restore_tap(void);
/** C= held 1.5 s (PS_READY: shown), then + / - (PS_NEXT / PS_PREV: switch the Pico64), see pswitch.c. */
void ui_pswitch(int ev);
void ui_wake(void);                     // key activity: display on again
void ui_coupled(void);                  // a Pico64 was just coupled: message on the display
/** Supply as text for the display, e.g. "Akku 3.92V 80%". */
const char *ui_supply_text(void);
/** F-key texts: recording started (tone, display) / stored / CTRL + F-key without a text. */
void ui_ftext_recording(void);
void ui_ftext_set_changed(void);                  // console chose another F-key set: show it
void ui_ftext_stored(int slot, int count);
void ui_ftext_empty(int slot);

/** Web console: "!?" lines (#set / #opt / #kname), "!=<key> <value>" (0 ok, -1 unknown key, -2 out of
 *  range), "!=kname <list> <k> <name>". */
void ui_web_dump(void);
int  ui_web_set(const char *key, int value);
bool ui_web_kname(uint8_t list, uint8_t k, const char *name);

#endif
