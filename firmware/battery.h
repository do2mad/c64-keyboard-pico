// C64 Keyboard Pico – supply voltage (LiPo battery, USB or cable) of the CBM2 Keyboard PCB
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
#ifndef C64KBP_BATTERY_H
#define C64KBP_BATTERY_H

#include <stdbool.h>

#define BATTERY_DIODE_DROP 0.30f   // battery (D1) and cable (D2) feed VSYS through a 1N5817

/** Measures VSYS. usb = powered via USB. Returns VSYS in volts. */
float battery_vsys(bool *usb);
/** Rough LiPo charge in percent for the battery voltage v. */
int battery_percent(float v);
/** Text to type, e.g. "akku 3.92v 80%", "usb 4.78v" or "kabel 4.70v"
 *  (lower case = no SHIFT on the C64). cable = powered via the cable from the Pico64. */
const char *battery_text(bool cable);

#endif
