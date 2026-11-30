// C64 Keyboard Pico – sleep mode on the battery
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_SLEEP_H
#define C64KBP_SLEEP_H

#include <stdbool.h>
#include <stdint.h>

/** First thing at start-up: 5 V on (EN of the XL63070 on GP27). */
void sleep_5v_on(void);
/** At start-up: true (once) if this start is the wake-up from the sleep mode. */
bool sleep_woke_up(void);
/** After a wake-up: how many false wake-ups (spikes, no key) were ignored before. */
uint32_t sleep_false_wakes(void);
/** Sleep now: display, LEDs, speaker and radio off, the Pico sleeps until a key is pressed,
 *  then it restarts (the wake-up key does not go to the C64). Does not return.
 *  dormant = deepest sleep (crystal stopped), otherwise light sleep (12 MHz, WFI). */
void sleep_now(bool dormant);

#endif
