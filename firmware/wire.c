// C64 Keyboard Pico – cable link to the Pico64 Keyboard (instead of Bluetooth)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// Cable (JST-XH 4-pin, 1:1) from J2 of the CBM2 Keyboard PCB (carrier) to J3 of the Pico64:
//   J2-1:  GP28 (pin 34, UART0 TX) -- R1 330 R --  J3-1  GP17 (UART0 RX)
//   J2-2:  GP22 (pin 29, detect)   --------------  J3-2  GND (plug pulls it low = cable in)
//   J2-3:  VSYS <- D2 1N5817 <--------------------  J3-3  VSYS (5 V of the C64 behind its diode)
//   J2-4:  GND                     --------------  J3-4  GND
//
// Frame, 115200 baud 8N1 (about 1 ms), sent on every change and every 100 ms (keep-alive, the
// Pico64 releases the keys after 300 ms without a frame):
//   0xC6 0x4B  flags  col0..col7  check      flags bit 3 = RESTORE
//   check = XOR of flags and col0..col7, XOR 0x5A
//
// Is the cable there? (menu "Verbindung": Auto / Bluetooth / Kabel)
//   - detect line GP22 low (J2-2 is GND in the Pico64) - only while GP22 is the detect line,
//   - or the supply: the cable feeds VSYS through D2 with about 4.4 V (C64 5 V - diode in the
//     Pico64 - D2), the battery through D1 with at most about 3.95 V (4.2 V - diode). VSYS above
//     4.15 V without USB = cable power, below 4.05 V again battery (hysteresis).
//     Measured every 500 ms, two equal results needed. With USB on as well the cable cannot be
//     seen this way - then choose "Kabel" in the menu.
//
// GP22 as Shift Lock reset (menu "GP22": since 0.2.9, wire GP22 to M2 pin 11 = !C64RES and cut
// it from J2-2): right at the start (wire_reset_pulse(), before the settings are loaded - they
// need the Bluetooth store, about 1 s later) GP22 pulls !C64RES low for 20 ms. This clears the
// Shift Lock flip-flop (74HC74 CLR) even if the reset of the TL7705 was too short (its C7 still
// charged after a short off / on). The pulse is always sent: with GP22 still on J2-2 it does no
// harm (that line is open or GND in the Pico64). Open drain: only low or input, never high.

#include "wire.h"

#include <string.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"
#include "battery.h"
#include "settings.h"

#define WIRE_UART     uart0
#define PIN_TX        28
#define PIN_DETECT    22
#define BAUD          115200
#define KEEPALIVE_MS  100
#define DETECT_MS     50       // detect line must be stable this long
#define POWER_EVERY_MS 500
#define CABLE_VSYS_ON  4.15f
#define CABLE_VSYS_OFF 4.05f
#define RESET_MS      20

static bool connected, pin_plugged, powered;
static kb_state_t last;
static absolute_time_t next_send, power_at;
static uint32_t detect_count;
static int power_count;
static float last_vsys;
static bool gp22_reset;          // GP22 is the reset line, not the detect line

void wire_reset_pulse(void) {
    gpio_init(PIN_DETECT);
    gpio_disable_pulls(PIN_DETECT);
    gpio_put(PIN_DETECT, 0);
    gpio_set_dir(PIN_DETECT, GPIO_OUT);
    sleep_ms(RESET_MS);
    gpio_set_dir(PIN_DETECT, GPIO_IN);
}

void wire_init(void) {
    gpio_init(PIN_DETECT);
    gpio_set_dir(PIN_DETECT, GPIO_IN);
    gpio_pull_up(PIN_DETECT);
    uart_init(WIRE_UART, BAUD);
    gpio_set_function(PIN_TX, GPIO_FUNC_UART);
}

void wire_apply_settings(bool start) {
    bool r = cfg.gp22_reset != 0;
    if (r) {
        gpio_disable_pulls(PIN_DETECT);           // !C64RES has its 10k pull-up to 5 V
        if (!start && !gp22_reset) {              // just switched in the menu: one pulse to try
            wire_reset_pulse();
            printf("GP22: Shift Lock reset pulse (!C64RES)\n");
        }
        pin_plugged = false;
    } else {
        gpio_pull_up(PIN_DETECT);
    }
    gp22_reset = r;
}

static void send(const kb_state_t *s) {
    uint8_t f[12];
    f[0] = 0xC6;
    f[1] = 0x4B;
    f[2] = s->restore ? 0x08 : 0x00;
    memcpy(&f[3], s->cols, 8);
    uint8_t x = 0x5A;
    for (int i = 2; i < 11; i++) x ^= f[i];
    f[11] = x;
    if (uart_is_writable(WIRE_UART)) uart_write_blocking(WIRE_UART, f, sizeof(f));   // FIFO: 32 bytes
}

void wire_tick(const kb_state_t *s) {
    // detect line (only while GP22 is not the reset line)
    if (!gp22_reset) {
        bool plugged = !gpio_get(PIN_DETECT);
        if (plugged != pin_plugged) {
            if (++detect_count >= DETECT_MS) { pin_plugged = plugged; detect_count = 0; }
        } else {
            detect_count = 0;
        }
    }
    // supply: cable power = VSYS above the battery range, no USB
    if (time_reached(power_at)) {
        power_at = make_timeout_time_ms(POWER_EVERY_MS);
        bool usb;
        last_vsys = battery_vsys(&usb);
        bool p = !usb && last_vsys > (powered ? CABLE_VSYS_OFF : CABLE_VSYS_ON);
        if (p != powered) {
            if (++power_count >= 2) { powered = p; power_count = 0; }
        } else {
            power_count = 0;
        }
    }
    switch (cfg.link) {
    case LINK_BT:    connected = false; break;
    case LINK_CABLE: connected = true;  break;
    default:         connected = pin_plugged || powered; break;
    }
    if (!connected) return;
    if (memcmp(s, &last, sizeof(last)) != 0 || time_reached(next_send)) {
        last = *s;
        send(s);
        next_send = make_timeout_time_ms(KEEPALIVE_MS);
    }
}

bool wire_connected(void) { return connected; }
bool wire_powered(void) { return pin_plugged || powered; }
float wire_last_vsys(void) { return last_vsys; }
