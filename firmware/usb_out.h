// C64 Keyboard Pico – USB keyboard output (PC, Mac, MiSTer)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_USB_OUT_H
#define C64KBP_USB_OUT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "kb.h"

enum { OUT_MISTER = 0, OUT_PC_DE, OUT_PC_US, OUT_MAC_DE, OUT_MAC_US, OUT_VICE, OUT_COUNT };

void usb_out_init(void);
/** New C64 key state; active = false sends "nothing pressed". Call every tick. */
void usb_out_update(const kb_state_t *s, bool active);
const char *usb_out_mode_name(void);
const char *usb_out_mode_short(uint8_t m);   // short name for the display, e.g. "PC DE"
uint8_t usb_out_mode(void);
void usb_out_set_mode(uint8_t m);            // OUT_..., stored in flash
/** Prev / Next as emulator keys: VICE Alt+8 / Alt+C, MiSTer F12 (menu). */
void usb_out_emu_key(bool next);
/** true: holding RESTORE 1.5 s / 3 s resets the emulator (VICE). */
bool usb_out_restore_resets(void);
bool usb_out_has_emu_keys(void);        // VICE / MiSTer: Prev / Next (+ RESTORE) send emulator keys
void usb_out_restore_combo(void);       // RESTORE + Prev / Next used: no F12 / reset on RESTORE release
/** Console commands "!u" (status) and "!u0".."!u5" (output mode). */
bool usb_out_command(const char *cmd, size_t len);

#endif
