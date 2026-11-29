// C64 Keyboard Pico – supply voltage (LiPo battery, USB or cable) of the CBM2 Keyboard PCB
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// The Pico sits on the CBM2 Keyboard PCB: battery (D1), cable from the Pico64 (D2) and USB
// (diode on the Pico) all feed VSYS. VSYS also feeds the XL63070 buck-boost module that makes
// the 5.0 V for the C64 Keyboard PCB - so VSYS still tells the battery voltage.
//
// VSYS is measured on GP29 (ADC 3, divider 1:3). On the Pico 2 W this pin is shared with the
// wireless chip - the measurement follows the pico-examples (adc/read_vsys/power_status.c,
// Copyright (c) 2023 Raspberry Pi (Trading) Ltd., BSD-3-Clause).
// The battery voltage is VSYS + DIODE_DROP. The percentage is a rough LiPo curve.

#include "battery.h"

#include <stdio.h>
#include "hardware/adc.h"
#include "pico/cyw43_arch.h"

#define SAMPLES      8
#define FIRST_ADC    26

float battery_vsys(bool *usb) {
    cyw43_thread_enter();
    bool vbus = cyw43_arch_gpio_get(CYW43_WL_GPIO_VBUS_PIN);   // also wakes the chip up
    adc_init();
    adc_gpio_init(PICO_VSYS_PIN);
    adc_select_input(PICO_VSYS_PIN - FIRST_ADC);
    adc_fifo_setup(true, false, 0, false, false);
    adc_run(true);
    int ignore = SAMPLES;
    while (!adc_fifo_is_empty() || ignore-- > 0) (void)adc_fifo_get_blocking();
    uint32_t sum = 0;
    for (int i = 0; i < SAMPLES; i++) sum += adc_fifo_get_blocking();
    adc_run(false);
    adc_fifo_drain();
    cyw43_thread_exit();
    if (usb) *usb = vbus;
    return (float)sum / SAMPLES * 3.0f * 3.3f / 4096.0f;
}

int battery_percent(float v) {
    static const float curve[][2] = {          // volts, percent (resting LiPo)
        {4.20f, 100}, {4.10f, 90}, {4.00f, 80}, {3.90f, 65}, {3.80f, 50},
        {3.70f, 35}, {3.60f, 20}, {3.50f, 10}, {3.40f, 5}, {3.20f, 0},
    };
    if (v >= curve[0][0]) return 100;
    for (unsigned i = 1; i < sizeof(curve) / sizeof(curve[0]); i++) {
        if (v >= curve[i][0]) {
            float f = (v - curve[i][0]) / (curve[i - 1][0] - curve[i][0]);
            return (int)(curve[i][1] + f * (curve[i - 1][1] - curve[i][1]) + 0.5f);
        }
    }
    return 0;
}

const char *battery_text(bool cable) {
    static char buf[32];
    bool usb;
    float v = battery_vsys(&usb);
    int mv;
    if (usb) {
        mv = (int)(v * 1000.0f + 0.5f);
        snprintf(buf, sizeof(buf), "usb %d.%02dv", mv / 1000, (mv % 1000) / 10);
    } else if (cable) {                                  // 5 V from the Pico64 via the cable
        mv = (int)((v + BATTERY_DIODE_DROP) * 1000.0f + 0.5f);
        snprintf(buf, sizeof(buf), "kabel %d.%02dv", mv / 1000, (mv % 1000) / 10);
    } else {
        float bat = v + BATTERY_DIODE_DROP;
        mv = (int)(bat * 1000.0f + 0.5f);
        snprintf(buf, sizeof(buf), "akku %d.%02dv %d%%", mv / 1000, (mv % 1000) / 10, battery_percent(bat));
    }
    return buf;
}
