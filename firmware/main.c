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
//   !c    couple one more Pico64, !cn / !cp next / previous coupled Pico64, !cf1..!cf5 forget profile
//   (5 = cable); !=pname <1..5> <name> names a profile (0.2.15)
// Menu "Betrieb": Akku (Bluetooth) or Kabel (cable to the Pico64, J2-2 goes to M2 pin 11 = Shift
// Lock reset, see wire.c).
//   !z    sleep now (dormant), !zl light sleep (for measuring), !zt<min> sleep time 1..60 (test)
//
// Sleep mode (on the battery only - not with USB or the cable): after 5 / 10 / 20 / 30 min
// without keys (menu "Ruhemodus", default 10) the speaker beeps 1 min and 30 s before (also with
// the sound switched off; menu "Ruhemodus-Toene" switches the warning, sleep and wake-up tones
// off on purpose) and the display says so; any key cancels. Then display, radio and Pico go to sleep (2..4 mA expected instead of
// ~55 mA), any key wakes it up (restart, Bluetooth is back after 1..2 s). The battery: below
// 3.40 V a warning, below 3.30 V for 10 s it goes to sleep at once (the charger module's DW01
// would cut off only at about 2.4 V). CTRL + C= + F7 = sleep now.
//
// CTRL + C= + F1 types firmware version and supply voltage, e.g. "c64kbp v0.2.0 akku 3.92v 80%".
//
// F-key texts (ftext.c, 0.2.13): CTRL + F1..F8 (short) types the text stored for that key. Recorded on
// the keyboard: CTRL + F-key held 2 s (or menu "F-Texte", choose the key with Prev, RETURN) - then type
// as usual (it goes to the C64 too), CTRL + an F-key ends it. While CTRL (without C=) is held, the
// F-keys do not go out. (test1..6: C= + F-key - now CTRL like the Pico64 macros.)
//   !m       list             !m<1..8>          show one        !m<1..8> <text>   set (| = RETURN)
//   !m<n>-   empty            !mr<n>            record          !mp<n>            play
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
#include <stdlib.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/clocks.h"
#include "btstack.h"

#include "kb.h"
#include "c64_scan.h"
#include "macro.h"
#include "ftext.h"
#include "ble_link.h"
#include "usb_kbd.h"
#include "usb_out.h"
#include "battery.h"
#include "wire.h"
#include "settings.h"
#include "ui.h"
#include "pswitch.h"
#include "sleep.h"
#include "board.h"

#define PRODUCT     "C64 Keyboard Pico"
#define FW_VERSION  "0.2.16-test2"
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

#define BAT_WARN_V    3.40f
#define BAT_EMPTY_V   3.30f
static uint32_t sleep_min_test;      // !zt<min>: test override (not stored), 0 = menu setting
static absolute_time_t last_use;    // last key, Prev / Next, menu
static int  sleep_req = -1;          // -1 none, 0 light, 1 dormant: keys released first, then sleep
static absolute_time_t sleep_at;
static bool woke;
// Shift Lock check after the start: the reset pulse in main() is not always enough (Martin,
// 0.2.9: with the cable, after the C64 was off for a longer time, Shift Lock was sometimes set -
// the 5 V side then comes up slowly with the C64's supply). For SL_CHECK_MS after the start a
// held left SHIFT (= the Shift Lock flip-flop, Q3 parallel to the key) gets another reset pulse.
#define SL_CHECK_MS   5000
#define SL_PULSES_MAX 5
static absolute_time_t sl_until, sl_next;

// Start log (0.2.12): what happened at power-on, kept in RAM - "!l" prints it later (the USB
// console connects only after the start, and on USB power the start is different anyway).
#include <stdarg.h>
static char startlog[768];
static size_t startlog_len;
static void slog(const char *fmt, ...) {
    if (startlog_len >= sizeof(startlog) - 64) return;
    startlog_len += (size_t)snprintf(startlog + startlog_len, sizeof(startlog) - startlog_len, "%6lu ms  ",
                                     (unsigned long)to_ms_since_boot(get_absolute_time()));
    va_list ap;
    va_start(ap, fmt);
    startlog_len += (size_t)vsnprintf(startlog + startlog_len, sizeof(startlog) - startlog_len, fmt, ap);
    va_end(ap);
    if (startlog_len < sizeof(startlog) - 1) startlog[startlog_len++] = '\n';
    startlog[startlog_len] = 0;
}
static uint32_t sl_pulses;

static btstack_timer_source_t tick, led_timer;
static bool key_log = true;
static char line[160];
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
    static char buf[56];
    snprintf(buf, sizeof(buf), INFO_PREFIX FW_VERSION " %s\n", battery_text(wire_powered()));   // \n: SHIFT + RETURN
    return buf;
}

static uint32_t sleep_minutes(void) { return sleep_min_test ? sleep_min_test : settings_sleep_min(); }

static void status(void) {
    printf(PRODUCT " v" FW_VERSION " (%lu MHz)\n", (unsigned long)(clock_get_hz(clk_sys) / 1000000));
    printf("cable to the Pico64: %s (menu Betrieb: %s)\n", wire_connected() ? "in use" : "no",
           cfg.link == LINK_CABLE ? "Kabel" : "Akku / Bluetooth");
    ble_link_status();
    printf("USB: %s, output %s%s\n", usb_kbd_mounted() ? "connected" : "not connected",
           usb_out_mode_name(), (ble_link_ready() || wire_connected()) ? " (paused while the C64 link is up)" : "");
    printf("supply: %s\n", battery_text(wire_powered()));
    printf("key log %s\n", key_log ? "on" : "off");
    if (woke) printf("last sleep: %lu false wake-ups ignored\n", (unsigned long)sleep_false_wakes());
    float bv = ui_battery_v();
    uint32_t sm = sleep_minutes();
    if (!sm)
        printf("sleep mode: never (menu)\n");
    else if (bv > 0.0f)
        printf("sleep mode after %lu min without keys, %ld s left\n", (unsigned long)sm,
               (long)((int64_t)sm * 60 - absolute_time_diff_us(last_use, get_absolute_time()) / 1000000));
    else
        printf("sleep mode after %lu min without keys - not now (USB / cable)\n", (unsigned long)sm);
}

// sleep mode: warnings, battery check, going to sleep (called every scan)
static void sleep_check(bool used) {
    uint32_t sleep_min = sleep_minutes();
    bool tones = !cfg.sleep_tones_off;
    static bool warned60, warned30, warned_bat;
    static int low_count;
    static absolute_time_t bat_check;
    absolute_time_t now = get_absolute_time();
    float bv = ui_battery_v();

    if (sleep_req >= 0) {
        if (time_reached(sleep_at)) sleep_now(sleep_req == 1);
        return;
    }
    if (used || bv == 0.0f || sleep_min == 0) {    // keys, USB / cable or "never": no sleep
        last_use = now;
        warned60 = warned30 = false;
    }
    int64_t left_s = (int64_t)sleep_min * 60 - absolute_time_diff_us(last_use, now) / 1000000;
    if (left_s <= 60 && !warned60) {
        warned60 = true;
        for (int i = 0; tones && i < 3; i++) { board_tone_always(2500, 80); board_tone_always(0, 80); }
        ui_message("Ruhemodus", "in 1 Minute");
        printf("sleep mode in 1 min - press a key to stay awake\n");
    }
    if (left_s <= 30 && !warned30) {
        warned30 = true;
        for (int i = 0; tones && i < 3; i++) { board_tone_always(2500, 80); board_tone_always(0, 80); }
        ui_message("Ruhemodus", "in 30 Sekunden");
    }
    if (left_s <= 0) { sleep_req = 1; sleep_at = make_timeout_time_ms(300); printf("sleep mode: no keys\n"); }

    if (time_reached(bat_check)) {                 // battery, once per second
        bat_check = make_timeout_time_ms(1000);
        if (bv > 0.0f && bv < BAT_WARN_V && !warned_bat) {
            warned_bat = true;
            board_tone_always(1000, 200); board_tone_always(0, 100); board_tone_always(1000, 200);
            ui_message("Akku schwach", "bitte laden");
            printf("battery low (%.2f V)\n", (double)bv);
        }
        if (bv == 0.0f || bv > BAT_WARN_V + 0.05f) warned_bat = false;
        float rv = ui_battery_raw_v();             // also with menu "Kabel" (cable VSYS >= 3.6 V)
        low_count = (rv > 0.0f && rv < BAT_EMPTY_V) ? low_count + 1 : 0;
        if (low_count == 10) {
            ui_message("Akku leer", "Ruhemodus");
            printf("battery empty (%.2f V) - sleep mode\n", (double)bv);
            sleep_req = 1;
            sleep_at = make_timeout_time_ms(2000);
        }
    }
}

// F-key number 1..8 -> slot (slot 0..3 = F1 / F3 / F5 / F7, 4..7 = F2 / F4 / F6 / F8)
static int fkey_slot(int f) {
    if (f < 1 || f > 8) return -1;
    return (f & 1) ? (f - 1) / 2 : 4 + f / 2 - 1;
}

static void ftext_command(const char *a) {
    if (!*a) {
        for (int f = 1; f <= 8; f++) ftext_print(fkey_slot(f));
        printf("!m<1..8> <text> sets CTRL + F<n> (| = RETURN, lower case = without SHIFT, {CTRL+X} keys), !m<n>+<text> appends, !m<n>- empties it,\n"
               "!mr<n> records on the keyboard (end: CTRL + F-key), !mp<n> plays it\n");
        return;
    }
    if (*a == 's' || *a == 'S' || *a == 'n' || *a == 'N') {     // F-key sets (0.2.16)
        bool name = *a == 'n' || *a == 'N';
        a++;
        int set = (*a >= '1' && *a <= '0' + FTEXT_SETS) ? *a++ - '1' : -1;
        if (name && set >= 0) {
            if (*a == ' ') a++;
            ftext_name_set(set, a);
            printf(ftext_save_names() ? "F-key set %d name: %s\n" : "F-key set %d: flash error\n", set + 1, ftext_set_name(set));
        } else if (set >= 0) {
            if (!ftext_select_set(set)) printf("F-key set: busy (recording / playing)\n");
            else ui_ftext_set_changed();
        }
        for (int i = 0; i < FTEXT_SETS; i++)
            printf("%sF-key set %d %s\n", i == ftext_set() ? "* " : "  ", i + 1, ftext_set_name(i));
        printf("!ms<1..%d> chooses the set (for this C64), !mn<n> <name> names it\n", FTEXT_SETS);
        return;
    }
    char op = 0;
    if (*a == 'r' || *a == 'R' || *a == 'p' || *a == 'P') op = (char)tolower((unsigned char)*a++);
    int slot = fkey_slot(*a - '0');
    if (slot < 0) { printf("F-key 1..8, e.g. !m1 or !mr3\n"); return; }
    a++;
    if (op == 'r') {
        if (ftext_recording() >= 0) ftext_record_stop();
        ftext_record_start(slot);
        ui_ftext_recording();
        printf("recording CTRL + %s - type on the keyboard, CTRL + an F-key ends it\n", ftext_slot_name(slot));
    } else if (op == 'p') {
        if (macro_busy() || !ftext_play(slot)) printf("CTRL + %s: empty or busy\n", ftext_slot_name(slot));
    } else if (*a == '-') {
        printf(ftext_clear(slot) ? "CTRL + %s emptied\n" : "CTRL + %s: error\n", ftext_slot_name(slot));
    } else if (*a == ' ' || *a == '+') {                 // '+' = append (web console backup)
        int n = ftext_set_text(slot, a + 1, *a == '+');
        if (n < 0) printf("CTRL + %s: error\n", ftext_slot_name(slot));
        else ftext_print(slot);
    } else ftext_print(slot);
}

// web console (1mhz.de/Pico64/konsole.html): "!?" everything as "#" lines, "!=<key> <value>" sets one
static void web_dump(void) {
    printf("#dev c64kbp " FW_VERSION "\n");
    printf("#info supply %s\n", battery_text(wire_powered()));
    printf("#info link %s\n", wire_connected() ? "Kabel" : ble_link_ready() ? "Bluetooth" : "-");
    printf("#cfg log %d\n", key_log ? 1 : 0);
    ui_web_dump();
    // coupled Pico64 / profiles (0.2.15): #cpl <1..4 | 5 = cable> <address | -> <connected 0/1> <name>
    for (int p = 0; p < PROFILES; p++) {
        bool cable = p == PROFILE_CABLE;
        const char *a = cable ? "-" : ble_link_place_short(p);
        if (!cable && !a[0]) continue;
        bool now = cable ? wire_connected() : ble_link_place() == p;
        printf("#cpl %d %s %d %s\n", p + 1, a, now ? 1 : 0, settings_profile_name(p));
    }
    for (int f = 1; f <= 8; f++) {
        printf("#ftx %d ", f);
        ftext_print_text(fkey_slot(f));
        printf("\n");
    }
    // F-key sets (0.2.16): #fset <set in use 1..3>, #fsname <set> <name>, #fsx <set> <F-key> <text>
    printf("#fset %d\n", ftext_set() + 1);
    for (int set = 0; set < FTEXT_SETS; set++) {
        printf("#fsname %d %s\n", set + 1, ftext_set_name(set));
        for (int f = 1; f <= 8; f++) {
            printf("#fsx %d %d ", set + 1, f);
            ftext_print_set_text(set, fkey_slot(f));
            printf("\n");
        }
    }
    printf("#end\n");
}

static void web_set(const char *a) {
    char key[16];
    int n = 0;
    while (*a == ' ') a++;
    while (*a && *a != ' ' && n < (int)sizeof(key) - 1) key[n++] = (char)tolower((unsigned char)*a++);
    key[n] = 0;
    while (*a == ' ') a++;
    if (!strcmp(key, "pname")) {                           // !=pname <profile 1..5> <name>
        int p = (*a >= '1' && *a <= '5') ? *a++ - '1' : -1;
        if (*a == ' ') a++;
        if (p < 0) { printf("#err pname\n"); return; }
        char nm[PROFILE_NAME_LEN + 1];
        snprintf(nm, sizeof(nm), "%s", a);
        settings_set_profile_name(p, nm);
        settings_save_profile_name(p);
        printf("#ok pname %d\n", p + 1);
        return;
    }
    if (!strcmp(key, "kname")) {                           // !=kname <list 1..3> <kernal 1..8> <name>
        int l = 0, k = 0;
        if (*a >= '1' && *a <= '3') l = *a++ - '0';
        while (*a == ' ') a++;
        if (*a >= '1' && *a <= '8') k = *a++ - '0';
        if (*a == ' ') a++;
        printf(ui_web_kname((uint8_t)l, (uint8_t)k, a) ? "#ok kname %d %d\n" : "#err kname %d %d\n", l, k);
        return;
    }
    int r = ui_web_set(key, atoi(a));
    if (r == 0) printf("#ok %s %d\n", key, atoi(a));
    else printf("#err %s %s\n", key, r == -1 ? "unknown" : "out of range");
}

static void console(void) {
    int c;
    while ((c = getchar_timeout_us(0)) != PICO_ERROR_TIMEOUT) {
        if (c == '\r' || c == '\n') {
            if (line_len == 0) continue;
            line[line_len] = 0;
            if ((line[0] == '!') && (line[1] == 'm' || line[1] == 'M')) { ftext_command(line + 2); line_len = 0; continue; }
            if (!strcmp(line, "!?")) { web_dump(); line_len = 0; continue; }
            if (line[0] == '!' && line[1] == '=') { web_set(line + 2); line_len = 0; continue; }
            for (size_t i = 0; i < line_len; i++) line[i] = (char)tolower((unsigned char)line[i]);
            if (!strcmp(line, "d"))       { key_log = !key_log; printf("key log %s\n", key_log ? "on" : "off"); }
            else if (!strcmp(line, "!s")) status();
            else if (!strcmp(line, "!r")) ble_link_reconnect();
            else if (!strcmp(line, "!c")) ble_link_pair_new();
            else if (!strcmp(line, "!cn") || !strcmp(line, "!cp")) {
                if (!ble_link_switch(line[2] == 'n' ? 1 : -1)) printf("switch: needs Bluetooth and 2 coupled Pico64\n");
            }
            else if (!strncmp(line, "!cf", 3) && line[3] >= '1' && line[3] <= '5' && !line[4]) {
                int p = line[3] - '1';
                settings_profile_forget(p);
                if (p != PROFILE_CABLE) ble_link_forget(p);
                printf("profile %d forgotten\n", p + 1);
            }
            else if (!strcmp(line, "!v")) printf("supply: %s\n", battery_text(wire_powered()));
            else if (!strcmp(line, "!l")) printf("start log:\n%s", startlog);
            else if (!strcmp(line, "!rp")) {
                printf("Shift Lock before: %s - reset pulse 20 ms (GP22)\n", kb_held(c64_keys(), C_LSHIFT) ? "SET" : "off");
                wire_reset_pulse();
            } else if (!strcmp(line, "!rl")) {
                printf("GP22 low for 5 s - measure M2 pin 11 now\n");
                wire_reset_hold(5000);
                printf("GP22 released\n");
            }
            else if (!strcmp(line, "!z") || !strcmp(line, "!zl")) {
                sleep_req = line[2] ? 0 : 1;
                sleep_at = make_timeout_time_ms(300);
            } else if (!strncmp(line, "!zt", 3)) {
                int m = atoi(line + 3);
                sleep_min_test = (m >= 1 && m <= 60) ? (uint32_t)m : 0;
                printf("sleep after %lu min without keys (on the battery)%s\n", (unsigned long)sleep_minutes(),
                       sleep_min_test ? " - test, until restart" : " - menu setting");
                last_use = get_absolute_time();
            }
            else if (!usb_out_command(line, line_len))
                printf("commands: d (key log), !s (status), !r (Bluetooth search again), !v (voltage), !u / !u0..!u5 (USB output), !z / !zl / !zt<min> (sleep), !l (start log), !m (F-key texts)\n");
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
        ftext_init();
        usb_out_init();
        ui_init(FW_VERSION, woke);
        last_use = get_absolute_time();
        sl_until = make_timeout_time_ms(SL_CHECK_MS);
        slog("settings loaded, Shift Lock check for %d s", SL_CHECK_MS / 1000);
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
        if (changed || c64_held_count() > 0 || macro_busy() || ftext_busy())
            active_until = make_timeout_time_ms(IDLE_AFTER_MS);
        kb_state_t s = *c64_keys();
        if (changed && !hold) {
            // CTRL + C= + F1 (F1 newly pressed): type version and supply voltage
            static bool prev_f1;
            bool f1 = kb_held(&s, C_F1);
            if (f1 && !prev_f1 && kb_held(&s, C_CTRL) && kb_held(&s, C_CMDR) &&
                macro_start(info_text()) && key_log) printf("macro: info\n");
            prev_f1 = f1;
            // CTRL + C= + F7: sleep now
            static bool prev_f7;
            bool f7 = kb_held(&s, C_F7);
            if (f7 && !prev_f7 && kb_held(&s, C_CTRL) && kb_held(&s, C_CMDR) && sleep_req < 0) {
                sleep_req = 1;
                sleep_at = make_timeout_time_ms(300);
                printf("sleep mode: CTRL + C= + F7\n");
            }
            prev_f7 = f7;
        }
        // F-key texts: CTRL + F-key short = play, held 2 s = record into it, while recording = end;
        // while recording every new key is stored (checked every scan: the 2 s run out while held)
        static kb_state_t kprev;
        {
            int fs = -1;
            ft_event_t ev = hold ? FT_NONE : ftext_combo(&s, &kprev, &fs);
            if (ev == FT_STOP && ftext_recording() >= 0) {
                int slot = ftext_recording();
                int cnt = ftext_record_stop();
                ui_ftext_stored(slot, cnt);
            } else if (ev == FT_RECORD) {
                if (ftext_busy() || macro_busy()) ;
                else {
                    ftext_record_start(fs);
                    ui_ftext_recording();
                    printf("recording CTRL + %s (held 2 s)\n", ftext_slot_name(fs));
                }
            } else if (ev == FT_PLAY) {
                if (macro_busy() || ftext_busy()) ;                       // one text at a time
                else if (ftext_play(fs)) { if (key_log) printf("F-key text CTRL + %s\n", ftext_slot_name(fs)); }
                else ui_ftext_empty(fs);
            } else if (changed && ftext_recording() >= 0 && !hold) ftext_record_keys(&s, &kprev);
            if (changed) kprev = s;
        }
        if (ftext_fkeys_masked(&s))                                       // CTRL + F-key does not go out
            s.cols[0] &= (uint8_t)~((1u << C_F1) | (1u << C_F3) | (1u << C_F5) | (1u << C_F7));   // all in PA column 0
        static bool sl_done;
        if (!sl_done && time_reached(sl_until)) {
            sl_done = true;
            slog("Shift Lock check done: %lu pulse(s), Shift Lock now %s", (unsigned long)sl_pulses,
                 kb_held(&s, C_LSHIFT) ? "SET" : "off");
        }
        if (!time_reached(sl_until) && sl_pulses < SL_PULSES_MAX && time_reached(sl_next) &&
            kb_held(&s, C_LSHIFT)) {
            sl_pulses++;
            sl_next = make_timeout_time_ms(300);
            wire_reset_pulse();
            printf("Shift Lock set after the start - reset pulse %lu\n", (unsigned long)sl_pulses);
            slog("Shift Lock seen - reset pulse %lu", (unsigned long)sl_pulses);
        }
        sleep_check(changed || c64_held_count() > 0 || macro_busy() || ftext_busy() || ftext_recording() >= 0 || ui_menu_open() ||
                    board_prev() || board_next());
        // newly coupled: type "gekoppelt <address> <version> <supply>" on that C64 (after 0.8 s)
        static bool coupled_msg;
        static absolute_time_t coupled_at;
        if (ble_link_take_coupled()) { coupled_msg = true; coupled_at = make_timeout_time_ms(800); ui_coupled(); }
        if (coupled_msg && time_reached(coupled_at) && ble_link_ready() && !macro_busy() && !ftext_busy() && !hold) {
            static char msg[96];             // macro_start() types at most 63 characters
            snprintf(msg, sizeof(msg), "gekoppelt %s %s", ble_link_partner_short(), info_text());
            if (macro_start(msg)) { coupled_msg = false; if (key_log) printf("macro: %s\n", msg); }
        }
        if (macro_busy()) macro_tick(&s);
        else if (ftext_busy()) ftext_tick(&s);
        if (changed && key_log && !macro_busy() && !ftext_busy()) log_keys(&s);
        // RESTORE + Prev / Next: RESTORE + digit 1..8 to the Pico64 for 150 ms (it switches the kernal)
        static const uint8_t kdigit[8] = { C_1, C_2, C_3, C_4, C_5, C_6, C_7, C_8 };
        static uint8_t k_code;
        static absolute_time_t k_until;
        int kr = ui_take_kernal();
        if (kr >= 0) {
            k_code = kdigit[kr];
            k_until = make_timeout_time_ms(150);
            if (key_log) printf("kernal %d: RESTORE + %d to the Pico64\n", kr + 1, kr + 1);
        }
        int cu = ui_take_c64u_key();                         // C64 Ultimate: RESTORE + M / F
        if (cu >= 0) { k_code = (uint8_t)cu; k_until = make_timeout_time_ms(150); }
        s.restore = ui_restore_out();                       // RESTORE held back for the kernal keys
        if (ui_digits_held_back())                          // RESTORE + 1..8: sent below as RESTORE + digit
            for (int d = 0; d < 8; d++) s.cols[kdigit[d] >> 3] &= (uint8_t)~(1u << (kdigit[d] & 7));
        static absolute_time_t tap_until;
        if (ui_take_restore_tap()) tap_until = make_timeout_time_ms(100);
        if (!time_reached(tap_until)) s.restore = true;
        if (!time_reached(k_until)) { s.restore = true; kb_press_code(&s, k_code); }
        // C= held 1.5 s, then + / - : next / previous coupled Pico64 (pswitch.c, like C= + Next / Prev)
        if (!hold && !macro_busy() && !ftext_busy() && ftext_recording() < 0) {
            int ps = pswitch_filter(&s);
            if (ps != PS_NONE) ui_pswitch(ps);
        }
        if (hold || sleep_req >= 0) memset(&s, 0, sizeof(s));   // menu open / going to sleep: nothing goes out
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
    sleep_5v_on();               // EN of the XL63070 on GP27: 5 V for the C64 Keyboard PCB
    woke = sleep_woke_up();
    slog("5 V on (GP27)%s", woke ? ", woke up from the sleep mode" : "");
    // Wait until the 5 V side is up: ROW0 (GP8) has its 47k pull-up to those 5 V. With C4
    // (1000 uF) empty and on the battery that takes a while (0.2.11: Shift Lock stayed set after a
    // cold start - the pulse came before the 5 V). Then 200 ms more for the TL7705 (4.55 V + 61 ms).
    gpio_init(8);
    gpio_disable_pulls(8);
    int up_ms = 0;
    while (!gpio_get(8) && up_ms < 3000) { sleep_ms(1); up_ms++; }
    slog(up_ms < 3000 ? "5 V side up after %d ms" : "5 V side not seen after %d ms", up_ms);
    sleep_ms(200);
    wire_reset_pulse();          // GP22 -> !C64RES: Shift Lock off (harmless with the old wiring)
    slog("reset pulse (GP22)");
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
    if (woke) printf("woke up from the sleep mode (%lu false wake-ups ignored)\n", (unsigned long)sleep_false_wakes());

    btstack_run_loop_execute();  // does not return
    return 0;
}
