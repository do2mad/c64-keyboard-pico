// C64 Keyboard Pico – OLED display on J7 (SSD1306 128x32 / 128x64, SH1106 128x64)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
//   GP20  J1 21  I2C0 SDA  -> M2 D2 (SDA, 10k pull-up R12 on the PCB)
//   GP21  J1 23  I2C0 SCL  -> M2 D3 (SCL, 10k pull-up R13 on the PCB)
//   J7: 1 SCL, 2 SDA, 3 supply (5.0 V), 4 GND - address 0x3C, 400 kHz
//
// The picture is kept in RAM; oled_tick() compares it with what the display shows and
// sends changed pieces of 32 bytes, one per millisecond (about 0.9 ms on the bus), so the
// keyboard scan and USB are never held up for long. Page addressing works on both chips;
// the SH1106 has 132 columns and shows columns 2..129.

#include "oled.h"

#include <string.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "settings.h"
#include "font.h"

#define I2C       i2c0
#define GP_SDA    20
#define GP_SCL    21
#define ADDR      0x3C
#define WIDTH     128
#define CHUNK     32

static uint8_t fb[8][WIDTH];        // pages (8 pixel rows) x columns
static uint8_t shown[8][WIDTH];     // what the display shows
static bool    shown_valid[8][WIDTH / CHUNK];
static int     pages, col_offset;
static bool    present, power_on;
static int     next_chunk;

static bool cmd(const uint8_t *c, size_t n) {
    uint8_t buf[8];
    buf[0] = 0x00;                  // Co = 0, D/C = 0: commands follow
    memcpy(&buf[1], c, n);
    return i2c_write_timeout_us(I2C, ADDR, buf, n + 1, false, 5000) == (int)(n + 1);
}

static bool cmd1(uint8_t c) { return cmd(&c, 1); }

static uint8_t saved_type;
static bool    saved_flip;

// Set-up commands (without display off / on) - also sent again by oled_refresh().
static bool setup(uint8_t type, bool flip) {
    bool h32 = type == OLED_091;
    bool sh = type == OLED_130;
    pages = h32 ? 4 : 8;
    col_offset = sh ? 2 : 0;
    uint8_t seg = flip ? 0xA0 : 0xA1, com = flip ? 0xC0 : 0xC8;
    bool ok = true;
    if (sh) {
        static const uint8_t init_sh[] = { 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0xAD, 0x8B,
                                           0xDA, 0x12, 0x81, 0x80, 0xD9, 0x22, 0xDB, 0x35, 0x32 };
        for (size_t i = 0; i < sizeof(init_sh) && ok; ) {
            size_t n = (init_sh[i] == 0x40 || init_sh[i] == 0x32) ? 1 : 2;
            ok = cmd(&init_sh[i], n);
            i += n;
        }
    } else {
        uint8_t init_ssd[] = { 0xD5, 0x80, 0xA8, (uint8_t)(pages * 8 - 1), 0xD3, 0x00, 0x8D, 0x14,
                               0x20, 0x02, 0xDA, (uint8_t)(h32 ? 0x02 : 0x12), 0x81, 0x8F,
                               0xD9, 0xF1, 0xDB, 0x40 };
        for (size_t i = 0; i < sizeof(init_ssd) && ok; i += 2) ok = cmd(&init_ssd[i], 2);
        ok = ok && cmd1(0x40);                                  // start line 0
    }
    return ok && cmd1(seg) && cmd1(com) && cmd1(0xA4) && cmd1(0xA6);
}

bool oled_init(uint8_t type, bool flip) {
    present = false;
    pages = 0;
    if (type == OLED_NONE) return false;
    i2c_init(I2C, 400000);
    gpio_set_function(GP_SDA, GPIO_FUNC_I2C);
    gpio_set_function(GP_SCL, GPIO_FUNC_I2C);
    gpio_disable_pulls(GP_SDA);     // pull-ups on the PCB
    gpio_disable_pulls(GP_SCL);

    saved_type = type;
    saved_flip = flip;
    if (!cmd1(0xAE) || !setup(type, flip)) { pages = 0; return false; }   // display off, set up
    present = true;
    memset(fb, 0, sizeof(fb));
    memset(shown_valid, 0, sizeof(shown_valid));
    oled_power(true);
    return true;
}

bool oled_present(void) { return present; }
int  oled_height(void)  { return pages * 8; }
bool oled_is_on(void)   { return present && power_on; }

void oled_power(bool on) {
    if (!present || on == power_on) return;
    if (cmd1(on ? 0xAF : 0xAE)) power_on = on;
}

void oled_clear(void) { memset(fb, 0, sizeof(fb)); }

// The display module may restart on a dip of its 5 V (then it is dark but still answers).
// While it should be on, the set-up and "display on" are sent again now and then, and the
// whole picture is sent again - no flicker, as the display is not switched off for it.
bool oled_refresh(void) {
    if (!present || !power_on) return false;
    bool ok = setup(saved_type, saved_flip) && cmd1(0xAF);
    memset(shown_valid, 0, sizeof(shown_valid));
    return ok;
}

// next character of an UTF-8 string -> font code
static uint8_t next_char(const char **p) {
    const uint8_t *s = (const uint8_t *)*p;
    uint8_t c = *s++;
    if (c >= 0x20 && c < 0x7F) { *p = (const char *)s; return c; }
    if (c == 0xC3 && *s) {                                      // Latin-1 supplement
        uint8_t d = *s++;
        *p = (const char *)s;
        switch (d) {
        case 0xA4: case 0x84: return FONT_AE;                   // ä Ä
        case 0xB6: case 0x96: return FONT_OE;                   // ö Ö
        case 0xBC: case 0x9C: return FONT_UE;                   // ü Ü
        case 0x9F: return 's';                                  // ß -> s (shown as "ss")
        default:   return '?';
        }
    }
    if (c == 0xE2 && s[0] == 0x96 && (s[1] == 0xB6 || s[1] == 0xB8)) { *p = (const char *)(s + 2); return FONT_RIGHT; } // ▶ ▸
    if (c == 0xE2 && s[0] == 0x97 && (s[1] == 0x80 || s[1] == 0x82)) { *p = (const char *)(s + 2); return FONT_LEFT; }  // ◀ ◂
    while ((*s & 0xC0) == 0x80) s++;                            // skip the rest of a sequence
    *p = (const char *)s;
    return '?';
}

static void pixel(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= pages * 8) return;
    fb[y >> 3][x] |= (uint8_t)(1u << (y & 7));
}

static int glyph(int x, int line, int scale, uint8_t c) {
    if (c < FONT_FIRST || c > FONT_LAST) c = '?';
    const uint8_t *g = font5x7[c - FONT_FIRST];
    if (scale == 1) {
        if (line >= 0 && line < pages)
            for (int i = 0; i < 5; i++) if (x + i >= 0 && x + i < WIDTH) fb[line][x + i] |= g[i];
        return x + 6;
    }
    int y0 = line * 8;
    for (int i = 0; i < 5; i++)
        for (int b = 0; b < 7; b++)
            if (g[i] & (1u << b)) {
                pixel(x + 2 * i, y0 + 2 * b);     pixel(x + 2 * i + 1, y0 + 2 * b);
                pixel(x + 2 * i, y0 + 2 * b + 1); pixel(x + 2 * i + 1, y0 + 2 * b + 1);
            }
    return x + 12;
}

int oled_text(int x, int line, int scale, const char *s) {
    while (*s) {
        bool sz = (uint8_t)s[0] == 0xC3 && (uint8_t)s[1] == 0x9F;
        uint8_t c = next_char(&s);
        x = glyph(x, line, scale, c);
        if (sz) x = glyph(x, line, scale, 's');                 // ß = "ss"
    }
    return x;
}

void oled_invert_line(int line) {
    if (line < 0 || line >= pages) return;
    for (int x = 0; x < WIDTH; x++) fb[line][x] ^= 0xFF;
}

void oled_hline(int line) {
    if (line < 0 || line >= pages) return;
    for (int x = 0; x < WIDTH; x++) fb[line][x] |= 0x80;
}

void oled_tick(void) {
    if (!present || !power_on) return;
    int chunks = pages * (WIDTH / CHUNK);
    for (int tries = 0; tries < chunks; tries++) {
        int n = next_chunk;
        next_chunk = (next_chunk + 1) % chunks;
        int page = n / (WIDTH / CHUNK), part = n % (WIDTH / CHUNK), x = part * CHUNK;
        if (shown_valid[page][part] && memcmp(&fb[page][x], &shown[page][x], CHUNK) == 0) continue;
        int col = x + col_offset;
        uint8_t addr[3] = { (uint8_t)(0xB0 | page), (uint8_t)(col & 0x0F), (uint8_t)(0x10 | (col >> 4)) };
        uint8_t data[CHUNK + 1];
        data[0] = 0x40;                                         // D/C = 1: picture data follows
        memcpy(&data[1], &fb[page][x], CHUNK);
        if (cmd(addr, 3) && i2c_write_timeout_us(I2C, ADDR, data, sizeof(data), false, 5000) == (int)sizeof(data)) {
            memcpy(&shown[page][x], &fb[page][x], CHUNK);
            shown_valid[page][part] = true;
        }
        return;                                                 // one piece per call
    }
}
