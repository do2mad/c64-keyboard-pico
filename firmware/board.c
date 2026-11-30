// C64 Keyboard Pico – the extras of the C64 Keyboard PCB: Prev / Next keys, speaker
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
//   GP17  J1 18  Prev key   M2 A1   input, 10k pull-up R8 on the PCB, key to GND (JP1)
//   GP18  J1 19  Next key   M2 A2   input, 10k pull-up R9 on the PCB, key to GND (JP2)
//   GP19  J1 20  speaker    M2 D5   PWM square wave -> R18 4k7 -> Q5 -> speaker
//   (J1 = 23-pin header of the CBM2 Keyboard PCB, M2 = Pro Micro socket of the C64 Keyboard PCB)
//
// The power LED of the PCB (M2 D9, R11) is not used: the keyboard is a stand-alone
// keyboard now, the display shows that it is on.

#include "board.h"

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "settings.h"

#define GP_PREV     17
#define GP_NEXT     18
#define GP_SPEAKER  19
#define DEBOUNCE_MS 30
#define TONES       48          // the jingle: 21 notes + pauses

typedef struct { uint16_t freq, ms; } tone_t;
static tone_t queue[TONES];
static int q_head, q_tail;
static uint32_t tone_left;

static bool prev_raw, next_raw, prev_state, next_state;
static int prev_cnt, next_cnt;

void board_init(void) {
    gpio_init(GP_PREV);  gpio_set_dir(GP_PREV, GPIO_IN);  gpio_disable_pulls(GP_PREV);
    gpio_init(GP_NEXT);  gpio_set_dir(GP_NEXT, GPIO_IN);  gpio_disable_pulls(GP_NEXT);
    gpio_init(GP_SPEAKER); gpio_set_dir(GP_SPEAKER, GPIO_OUT); gpio_put(GP_SPEAKER, 0);
}

static void speaker(uint16_t freq) {
    uint slice = pwm_gpio_to_slice_num(GP_SPEAKER);
    if (freq == 0) {
        pwm_set_enabled(slice, false);
        gpio_set_function(GP_SPEAKER, GPIO_FUNC_SIO);
        gpio_put(GP_SPEAKER, 0);                // transistor off: no current through the speaker
        return;
    }
    // 1 MHz PWM clock, period = 1e6 / freq
    float div = (float)clock_get_hz(clk_sys) / 1000000.0f;
    uint32_t top = 1000000u / freq;
    if (top > 65535) top = 65535;
    pwm_config c = pwm_get_default_config();
    pwm_config_set_clkdiv(&c, div);
    pwm_config_set_wrap(&c, (uint16_t)(top - 1));
    pwm_init(slice, &c, false);
    pwm_set_gpio_level(GP_SPEAKER, (uint16_t)(top / 2));
    gpio_set_function(GP_SPEAKER, GPIO_FUNC_PWM);
    pwm_set_enabled(slice, true);
}

void board_tone_now(uint16_t freq, uint16_t ms) {
    speaker(freq);
    sleep_ms(ms);
    speaker(0);
}

void board_tone(uint16_t freq, uint16_t ms) {
    if (cfg.sound) board_tone_always(freq, ms);
}

void board_tone_always(uint16_t freq, uint16_t ms) {
    int next = (q_tail + 1) % TONES;
    if (next == q_head) return;                 // full
    queue[q_tail] = (tone_t){ freq, ms };
    q_tail = next;
}

void board_beep_ok(void)    { board_tone(2000, 60); }
void board_beep_error(void) { board_tone(1000, 150); board_tone(0, 80); board_tone(1000, 150); }

// Start-up jingle "Are you keeping up with the Commodore?" - the same notes as the original
// Pro Micro firmware of the C64 Keyboard (playJingle). Its timing (eighth 167 ms, gap 50 ms)
// sounded too slow on the real keyboard - played twice as fast (v0.2.4, by ear): eighth notes
// of 84 ms, each note 25 ms shorter, followed by 25 ms silence.
#define EIGHTH_MS  84
#define GAP_MS     25
static const uint16_t jingle_freq[4] = { 0, 990, 1114, 1267 };
static const uint8_t jingle[21][2] = {     // { note, eighths }
    {3,1},
    {3,2}, {3,1}, {1,1}, {2,2}, {2,1}, {1,1},
    {2,1}, {3,1}, {3,4}, {1,1}, {1,1},
    {1,1}, {1,1}, {1,1}, {2,1}, {2,1}, {2,1}, {2,1}, {3,1},
    {3,6},
};

void board_start_sound(void) {
    if (cfg.start_tune == 1) {                  // short rising chime
        board_tone(990, 90); board_tone(0, 20);
        board_tone(1114, 90); board_tone(0, 20);
        board_tone(1267, 160);
        return;
    }
    board_tone(0, 100);
    for (int i = 0; i < 21; i++) {
        board_tone(jingle_freq[jingle[i][0]], (uint16_t)(jingle[i][1] * EIGHTH_MS - GAP_MS));
        board_tone(0, GAP_MS);
    }
}

static void debounce(uint gp, bool *raw, bool *state, int *cnt) {
    bool now = !gpio_get(gp);
    if (now != *raw) { *raw = now; *cnt = 0; return; }
    if (*cnt < DEBOUNCE_MS) { if (++*cnt == DEBOUNCE_MS) *state = now; }
}

void board_tick(void) {
    debounce(GP_PREV, &prev_raw, &prev_state, &prev_cnt);
    debounce(GP_NEXT, &next_raw, &next_state, &next_cnt);

    if (tone_left) {
        if (--tone_left == 0) speaker(0);
    }
    if (!tone_left && q_head != q_tail) {
        tone_t t = queue[q_head];
        q_head = (q_head + 1) % TONES;
        speaker(t.freq);
        tone_left = t.ms ? t.ms : 1;
    }
}

bool board_prev(void) { return prev_state; }
bool board_next(void) { return next_state; }
