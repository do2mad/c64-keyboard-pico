// C64 Keyboard Pico – sleep mode on the battery
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// 5 V switch (test2): EN of the XL63070 on GP27 (Pico pin 32, 100k to GND) instead of 3V3(OUT).
// main() switches the 5 V on at once; in the sleep mode they go off - the whole 5 V side
// (converter, TL7705, display, SHIFT LOCK logic, pull-ups) is then without power. With C4
// (1000 uF) fitted the 5 V take seconds to drop - up to 10 s are waited for. The
// keyboard is then watched the other way round: columns driven high (3.3 V), rows with the
// internal pull-down, a key = rising edge on its row. RESTORE, Prev and Next cannot wake
// (their pull-ups are on the 5 V). If the rows do not go low (EN still on 3V3: the 5 V stay),
// the old way is used: columns low, a key = falling edge.
//
// Going to sleep: display off, LED strip pin low, speaker off, wireless chip switched off
// (WL_REG_ON low), USB and the PLLs stopped, the system clock runs from the 12 MHz crystal.
// All columns are pulled low, so any key pulls its row low; rows, RESTORE and Prev / Next
// that are high now wake the Pico on a falling edge (a row already low - e.g. SHIFT LOCK
// latched - is left out). Two kinds of sleep (for measuring):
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

#define WAKE_MAGIC   0x534C5050u          // "SLPP"
#define WAKE_SCRATCH 1
#define GP_COL0      0
#define GP_ROW0      8
#define GP_LAST_WAKE 18                   // rows GP8..15, RESTORE GP16, Prev GP17, Next GP18
#define GP_LEDSTRIP  26
#define GP_WL_ON     23                   // CYW43 power (Pico 2 W)
#define GP_5V_EN     27                   // EN of the XL63070 (test2 wiring)

void sleep_5v_on(void) {
    gpio_init(GP_5V_EN);
    gpio_set_dir(GP_5V_EN, GPIO_OUT);
    gpio_put(GP_5V_EN, 1);
}

bool sleep_woke_up(void) {
    bool w = watchdog_hw->scratch[WAKE_SCRATCH] == WAKE_MAGIC;
    watchdog_hw->scratch[WAKE_SCRATCH] = 0;
    return w;
}

static void restart(void) {
    watchdog_hw->scratch[WAKE_SCRATCH] = WAKE_MAGIC;
    watchdog_reboot(0, 0, 1);
    for (;;) tight_loop_contents();
}

void sleep_now(bool dormant) {
    printf("sleep mode (%s) - any key wakes up\n", dormant ? "dormant" : "light");
    board_tone_now(1200, 120);
    board_tone_now(800, 120);
    board_tone_now(500, 250);
    oled_power(false);

    // all columns low; wait (max. 2 s) until the keys are released (e.g. CTRL + C= + F7),
    // so that their rows can wake us up as well
    for (uint g = GP_COL0; g < GP_COL0 + 8; g++) { gpio_put(g, 0); gpio_set_dir(g, GPIO_OUT); }
    const uint32_t rows = 0xFFu << GP_ROW0;
    for (int i = 0; i < 200 && (gpio_get_all() & rows) != rows; i++) sleep_ms(10);
    sleep_ms(30);                         // let USB send the last text

    // 5 V off; lines to the 5 V side without pulls / low, so nothing feeds it
    static const uint8_t to_5v[] = { 16, 17, 18, 19, 20, 21, 28 };   // RESTORE, Prev, Next, speaker, SDA, SCL, cable TX
    for (uint i = 0; i < count_of(to_5v); i++) { gpio_init(to_5v[i]); gpio_disable_pulls(to_5v[i]); }
    gpio_set_dir(19, GPIO_OUT); gpio_put(19, 0);
    gpio_set_dir(28, GPIO_OUT); gpio_put(28, 0);
    gpio_put(GP_5V_EN, 0);
    for (uint g = GP_ROW0; g < GP_ROW0 + 8; g++) gpio_pull_down(g);
    bool five_off = false;
    int waited = 0;
    for (; waited < 10000; waited += 10) { // max. 10 s: C4 (1000 uF) keeps the 5 V up for seconds
        sleep_ms(10);
        if ((gpio_get_all() & rows) == 0) { five_off = true; break; }
    }
    if (five_off) {
        for (uint g = GP_COL0; g < GP_COL0 + 8; g++) gpio_put(g, 1);   // columns high (outputs)
        printf("5 V off (rows low after %d ms)\n", waited);
    } else {
        for (uint g = GP_ROW0; g < GP_ROW0 + 8; g++) gpio_disable_pulls(g);
        gpio_put(GP_5V_EN, 1);            // EN not on GP27: the old way
        printf("5 V still on after 10 s (EN not on GP27?) - columns low\n");
    }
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
    uint last = five_off ? GP_ROW0 + 7 : GP_LAST_WAKE;          // 5 V off: rows only
    uint32_t edge = five_off ? GPIO_IRQ_EDGE_RISE : GPIO_IRQ_EDGE_FALL;
    for (uint g = GP_ROW0; g <= last; g++) {
        if (gpio_get(g) == five_off) continue;                  // already active: leave out
        wake |= 1u << g;
        gpio_acknowledge_irq(g, edge);
        if (dormant) gpio_set_dormant_irq_enabled(g, edge, true);
        else         gpio_set_irq_enabled(g, edge, true);
    }
    if (!wake) restart();                 // nothing can wake us: rather not sleep

    if (dormant) {
        xosc_dormant();                   // returns after a wake-up edge
    } else {
        for (uint i = 0; i < NUM_IRQS; i++) irq_set_enabled(i, false);
        irq_set_enabled(IO_IRQ_BANK0, true);    // pending wakes WFI (interrupts stay masked)
        __wfi();
    }
    restart();
}
