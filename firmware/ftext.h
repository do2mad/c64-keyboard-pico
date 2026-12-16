// C64 Keyboard Pico – texts on the function keys (CTRL + F1..F8), recorded on the keyboard
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_FTEXT_H
#define C64KBP_FTEXT_H

#include <stdbool.h>
#include <stdint.h>
#include "kb.h"

#define FTEXT_SLOTS 8
#define FTEXT_MAX   500          // key presses per slot
#define FTEXT_SETS  3            // sets of 8 texts (0.2.16)
#define FTEXT_PLACES 5           // the set of profile 1..4 (coupled Pico64) and the cable
#define FTEXT_SET_NAME_LEN 10

void ftext_init(void);                              // reads the flash sector
uint16_t ftext_len(int slot);                       // slot 0..7 = CTRL + F1..F8
const char *ftext_slot_name(int slot);              // "F1".."F8"

/** Recording: from now on every key press is stored (the keys still go to the C64). */
void ftext_record_start(int slot);
int  ftext_recording(void);                         // slot being recorded, -1 = none
uint16_t ftext_record_count(void);
/** Called with every new debounced key state while recording. */
void ftext_record_keys(const kb_state_t *now, const kb_state_t *before);
/** End the recording and store it in flash (0 key presses = slot empty). Returns the count. */
int  ftext_record_stop(void);

/** CTRL + F-key (no C=), called every scan: short press (on release) = play, held FTEXT_HOLD_MS =
 *  record into this key; while recording a new CTRL + F-key ends the recording. *slot = the key. */
#define FTEXT_HOLD_MS 2000
typedef enum { FT_NONE, FT_PLAY, FT_RECORD, FT_STOP } ft_event_t;
ft_event_t ftext_combo(const kb_state_t *now, const kb_state_t *before, int *slot);
/** True while CTRL (without C=) is held or a CTRL + F-key is going on: the F-keys do not go out. */
bool ftext_fkeys_masked(const kb_state_t *s);

bool ftext_play(int slot);                          // false: empty or busy
bool ftext_busy(void);
void ftext_tick(kb_state_t *out);                   // every scan while busy: the keys to send

bool ftext_clear(int slot);                         // and store
/** Console: set a slot from text (macro.c characters, | = RETURN), and store. */
int  ftext_set_text(int slot, const char *text, bool append);   // text as ftext_print_text writes it
void ftext_print(int slot);                         // console: the slot as text
void ftext_print_text(int slot);                    // only the text (| = RETURN, {..} = other keys)
void ftext_print_set_text(int set, int slot);       // the same from any set (0..FTEXT_SETS-1)

/** Sets: every profile (place 0..FTEXT_PLACES-1) has its own set. */
int  ftext_set(void);                               // set in use, 0..FTEXT_SETS-1
bool ftext_use_place(int place);                    // the profile changed: load its set (true = another set)
bool ftext_select_set(int set);                     // for the profile in use, stored; false = busy
const char *ftext_set_name(int set);
void ftext_name_set(int set, const char *name);     // not stored yet:
bool ftext_save_names(void);

#endif
