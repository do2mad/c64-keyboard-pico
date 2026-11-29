// C64 Keyboard Pico – scans the keyboard matrix of the C64 Keyboard PCB (8 x 8 + RESTORE)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// The Pico 2 W sits on the CBM2 Keyboard PCB (carrier board) and replaces the Pro Micro and
// the PCF8575 module of the C64 Keyboard PCB. J1 of the carrier (pins 1..21 = GP0..GP20,
// pin 22 = key, not connected, pin 23 = GP21) is wired to the empty sockets of the PCF8575
// module (M1) and the Pro Micro (M2):
//
//   GP0..GP7   J1 1..8    COL0..COL7 = C64 PA0..PA7   M1 P10..P17   driven low one at a time
//   GP8..GP15  J1 9..16   ROW0..ROW7 = C64 PB0..PB7   M1 P00..P07   inputs (47k pull-ups RN1)
//   GP16       J1 17      RESTORE                     M2 D4         input (10k pull-up R15)
//
// The pull-ups on the PCB go to its 5.0 V (from the XL63070 module) - GP0..GP22 of the
// RP2350 are 5 V tolerant, so this is fine. The columns are never driven high (open
// drain like the CIA), only low or input. Rows, RESTORE: no internal pull-ups (the PCB
// has them), columns: internal pull-ups (the PCB has none on COL0..7).
//
// SHIFT LOCK works in hardware on the PCB (74HC123 + 74HC74, Q3 connects COL1 and ROW7 =
// left SHIFT) - the scan just sees the left SHIFT held.

#include "c64_scan.h"

#include <string.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define GP_COL0     0
#define GP_ROW0     8
#define GP_RESTORE  16
#define DEBOUNCE    3                           // equal scans
#define SETTLE_US   10                          // 47k pull-up: rows need a few us to rise again

static const uint32_t ROW_MASK = 0xFFu << GP_ROW0;

static kb_state_t raw, last_raw, stable;
static int same_count;

static const char *const names[64] = {
    "INST/DEL", "RETURN", "CRSR LR", "F7", "F1", "F3", "F5", "CRSR UD",
    "3", "W", "A", "4", "Z", "S", "E", "LSHIFT",
    "5", "R", "D", "6", "C", "F", "T", "X",
    "7", "Y", "G", "8", "B", "H", "U", "V",
    "9", "I", "J", "0", "M", "K", "O", "N",
    "+", "P", "L", "-", ".", ":", "@", ",",
    "POUND", "*", ";", "CLR/HOME", "RSHIFT", "=", "UP ARROW", "/",
    "1", "LEFT ARROW", "CTRL", "2", "SPACE", "C=", "Q", "RUN/STOP",
};

void c64_scan_init(void) {
    for (uint g = GP_COL0; g <= GP_RESTORE; g++) {
        gpio_init(g);
        gpio_set_dir(g, GPIO_IN);
        gpio_put(g, 0);                         // output value stays low (open drain)
        gpio_disable_pulls(g);
    }
    for (int c = 0; c < 8; c++) gpio_pull_up(GP_COL0 + c);
}

bool c64_scan(void) {
    memset(&raw, 0, sizeof(raw));
    for (int c = 0; c < 8; c++) {
        uint g = GP_COL0 + c;
        gpio_set_dir(g, GPIO_OUT);              // output low
        busy_wait_us(SETTLE_US);
        uint32_t in = ~gpio_get_all() & ROW_MASK;
        gpio_set_dir(g, GPIO_IN);
        raw.cols[c] = (uint8_t)(in >> GP_ROW0);
    }
    raw.restore = !gpio_get(GP_RESTORE);

    if (memcmp(&raw, &last_raw, sizeof(raw)) != 0) {
        last_raw = raw;
        same_count = 0;
        return false;
    }
    if (same_count < DEBOUNCE) same_count++;
    if (same_count != DEBOUNCE - 1) return false;
    if (memcmp(&raw, &stable, sizeof(raw)) == 0) return false;
    stable = raw;
    return true;
}

const kb_state_t *c64_keys(void) { return &stable; }

int c64_held_count(void) {
    int n = stable.restore ? 1 : 0;
    for (int c = 0; c < 8; c++) n += __builtin_popcount(stable.cols[c]);
    return n;
}

const char *c64_key_name(uint8_t code) { return code < 64 ? names[code] : "?"; }
