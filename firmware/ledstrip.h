// C64 Keyboard Pico – WS2812B LED strip (J5 of the C64 Keyboard PCB)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_LEDSTRIP_H
#define C64KBP_LEDSTRIP_H

#include <stdbool.h>

void ledstrip_init(void);
/** Call every 1 ms. on = strip should light (setting and power source checked by the caller). */
void ledstrip_tick(bool on);
const char *ledstrip_mode_name(int mode);   // 1..LED_MODES

#endif
