// C64 Keyboard Pico – cable link to the Pico64 Keyboard (instead of Bluetooth)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_WIRE_H
#define C64KBP_WIRE_H

#include <stdbool.h>
#include "kb.h"

void wire_init(void);
/** Right at the start, after the 5 V are on: GP22 low for 20 ms (Shift Lock reset, see wire.c). */
void wire_reset_pulse(void);
void wire_reset_hold(uint32_t ms);   // test: GP22 low for ms
/** Call every 1 ms: checks the cable, sends the state when changed and every 100 ms. */
void wire_tick(const kb_state_t *s);
bool wire_connected(void);           // cable link in use (menu "Betrieb: Kabel")
bool wire_powered(void);             // powered by the cable (= menu "Betrieb: Kabel")

#endif
