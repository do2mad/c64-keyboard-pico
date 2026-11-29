// C64 Keyboard Pico – Pico 2 W firmware for the C64 Keyboard PCB by Sven Petersen
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// The Pico 2 W on a CBM2 Keyboard PCB (carrier with charger and cable socket) replaces the
// Pro Micro and the PCF8575 module of the C64 Keyboard PCB
// (https://github.com/svenpetersen1965/C64-Keyboard, standard version). It scans the
// keyboard (c64_scan.c) and sends the keys
//   - via Bluetooth LE to a Pico64 Keyboard in the C64 (or a BT-64 / Blue-64) (ble_link.c),
//   - via a cable (J2 of the carrier) to the Pico64 Keyboard instead of Bluetooth (wire.c; Bluetooth is
//     off while the cable is plugged in, the cable also powers the keyboard),
//   - via USB as a keyboard (MiSTer, PC, Mac, VICE), when a computer is connected and no
//     link to a C64 is up (usb_out.c).
// The extras of the PCB stay usable: Prev / Next keys, speaker, LED strip,
// OLED display with a config menu (ui.c).
//
// USB serial console (115200): key log and commands
//   d     key log on/off           !s   status
//   !r    Bluetooth: disconnect and search again
//   !u    USB keyboard output, !u0..!u5 choose it (see usb_out.c)
//   !v    supply voltage
//
// CTRL + C= + F1 types firmware version and supply voltage, e.g. "c64kbp v0.2.0 akku 3.92v 80%".
//
// Coupling: the keyboard only talks to ONE Pico64 (see ble_link.c). Hold C= + CTRL while
// switching on (or menu "Bluetooth: neu koppeln"): the coupled Pico64 is forgotten, the keyboard
// searches for one close by (10..40 cm; Pico LED flashes fast, the display says so). When
// coupled it types e.g. "gekoppelt 3f2a c64kbp v0.2.0 akku 3.92v 80%" on that C64.
//
// Everything runs in the BTstack run loop on core 0 (1 ms timer); between timers the CPU sleeps.
// Base: the C64 keyboard variant of the CBM2 Keyboard firmware (same author).

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/clocks.h"
#include "btstack.h"

#include "kb.h"
#include "c64_scan.h"
#include "macro.h"
#include "ble_link.h"
#include "usb_kbd.h"
#include "usb_out.h"
#include "battery.h"
#include "wire.h"
#include "settings.h"
#include "ui.h"

#define PRODUCT     "C64 Keyboard Pico"
#define FW_VERSION  "0.2.7"
#define INFO_PREFIX "c64kbp v"

// The timer runs every 1 ms. The keyboard is scanned every 1 ms with the cable to the
// Pico64 or a computer on USB (fast, e.g. for games); otherwise (battery, Bluetooth)
// every ACTIVE_MS while keys are used and every IDLE_MS after IDLE_AFTER_MS without keys.
// Debouncing needs 3 equal scans.
#define TICK_MS       1
#define FAST_SCAN_MS  1
#define ACTIVE_MS     4
#define IDLE_MS       10
#define IDLE_AFTER_MS 3000

static btstack_timer_source_t tick, led_timer;
static bool key_log = true;
static char line[32];
static size_t line_len;
static bool started;

static void log_keys(const kb_state_t *s) {
    printf("%8lu ms  ", (unsigned long)to_ms_since_boot(get_absolute_time()));
    int n = 0;
    for (int c = 0; c < 8; c++)
        for (int r = 0; r < 8; r++)
            if (s->cols[c] & (1u << r)) printf("%s%s", n++ ? " + " : "", c64_key_name((uint8_t)(c * 8 + r)));
    if (s->restore) printf("%sRESTORE", n++ ? " + " : "");
    if (n == 0) printf("(none)");
    printf("  -> C64 ");
    for (int i = 0; i < 8; i++) printf("%02x", s->cols[i]);
    printf("\n");
}

// typed with CTRL + C= + F1, e.g. "c64kbp v0.1.0 akku 3.92v 80%"
static const char *info_text(void) {
    static char buf[48];
    snprintf(buf, sizeof(buf), INFO_PREFIX FW_VERSION " %s", battery_text(wire_connected()));
    return buf;
}

static void status(void) {
    printf(PRODUCT " v" FW_VERSION " (%lu MHz)\n", (unsigned long)(clock_get_hz(clk_sys) / 1000000));
    printf("cable to the Pico64: %s\n", wire_connected() ? "plugged in" : "no");
    ble_link_status();
    printf("USB: %s, output %s%s\n", usb_kbd_mounted() ? "connected" : "not connected",
           usb_out_mode_name(), (ble_link_ready() || wire_connected()) ? " (paused while the C64 link is up)" : "");
    printf("supply: %s\n", battery_text(wire_connected()));
    printf("key log %s\n", key_log ? "on" : "off");
}

static void console(void) {
    int c;
    while ((c = getchar_timeout_us(0)) != PICO_ERROR_TIMEOUT) {
        if (c == '\r' || c == '\n') {
            if (line_len == 0) continue;
            line[line_len] = 0;
            for (size_t i = 0; i < line_len; i++) line[i] = (char)tolower((unsigned char)line[i]);
            if (!strcmp(line, "d"))       { key_log = !key_log; printf("key log %s\n", key_log ? "on" : "off"); }
            else if (!strcmp(line, "!s")) status();
            else if (!strcmp(line, "!r")) ble_link_reconnect();
            else if (!strcmp(line, "!v")) printf("supply: %s\n", battery_text(wire_connected()));
            else if (!usb_out_command(line, line_len))
                printf("commands: d (key log), !s (status), !r (Bluetooth search again), !v (voltage), !u / !u0..!u5 (USB output)\n");
            line_len = 0;
        } else if ((c == 8 || c == 127) && line_len > 0) {
            line_len--;
        } else if (c >= 32 && c < 127 && line_len < sizeof(line) - 1) {
            line[line_len++] = (char)c;
        }
    }
}

static void tick_body(void) {
    static unsigned n;
    static kb_state_t last_out;
    static bool was_wire;
    static absolute_time_t active_until;
    static bool was_usb, was_ble;

    if (!started) {                          // settings need the flash store of BTstack
        settings_load();
        usb_out_init();
        ui_init(FW_VERSION);
        started = true;
    }

    usb_kbd_task();
    wire_tick(&last_out);
    bool wire = wire_connected();
    if (wire != was_wire) {
        printf(wire ? "cable to the Pico64 plugged in\n" : "cable to the Pico64 unplugged\n");
        ble_link_enable(!wire);
        was_wire = wire;
    }
    bool usb = usb_kbd_mounted();
    bool ble = ble_link_ready() || wire;      // a link to the C64 is up
    if (usb != was_usb || (usb && ble != was_ble)) {
        if (!usb)     printf("USB: no computer\n");
        else if (ble) printf("USB: computer connected - keyboard paused while the C64 link (Bluetooth / cable) is up\n");
        else if (cfg.usb_kbd_off) printf("USB: computer connected - USB keyboard switched off in the menu (console only)\n");
        else          printf("USB: computer connected - USB keyboard active (%s)\n", usb_out_mode_name());
        was_usb = usb;
        was_ble = ble;
    }

    // display, Prev / Next, speaker, LEDs: every 1 ms with the last debounced keys
    bool hold = ui_tick(c64_keys());

    uint32_t period = (usb || wire) ? FAST_SCAN_MS : (time_reached(active_until) ? IDLE_MS : ACTIVE_MS);
    if (++n >= period) {
        n = 0;
        bool changed = c64_scan();
        if (changed || c64_held_count() > 0 || macro_busy())
            active_until = make_timeout_time_ms(IDLE_AFTER_MS);
        kb_state_t s = *c64_keys();
        if (changed && !hold) {
            // CTRL + C= + F1 (F1 newly pressed): type version and supply voltage
            static bool prev_f1;
            bool f1 = kb_held(&s, C_F1);
            if (f1 && !prev_f1 && kb_held(&s, C_CTRL) && kb_held(&s, C_CMDR) &&
                macro_start(info_text()) && key_log) printf("macro: info\n");
            prev_f1 = f1;
        }
        // newly coupled: type "gekoppelt <address> <version> <supply>" on that C64 (after 0.8 s)
        static bool coupled_msg;
        static absolute_time_t coupled_at;
        if (ble_link_take_coupled()) { coupled_msg = true; coupled_at = make_timeout_time_ms(800); ui_coupled(); }
        if (coupled_msg && time_reached(coupled_at) && ble_link_ready() && !macro_busy() && !hold) {
            static char msg[96];             // macro_start() types at most 47 characters
            snprintf(msg, sizeof(msg), "gekoppelt %s %s", ble_link_partner_short(), info_text());
            if (macro_start(msg)) { coupled_msg = false; if (key_log) printf("macro: %s\n", msg); }
        }
        if (macro_busy()) macro_tick(&s);
        if (changed && key_log && !macro_busy()) log_keys(&s);
        if (hold) memset(&s, 0, sizeof(s));   // menu open: nothing goes out
        if (memcmp(&s, &last_out, sizeof(s)) != 0) {
            last_out = s;
            ble_link_send(&s);
        }
        ble_link_tick();
        usb_out_update(&s, usb && !ble && !cfg.usb_kbd_off);   // menu "USB-Tastatur: Aus" = console only
        console();
    }
}

// Pico LED (short flashes to save power): searching / no link = flash every second,
// connected to the C64 (Bluetooth or cable) = flash every 4 seconds
static uint32_t led_step(void) {
    static bool on;
    on = !on;
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
    if (ble_link_pairing()) return on ? 60 : 140;          // coupling: fast flashing
    return on ? 60 : ((ble_link_ready() || wire_connected()) ? 4000 : 940);
}

static void on_tick(btstack_timer_source_t *ts) {
    tick_body();
    btstack_run_loop_set_timer(ts, TICK_MS);
    btstack_run_loop_add_timer(ts);
}

static void led_tick(btstack_timer_source_t *ts) {
    btstack_run_loop_set_timer(ts, led_step());
    btstack_run_loop_add_timer(ts);
}

// C= + CTRL held while switching on: forget the coupled Pico64 (ble_link.c)
static bool startup_pair_keys(void) {
    for (int i = 0; i < 20; i++) { c64_scan(); sleep_ms(2); }   // a few scans for the debouncing
    const kb_state_t *s = c64_keys();
    return kb_held(s, C_CMDR) && kb_held(s, C_CTRL);
}

int main(void) {
    c64_scan_init();
    wire_init();
    bool pair_new = startup_pair_keys();

    // Wireless chip and Bluetooth first: loading their firmware blocks for a while.
    // USB is switched on afterwards, right before the run loop serves it - otherwise
    // the computer tries to set us up while nobody answers and gives up.
    if (cyw43_arch_init()) return -1;

    ble_link_init(pair_new);

    tick.process = &on_tick;
    btstack_run_loop_set_timer(&tick, TICK_MS);
    btstack_run_loop_add_timer(&tick);
    led_timer.process = &led_tick;
    btstack_run_loop_set_timer(&led_timer, 400);
    btstack_run_loop_add_timer(&led_timer);

    hci_power_control(HCI_POWER_ON);

    usb_kbd_init();              // own USB descriptors: console + keyboard
    stdio_init_all();
    printf(PRODUCT " v" FW_VERSION " starting\n");

    btstack_run_loop_execute();  // does not return
    return 0;
}
