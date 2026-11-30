// C64 Keyboard Pico – sleep mode on the battery
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// 5 V switch: EN of the XL63070 on GP27 (Pico pin 32, 100k to GND) instead of 3V3(OUT).
// main() switches the 5 V on at once; in the sleep mode they go off - the whole 5 V side
// (converter, TL7705, display, SHIFT LOCK logic, pull-ups) is then without power.
// The keyboard is then watched with the rows driven low and the columns as inputs with the
// internal pull-up: a key pulls its column low = falling edge. No pull-downs (RP2350-E9: a
// pin with pull-down that was high stays at about 2 V). This works with the 5 V on or off
// (EN still on 3V3: the rows then sink 8 x 5 V / 47k = 0.85 mA). RESTORE, Prev and Next
// cannot wake (their pull-ups are on the 5 V side).
//
// Going to sleep: display off, LED strip pin low, speaker off, wireless chip switched off
// (WL_REG_ON low), USB and the PLLs stopped, the system clock runs from the 12 MHz crystal.
// Columns that are high now wake the Pico on a falling edge (a column already low - a key
// still held - is left out). Two kinds of sleep (for measuring):
//   dormant: the crystal stops too, a GPIO edge starts it again (deepest),
//   light:   12 MHz, the core waits in WFI for the GPIO interrupt.
// Waking up = a restart through the watchdog (a clean start of Bluetooth and USB); a
// scratch register tells the new start that it is a wake-up (no start-up tune).

#include "sleep.h"

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/pll.h"
#include "hardware/xosc.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "hardware/watchdog.h"
#include "hardware/structs/rosc.h"
#include "hardware/structs/io_bank0.h"
#include "oled.h"
#include "board.h"
#include "settings.h"

#define WAKE_MAGIC   0x534C5050u          // "SLPP"
#define WAKE_SCRATCH 1
#define FALSE_SCRATCH 2                   // false wake-ups (interference) in the last sleep
#define CONFIRM_MS   30                   // a real key is still held after this time
#define GP_COL0      0
#define GP_ROW0      8
#define GP_LEDSTRIP  26
#define GP_WL_ON     23                   // CYW43 power (Pico 2 W)
#define GP_5V_EN     27                   // EN of the XL63070 (test2 wiring)

void sleep_5v_on(void) {
    gpio_init(GP_5V_EN);
    gpio_set_dir(GP_5V_EN, GPIO_OUT);
    gpio_put(GP_5V_EN, 1);
}

static uint32_t false_wakes;

bool sleep_woke_up(void) {
    bool w = watchdog_hw->scratch[WAKE_SCRATCH] == WAKE_MAGIC;
    false_wakes = w ? watchdog_hw->scratch[FALSE_SCRATCH] : 0;
    watchdog_hw->scratch[WAKE_SCRATCH] = 0;
    watchdog_hw->scratch[FALSE_SCRATCH] = 0;
    return w;
}

uint32_t sleep_false_wakes(void) { return false_wakes; }

static void restart(void) {
    watchdog_hw->scratch[WAKE_SCRATCH] = WAKE_MAGIC;
    watchdog_reboot(0, 0, 1);
    for (;;) tight_loop_contents();
}

void sleep_now(bool dormant) {
    printf("sleep mode (%s) - any key wakes up\n", dormant ? "dormant" : "light");
    if (!cfg.sleep_tones_off) {           // falling tones (menu "Ruhemodus-Toene")
        board_tone_now(1200, 120);
        board_tone_now(800, 120);
        board_tone_now(500, 250);
    }
    oled_power(false);

    // all columns low; wait (max. 2 s) until the keys are released (e.g. CTRL + C= + F7),
    // so that their rows can wake us up as well
    for (uint g = GP_COL0; g < GP_COL0 + 8; g++) { gpio_put(g, 0); gpio_set_dir(g, GPIO_OUT); }   // only for the release check
    const uint32_t rows = 0xFFu << GP_ROW0;
    for (int i = 0; i < 200 && (gpio_get_all() & rows) != rows; i++) sleep_ms(10);
    sleep_ms(30);                         // let USB send the last text

    // 5 V off. The lines to the 5 V side (pull-ups there) are driven low: as open inputs they
    // would float half way once the 5 V side has dropped, and a CMOS input at about 1 V draws
    // cross current (test4: +1.3 mA after 1..2 s). Low also pulls the 5 V side down to 0 V.
    static const uint8_t to_5v[] = { 16, 17, 18, 19, 20, 21, 22, 28 };   // RESTORE, Prev, Next, speaker, SDA, SCL, GP22, cable TX
    for (uint i = 0; i < count_of(to_5v); i++) {
        gpio_init(to_5v[i]); gpio_disable_pulls(to_5v[i]);
        gpio_put(to_5v[i], 0); gpio_set_dir(to_5v[i], GPIO_OUT);
    }
    gpio_put(GP_5V_EN, 0);
    // rows low (outputs), columns inputs with pull-up
    for (uint g = GP_ROW0; g < GP_ROW0 + 8; g++) { gpio_disable_pulls(g); gpio_put(g, 0); gpio_set_dir(g, GPIO_OUT); }
    for (uint g = GP_COL0; g < GP_COL0 + 8; g++) { gpio_set_dir(g, GPIO_IN); gpio_pull_up(g); }
    printf("5 V off, columns watched\n");
    sleep_ms(20);

    uint32_t irq_state = save_and_disable_interrupts();
    (void)irq_state;

    // outputs to a safe, current-free state
    gpio_init(GP_LEDSTRIP);  gpio_set_dir(GP_LEDSTRIP, GPIO_OUT);  gpio_put(GP_LEDSTRIP, 0);
    gpio_init(GP_WL_ON);     gpio_set_dir(GP_WL_ON, GPIO_OUT);     gpio_put(GP_WL_ON, 0);
    // the bus lines of the switched-off radio low (no current into the unpowered chip)
    static const uint8_t wl_bus[] = { 24, 25, 29 };
    for (uint i = 0; i < count_of(wl_bus); i++) { gpio_init(wl_bus[i]); gpio_set_dir(wl_bus[i], GPIO_OUT); gpio_put(wl_bus[i], 0); }

    // clocks: everything from the 12 MHz crystal, PLLs, USB, ADC, HSTX off, ROSC off
    clock_configure_undivided(clk_ref, CLOCKS_CLK_REF_CTRL_SRC_VALUE_XOSC_CLKSRC, 0, XOSC_HZ);
    clock_configure_undivided(clk_sys, CLOCKS_CLK_SYS_CTRL_SRC_VALUE_CLK_REF, 0, XOSC_HZ);
    clock_stop(clk_usb);
    clock_stop(clk_adc);
    clock_stop(clk_hstx);
    clock_configure_undivided(clk_peri, 0, CLOCKS_CLK_PERI_CTRL_AUXSRC_VALUE_CLK_SYS, XOSC_HZ);
    pll_deinit(pll_sys);
    pll_deinit(pll_usb);
    rosc_hw->ctrl = (rosc_hw->ctrl & ~ROSC_CTRL_ENABLE_BITS) | (ROSC_CTRL_ENABLE_VALUE_DISABLE << ROSC_CTRL_ENABLE_LSB);

    // wake-up sources: lines that are high now, falling edge
    for (uint i = 0; i < count_of(io_bank0_hw->proc0_irq_ctrl.inte); i++) io_bank0_hw->proc0_irq_ctrl.inte[i] = 0;
    busy_wait_us(20);
    uint32_t wake = 0;
    for (uint g = GP_COL0; g < GP_COL0 + 8; g++) {
        if (!gpio_get(g)) continue;                             // already low (key held): leave out
        wake |= 1u << g;
        gpio_acknowledge_irq(g, GPIO_IRQ_EDGE_FALL);
        if (dormant) gpio_set_dormant_irq_enabled(g, GPIO_IRQ_EDGE_FALL, true);
        else         gpio_set_irq_enabled(g, GPIO_IRQ_EDGE_FALL, true);
    }
    if (!wake) restart();                 // nothing can wake us: rather not sleep

    if (!dormant) {
        for (uint i = 0; i < NUM_IRQS; i++) irq_set_enabled(i, false);
        irq_set_enabled(IO_IRQ_BANK0, true);    // pending wakes WFI (interrupts stay masked)
    }
    watchdog_hw->scratch[FALSE_SCRATCH] = 0;
    for (;;) {
        if (dormant) xosc_dormant();      // returns after a wake-up edge
        else         __wfi();
        // a real key is still held after CONFIRM_MS - a short spike (a probe touching GND,
        // interference on the long keyboard lines with only the weak internal pull-up) is not
        busy_wait_ms(CONFIRM_MS);
        if (~gpio_get_all() & wake) restart();
        watchdog_hw->scratch[FALSE_SCRATCH]++;
        for (uint g = GP_COL0; g < GP_COL0 + 8; g++)
            if (wake & (1u << g)) gpio_acknowledge_irq(g, GPIO_IRQ_EDGE_FALL);
        if (!dormant) irq_clear(IO_IRQ_BANK0);
    }
}
