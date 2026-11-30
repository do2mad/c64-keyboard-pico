// C64 Keyboard Pico – OLED display on J7 (SSD1306 128x32 / 128x64, SH1106 128x64)
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_OLED_H
#define C64KBP_OLED_H

#include <stdbool.h>
#include <stdint.h>

/** type = OLED_... (settings.h). Returns false if no display answers. */
bool oled_init(uint8_t type, bool flip);
bool oled_present(void);
int  oled_height(void);                 // 32 or 64 (0 = none)
void oled_power(bool on);               // display on / off (off: < 10 uA)
bool oled_is_on(void);
bool oled_refresh(void);               // send the set-up again while on (after a restart of the module)

void oled_clear(void);
/** Text at pixel column x, text line y (8 pixel steps), scale 1 or 2. UTF-8: ä ö ü ß
 *  are shown, other non-ASCII characters as '?'. Returns the x after the text. */
int  oled_text(int x, int line, int scale, const char *s);
void oled_invert_line(int line);        // a text line (scale 1) inverted, for the menu
void oled_hline(int line);              // thin line at the bottom of a text line

/** Call every 1 ms: sends changed parts of the picture (max. 32 bytes per call). */
void oled_tick(void);

#endif
