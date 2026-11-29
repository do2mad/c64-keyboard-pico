// C64 Keyboard Pico – WS2812B LED strip (J5 of the C64 Keyboard PCB)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
//   GP26 (Pico pin 31, own wire - not on J1) -> M2 D6 -> R16 470R -> J5 pin 2 (DIN)
//   Do not fit R2 / R3 (divider on GP26) on the CBM2 Keyboard PCB then.
//
// The strip is fed from the 5.0 V of the PCB; a 3.3 V data level usually works with
// WS2812B (minimum 0.7 x VDD = 3.5 V by the data sheet - if the strip flickers, the
// first LED can be fed through a diode to lower its supply). Driven by PIO (program from pico-examples, BSD-3-Clause).
// Modes like the original firmware: 1..3 colour wheel fast / medium / slow,
// 4..9 wave in red, green, blue, magenta, yellow, cyan. Updated every 100 ms.

#include "ledstrip.h"

#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "ws2812.pio.h"
#include "settings.h"

#define GP_LED      26
#define FRAME_MS    100

static PIO pio = pio0;
static uint sm;
static bool ready, dark;
static uint32_t frame_cnt;
static unsigned step;

static const char *const mode_names[LED_MODES + 1] = {
    "Aus", "Regenbogen 1", "Regenbogen 2", "Regenbogen 3",
    "Welle rot", "Welle gruen", "Welle blau", "Welle magenta", "Welle gelb", "Welle cyan",
};
static const uint16_t wave_hue[6] = { 0, 120, 240, 285, 60, 180 };   // degrees

const char *ledstrip_mode_name(int mode) {
    return (mode >= 1 && mode <= LED_MODES) ? mode_names[mode] : mode_names[0];
}

void ledstrip_init(void) {
    int s = pio_claim_unused_sm(pio, false);
    if (s < 0) return;
    sm = (uint)s;
    uint offset = pio_add_program(pio, &ws2812_program);
    pio_gpio_init(pio, GP_LED);
    pio_sm_set_consecutive_pindirs(pio, sm, GP_LED, 1, true);
    pio_sm_config c = ws2812_program_get_default_config(offset);
    sm_config_set_sideset_pins(&c, GP_LED);
    sm_config_set_out_shift(&c, false, true, 24);               // GRB, 24 bit, MSB first
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);
    int cycles = ws2812_T1 + ws2812_T2 + ws2812_T3;
    sm_config_set_clkdiv(&c, (float)clock_get_hz(clk_sys) / (800000.0f * cycles));
    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_enabled(pio, sm, true);
    ready = true;
    dark = false;                                               // send "all off" once
}

static void put(uint8_t r, uint8_t g, uint8_t b) {
    pio_sm_put_blocking(pio, sm, ((uint32_t)g << 24) | ((uint32_t)r << 16) | ((uint32_t)b << 8));
}

// hue 0..359, value 0..255, full saturation
static void hsv(unsigned hue, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b) {
    hue %= 360;
    unsigned sector = hue / 60, f = (hue % 60) * 255 / 60;
    uint8_t up = (uint8_t)(v * f / 255), down = (uint8_t)(v * (255 - f) / 255);
    switch (sector) {
    case 0:  *r = v;    *g = up;   *b = 0;    break;
    case 1:  *r = down; *g = v;    *b = 0;    break;
    case 2:  *r = 0;    *g = v;    *b = up;   break;
    case 3:  *r = 0;    *g = down; *b = v;    break;
    case 4:  *r = up;   *g = 0;    *b = v;    break;
    default: *r = v;    *g = 0;    *b = down; break;
    }
}

static void frame(void) {
    int n = cfg.led_count, len = n * 2;          // effect longer than the strip: calmer
    uint8_t bright = settings_bright(), r, g, b;
    int mode = cfg.led_mode;
    for (int i = 0; i < n; i++) {
        if (mode <= 3) {
            unsigned speed = (unsigned)(4 - mode);              // 3, 2, 1 LEDs per frame
            unsigned pos = (unsigned)i + step * speed;
            hsv((pos % (unsigned)len) * 360u / (unsigned)len, bright, &r, &g, &b);
        } else {
            // a bright spot wandering back and forth
            int p = (int)(step % (unsigned)(2 * n));
            if (p >= n) p = 2 * n - 1 - p;
            int d = i - p; if (d < 0) d = -d;
            int v = d >= 8 ? 0 : bright * (8 - d) / 8;
            hsv(wave_hue[mode - 4], (uint8_t)v, &r, &g, &b);
        }
        put(r, g, b);
    }
    step++;
}

void ledstrip_tick(bool on) {
    if (!ready) return;
    if (!on) {
        if (!dark) {                                // switch everything off once
            for (int i = 0; i < LED_COUNT_MAX; i++) put(0, 0, 0);
            dark = true;
        }
        return;
    }
    dark = false;
    if (++frame_cnt < FRAME_MS) return;
    frame_cnt = 0;
    frame();
}
