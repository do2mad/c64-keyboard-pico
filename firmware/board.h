// C64 Keyboard Pico – the extras of the C64 Keyboard PCB: Prev / Next keys, speaker
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_BOARD_H
#define C64KBP_BOARD_H

#include <stdint.h>
#include <stdbool.h>

void board_init(void);
void board_tick(void);                  // every 1 ms: keys, tones
bool board_prev(void);                  // debounced: key held
bool board_next(void);

/** Queue a tone (freq 0 = pause). Ignored when the sound is switched off. */
void board_tone(uint16_t freq, uint16_t ms);
void board_beep_ok(void);               // short signals
void board_beep_error(void);
void board_start_sound(void);
/** Play a tone at once and wait (also when the sound is switched off) - for the sleep warning. */
void board_tone_now(uint16_t freq, uint16_t ms);
/** Queue a tone even when the sound is switched off (warnings). */
void board_tone_always(uint16_t freq, uint16_t ms);

#endif
