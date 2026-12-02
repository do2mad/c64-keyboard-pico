# Conversion guide: C64 Keyboard with a Pico 2 W

*Deutsche Version: [UMBAU.de.md](UMBAU.de.md)*

For the [C64 Keyboard](https://github.com/svenpetersen1965/C64-Keyboard) by **Sven Petersen**,
standard version **Rev. 2 (V0.2)**. Sven's PCB stays as it is: the Pro Micro and the PCF8575 are
just pulled out. The **Raspberry Pi Pico 2 W** sits on a
[CBM2 Keyboard PCB](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware) used as a
**carrier board**. It already has the charger module, the battery connector and the cable socket
for the Pico64.

```
            Carrier (CBM2 Keyboard PCB)                           C64 Keyboard (Sven Petersen)
 ┌──────────────────────────────────────────────┐  J1 cable   ┌──────────────────────────────┐
 │ Pico 2 W   TP4056 + battery   J2 ──> Pico64  │────────────>│ M1 (PCF8575 socket): matrix  │
 │            VSYS ── XL63070 ── 5.0 V ─────────┼────────────>│ M2 (Pro Micro socket): rest  │
 └──────────────────────────────────────────────┘  + 5 V/GND  └──────────────────────────────┘
```

> Tested with firmware v0.2.12: Bluetooth to the Pico64, USB keyboard, display, speaker, LED strip.
> The pin assignment comes from Sven's Eagle files Rev. 2. Still, **check every connection with a
> multimeter (continuity) before switching on for the first time** – the tables name a part to
> measure against.

## Contents

1. [What changes](#1-what-changes)
2. [Parts](#2-parts)
3. [Preparing Sven's PCB](#3-preparing-svens-pcb)
4. [Building the carrier](#4-building-the-carrier)
5. [Sockets M1 and M2: where each pin is](#5-sockets-m1-and-m2-where-each-pin-is)
6. [Wiring](#6-wiring)
7. [Power supply](#7-power-supply)
8. [Cable to the Pico64](#8-cable-to-the-pico64)
9. [First start](#9-first-start)
10. [Pico 2 W pin assignment](#10-pico-2-w-pin-assignment)
11. [Kernal switching over the air (planned)](#11-kernal-switching-over-the-air-planned)

## 1. What changes

| Before | After |
|---|---|
| Pro Micro (ATmega32U4) | **Pico 2 W** on the CBM2 Keyboard PCB |
| PCF8575 module (reads the matrix in USB mode only) | gone, the Pico reads the matrix directly |
| Keyboard plugged into the C64 (J1), the C64 reads the matrix | **Bluetooth** or **cable** to a [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) in the C64, or **USB** to a computer |
| 5 V from the C64 | 5.0 V from a buck-boost module **XL63070** (TPS63070) on VSYS of the carrier |
| Kernal switcher via J2 | later through the Pico64 (section 11), J2 stays unused |
| Power LED | not used: the keyboard is stand-alone, the display shows that it is on |

Sven's PCB keeps running on a real 5 V. **TL7705, Shift Lock (74HC123 + 74HC74 + Q3), speaker,
display and LED strip work like in the original.**

**Important:** after the conversion, do **not** plug J1 of Sven's PCB into a C64 any more – the C64
and the Pico would both drive the matrix and the supply.

## 2. Parts

| Qty | Part | Note |
|---|---|---|
| 1 | Raspberry Pi Pico 2 W | not RP2040 (Bluetooth needed) |
| 1 | CBM2 Keyboard PCB with J1, J2, R1 (330 Ω), D1, D2 (1N5817), J3 | [BOM](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware) |
| 1 | TP4056 charger module with USB-C (4056 + DW01 + 8205A) | U1 on the carrier |
| 1 | LiPo battery 3.7 V, e.g. 650 mAh … 5000 mAh | adjust the charge current on the module |
| 1 | buck-boost module XL63070 (TPS63070), 5 V output | **measure it on its own first**, see section 7 |
| 1 | ribbon cable or single wires, 2.54 mm pin headers | J1 → sockets M1/M2 |
| 1 | JST-XH cable, 4 pins, 1:1 | only for the cable link to the Pico64 |

## 3. Preparing Sven's PCB

1. **Pull out the Pro Micro (M2) and the PCF8575 module (M1).** The socket strips stay. According to
   the board file both sit on the **bottom side** of the PCB.
2. **IC3 (TL7705) stays.** It gets its 5.0 V from the XL63070.
3. **Leave JP3 open** – the power LED is not used.
4. *Recommended:* **remove C4 (1000 µF)** as long as no LED strip is connected. It keeps the 5 V up
   for a moment after switching off while the Pico is already off (see section 7, "5 V tolerance").
   With an LED strip use a smaller capacitor (e.g. 100 µF).
5. *Optional for battery use:* replace R1 (100 Ω, Shift Lock LED) with 1 kΩ – otherwise the LED
   draws about 30 mA while Shift Lock is engaged.
6. J6 (TX/RX/A3) and J2 (Kernal) are not used.

## 4. Building the carrier

As in the [CBM2 Keyboard hardware README](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware),
with these differences:

| Part | |
|---|---|
| A1 | **Pico 2 W** |
| J1 | pin header 1 × 23. Pins 1–21 = GP0–GP20, **pin 22 is not connected** (key position), **pin 23 = GP21** |
| J2, R1, D2 | as for the CBM2 Keyboard: cable to the Pico64 |
| U1, J3, D1, battery socket | as for the CBM2 Keyboard: TP4056 + DW01 charger, jumper J3 = battery on/off |
| R2, R3 | **leave out**: GP26 drives the LED strip, the Pico 2 W measures the battery voltage itself |
| **new: XL63070** | input to VSYS (Pico pin 39) and GND, 5.0 V output to Sven's PCB |

## 5. Sockets M1 and M2: where each pin is

Without the modules the sockets carry no labels. So that nobody needs a Pro Micro to look it up,
here is the position of every contact, taken from Sven's board file. The description refers to
neighbouring parts, so it holds whether you look from the top or from the bottom.

### M2: Pro Micro socket (2 × 12)

- Two rows of 12 contacts. Counted like on the Pro Micro: **pins 1–12** in one row, **pins 13–24**
  in the other, in opposite directions. Pin 12 is opposite pin 13, pin 1 opposite pin 24.
- **Pins 1 and 24 are at the end that points to the pin header J6** (away from M1).
- The row with **pins 1–12** is on the side of the **right PCB edge** (function key side), the row
  with **pins 13–24** towards the middle of the keyboard.

| Pin | Pro Micro name | Net on Sven's PCB | used |
|---|---|---|---|
| 1 | TX0 | TX (J6 pin 3) | – |
| 2 | RX1 | RX (J6 pin 2) | – |
| 3 | GND | GND | **yes** (ground) |
| 4 | GND | GND | yes (ground) |
| 5 | 2 (SDA) | SDA | **yes** |
| 6 | 3 (SCL) | SCL | **yes** |
| 7 | 4 | !RESTORE | **yes** |
| 8 | 5 | SND_OUT (speaker) | **yes** |
| 9 | 6 | RGBOUT (LED strip) | **yes** |
| 10 | 7 | !INT (PCF8575) | – |
| 11 | 8 | !C64RES (done by the TL7705) | **yes** (Shift Lock reset, via J2 pin 2 to GP22, see section 8) |
| 12 | 9 | PWRLED | – |
| 13 | 10 | !EXROM | – |
| 14 | 16 | KSW_A15 | – |
| 15 | 14 | KSW_A14 | – |
| 16 | 15 | KSW_A13 | – |
| 17 | A0 | !SHORT_BRD | – |
| 18 | A1 | !P1 (Prev key) | **yes** |
| 19 | A2 | !P2 (Next key) | **yes** |
| 20 | A3 | A3 (J6 pin 4) | – |
| 21 | VCC | +5V | **yes** (5.0 V from the XL63070) |
| 22 | RST | – | – |
| 23 | GND | GND | yes (ground) |
| 24 | RAW | – | – |

### M1: PCF8575 module socket (2 × 10 + 1 × 5)

- Two long rows of 10 contacts (**row A** and **row B**) and a short row of 5 contacts (**row C**)
  across the end that **points to M2**.
- **Row A** is on the side **towards the middle of the keyboard**, **row B** towards the **right
  PCB edge**.
- In rows A and B, **pin 1 is the contact next to row C**, pin 10 the one at the other end.

| Pin | Row A | Row B | Row C |
|---|---|---|---|
| 1 | GND | GND | GND |
| 2 | +5V | +5V | +5V |
| 3 | COL7 (PA7) | ROW0 (PB0) | SDA |
| 4 | COL6 (PA6) | ROW1 (PB1) | SCL |
| 5 | COL5 (PA5) | ROW2 (PB2) | !INT |
| 6 | COL4 (PA4) | ROW3 (PB3) | |
| 7 | COL3 (PA3) | ROW4 (PB4) | |
| 8 | COL2 (PA2) | ROW5 (PB5) | |
| 9 | COL1 (PA1) | ROW6 (PB6) | |
| 10 | COL0 (PA0) | ROW7 (PB7) | |

On the PCF8575 module itself these contacts are called P17 … P10 (row A, pins 3–10) and P00 … P07
(row B, pins 3–10). Row C and the GND/+5V pins are not needed.

**Cross-check:** A10 (COL0) has continuity to pin 13 of Sven's J1, B3 (ROW0) to pin 12 of Sven's J1.

## 6. Wiring

A ribbon cable (or single wires) from **J1 of the carrier** to pin headers that plug into the
sockets **M1** and **M2** – no soldering on Sven's PCB.

| J1 carrier | Pico | Pico pin | Target on Sven's PCB | Signal | check against |
|---|---|---|---|---|---|
| 1 | GP0 | 1 | **M1 A10** | COL0 (PA0) | Sven's J1 pin 13 |
| 2 | GP1 | 2 | **M1 A9** | COL1 (PA1) | Sven's J1 pin 19 |
| 3 | GP2 | 4 | **M1 A8** | COL2 (PA2) | Sven's J1 pin 18 |
| 4 | GP3 | 5 | **M1 A7** | COL3 (PA3) | Sven's J1 pin 17 |
| 5 | GP4 | 6 | **M1 A6** | COL4 (PA4) | Sven's J1 pin 16 |
| 6 | GP5 | 7 | **M1 A5** | COL5 (PA5) | Sven's J1 pin 15 |
| 7 | GP6 | 9 | **M1 A4** | COL6 (PA6) | Sven's J1 pin 14 |
| 8 | GP7 | 10 | **M1 A3** | COL7 (PA7) | Sven's J1 pin 20 |
| 9 | GP8 | 11 | **M1 B3** | ROW0 (PB0) | Sven's J1 pin 12 |
| 10 | GP9 | 12 | **M1 B4** | ROW1 (PB1) | Sven's J1 pin 11 |
| 11 | GP10 | 14 | **M1 B5** | ROW2 (PB2) | Sven's J1 pin 10 |
| 12 | GP11 | 15 | **M1 B6** | ROW3 (PB3) | Sven's J1 pin 5 |
| 13 | GP12 | 16 | **M1 B7** | ROW4 (PB4) | Sven's J1 pin 8 |
| 14 | GP13 | 17 | **M1 B8** | ROW5 (PB5) | Sven's J1 pin 7 |
| 15 | GP14 | 19 | **M1 B9** | ROW6 (PB6) | Sven's J1 pin 6 |
| 16 | GP15 | 20 | **M1 B10** | ROW7 (PB7) | Sven's J1 pin 9 |
| 17 | GP16 | 21 | **M2 pin 7** | !RESTORE | Sven's J1 pin 3, R15 |
| 18 | GP17 | 22 | **M2 pin 18** | !P1 Prev key | R8 |
| 19 | GP18 | 24 | **M2 pin 19** | !P2 Next key | R9 |
| 20 | GP19 | 25 | **M2 pin 8** | SND_OUT speaker | R18 |
| 21 | GP20 | 26 | **M2 pin 5** | SDA (OLED) | J7 pin 2, R12 |
| 22 | – | – | *not connected (key position)* | | |
| 23 | GP21 | 27 | **M2 pin 6** | SCL (OLED) | J7 pin 1, R13 |
| – | GP26 | **31** | **M2 pin 9** | RGBOUT LED strip, *own wire from the Pico pin* | R16, J5 pin 2 |
| – | XL63070 OUT+ | – | **M2 pin 21** (VCC) | +5V | J7 pin 3, J5 pin 3 |
| – | GND | 38 | **M2 pins 3** and **23** | GND | J7 pin 4 |

**GP26 is not on J1** – the LED strip needs its own wire from Pico pin 31. Without it the strip
stays dark.

**The 5.0 V of the XL63070 go to Sven's PCB only, not back to VSYS of the Pico.**

### Why no level shifters are needed

- The pull-ups on Sven's PCB (RN1 47k on the rows, R8/R9/R15 10k on Prev/Next/RESTORE, R12/R13 on
  I²C) go to its 5.0 V. **GP0–GP22 of the RP2350 are 5 V tolerant**, and all lines on J1 are there.
- GP26 (LED strip) is not 5 V tolerant but is a pure output.
- The columns are only pulled low, never driven high.
- By the data sheet the 5 V tolerance only applies while the Pico has its 3.3 V – which is always the
  case in operation. For the short moments at power-up and power-down it is recommended to let the
  Pico switch the XL63070 on through its EN input (section 7, "5 V tolerance and power-up order").
- At 5 V the WS2812B wants at least 3.5 V on its data input by the data sheet; the Pico gives 3.3 V.
  That is enough for most strips (tested with Martin's). If a strip flickers, feed the first LED
  through a diode (1N4148) or add a 74AHCT125 as level shifter.

This is how it looks in Martin's keyboard: the XL63070 on the left, in the middle the carrier with
the Pico 2 W and the charger, the wires go into the sockets M1 and M2:

![Carrier wiring](images/carrier-wiring.jpg)

## 7. Power supply

```
LiPo ── TP4056 + DW01 ── J3 (jumper) ── D1 1N5817 ──┐
Cable from the Pico64 (J2 pin 3) ───── D2 1N5817 ──┼── VSYS (Pico pin 39) ── XL63070 IN   OUT 5.0 V ──> Sven's PCB (M2 pin 21)
USB on the Pico ────────────── diode on the Pico ──┘
                                                         XL63070 EN ── GP27 (Pico pin 32), 100 kΩ to GND
                                                                       (or without the sleep modification: 3V3, Pico pin 36)
```

This is the supply of the CBM2 PCB, unchanged. New is only the XL63070 on VSYS. Instead of the
jumper J3 a slide switch in the case can be connected, as in Martin's keyboard:

- The Pico measures its supply on VSYS. The display shows "Akku 3.92V 80%", "USB 4.78V" or
  "Kabel 4.70V"; CTRL + C= + F1 types it on the C64.
- Sven's PCB always gets a clean 5.0 V, also on the battery (3.3–4.2 V) and on the cable (about
  4.4 V behind the diodes). The TL7705 needs at least 4.55 V.
- Charging via the USB-C socket of the charger module. Set the charge current with resistor R3 on
  the module: 1.2 kΩ = 1 A (from about 1000 mAh), 2.4 kΩ = 0.5 A (e.g. 650 mAh).

**Check the XL63070 on its own before fitting it:** measure the output on a power supply or
battery, check the 5 V setting (solder bridge / jumper of the module), and measure again at about
3 V input. Only connect it to Sven's PCB at a safe 5.0 V – too much voltage destroys the 74HC chips
and can also damage the Pico through the pull-ups.

### 5 V tolerance and power-up order: XL63070 EN to GP27 (recommended)

> **In short:** in operation everything is fine. This is only about the milliseconds at power-up
> and power-down, and even then at most about 0.5 mA flow. If you have already built it without this
> change, there is no need to retrofit – but it is worth doing the next time the case is open.

According to the RP2350 data sheet (table "Absolute maximum ratings", voltage at FT pins), GPIO 0–25
tolerate up to 5.5 V – **but only while IOVDD (the Pico's 3.3 V) is present**. Without 3.3 V only
3.63 V are allowed there as well. Thanks to Sven Petersen for pointing this out.

So that the 5 V for Sven's PCB (and thus at the pull-ups) are only there while the Pico has its
3.3 V, the Pico switches the XL63070 on through its EN input:

1. On many XL63070 modules **EN is tied to VIN through a 10 kΩ resistor**. **Remove** this resistor
   (or cut the trace between EN and the resistor). Otherwise VIN feeds the Pico's 3.3 V rail through
   the resistor and EN stays high while switching off.
2. **Recommended (from firmware 0.2.8):** a wire from **EN** to **GP27, Pico pin 32**, and a
   **100 kΩ resistor from EN to GND**. The firmware switches the 5 V on right at start-up and off in
   the **sleep mode** – then the whole 5 V side is without power (sleep mode about **3.9 mA** instead
   of 16 mA at the battery). The 100 kΩ resistor keeps EN low while the Pico starts or is in BOOTSEL
   mode. GP27 is not 5 V tolerant, but EN only sees the Pico's 3.3 V.
   **Note:** firmware before 0.2.8 does not switch GP27 – there are no 5 V with it.
3. **Simpler, without switching off in the sleep mode:** a wire from **EN** to **3V3(OUT) of the Pico,
   pin 36** (not pin 37 3V3_EN). With the Pico off, its 3.3 V rail pulls EN to 0 V. The sleep mode
   works this way too, but the 5 V side stays on (about 16 mA).
4. Check: without the wire the module must **not** deliver 5 V any more. With the wire the 5 V come
   as soon as the Pico runs and go off with it.

Tested in Martin's keyboard: first with the wire to pin 36, then changed to GP27 + 100 kΩ. Measured
at the battery (multimeter): display on 62.7 mA, display off 52.8 mA, **sleep mode 3.9 mA** (with EN on
pin 36: 15.9 mA).

With EN on the Pico and C4 removed (or 100 µF), there are practically never 5 V at the pins while the Pico is off.
Without this change the current through the pull-ups (47 kΩ / 10 kΩ, at most about 0.5 mA) is small,
but the short moments at power-up and power-down are outside the data sheet.

GPIO 26–29 (ADC pins) are not 5 V tolerant. In this conversion only pure outputs are there (LED
strip, cable data, EN of the XL63070), no lines with pull-ups. All outputs to Sven's PCB work open-collector style: low
or high impedance, never driven high.

## 8. Cable to the Pico64

J2 of the carrier → J3 of the [Pico64 PCB V2](https://github.com/do2mad/pico64-keyboard), JST-XH
4 pins. **Pin 2 does not go to the Pico64** but to **M2 pin 11** of Sven's PCB:

| J2 pin | Function | goes to |
|---|---|---|
| 1 | data (keyboard GP28 via R1 330 Ω) | Pico64 J3 pin 1 (GP17) |
| 2 | **Shift Lock reset** (keyboard GP22) | **M2 pin 11** (`!C64RES`) on Sven's PCB – **not** to the Pico64 |
| 3 | power from the C64 (Pico64 VSYS → D2 → keyboard VSYS) | Pico64 J3 pin 3 |
| 4 | GND | Pico64 J3 pin 4 |

The easiest way is a small **adapter in the cable**: a wire from J2 pin 2 to M2 pin 11, pins 1, 3 and
4 straight on to the Pico64. No trace has to be cut on the carrier (built this way in Martin's
keyboard).

**Why:** at power-up the TL7705 on Sven's PCB clears the Shift Lock flip-flop (74HC74) through
`!C64RES`. Switched on again after a short break, its timing capacitor C7 is still charged, the reset
is too short and Shift Lock is set. So from firmware 0.2.9 the Pico pulls `!C64RES` low for 20 ms
through GP22 right after switching on the 5 V – Shift Lock is always off afterwards (also after
waking up from the sleep mode). Idea by Sven Petersen. On the cable the 5 V side comes up more slowly
after a longer break and the flip-flop may still flip afterwards – so from 0.2.10 the firmware checks
for 3 s and sends more pulses while Shift Lock is set (the LED lights up briefly at most). If pin 2 went to the Pico64, `!C64RES` would
be tied to GND there and Shift Lock would not work any more.

**Cable or battery is chosen in the menu "Betrieb"** (Kabel / Akku (Bluetooth)) – the cable is not
detected automatically. Pico64 firmware 0.13.1 or newer. With the cable, Bluetooth is off, the
keyboard is powered by the C64 and the latency is 3–5 ms.

**Check:** in operation M2 pin 11 (`!C64RES`) is at about **5 V** (pull-up R5). In the USB console
**`!rl`** pulls GP22 low for 5 s – the **Shift Lock LED must go off** then. If it stays at 0 V all the
time or the LED does not go off, the line does not arrive (Martin's keyboard: contact in socket M2 –
best solder the wire). `!l` shows the start log with the reset pulses.

## 9. First start

1. **Check the XL63070 on its own** (section 7).
2. **Flash the firmware:** hold BOOTSEL on the Pico, plug in USB, drag
   `c64-keyboard-pico-vX.Y.Z.uf2` from the [latest release](https://github.com/do2mad/c64-keyboard-pico/releases/latest)
   onto the drive `RP2350`.
3. **Check the cable without power:** measure every wire from J1 to its target in M1/M2 (column
   "check against" in section 6). 5.0 V and GND: no short. GP0–GP15 among each other: no
   continuity, except with a key pressed.
4. **Switch on** (jumper J3 or USB). The display shows the start screen, the speaker plays the
   start-up tune.
5. **Open a terminal** at 115200 baud, e.g. `screen /dev/cu.usbmodem* 115200`. Press every key: the
   key log shows its name (`d` switches it off and on, `!s` shows the status). Shift Lock must show
   "LSHIFT".
6. **Menu:** hold Prev + Next for 1 s. So that nothing gets typed into other windows while testing
   on the computer: "USB-Tastatur: Aus".
7. **Coupling:** hold C= + CTRL while switching on, hold the keyboard 10–40 cm from the C64 with the
   Pico64. It then types e.g. `gekoppelt 3f2a c64kbp v0.2.12 akku 3.92v 80%`.

## 10. Pico 2 W pin assignment

| Pico pin | Name | Function | | Pico pin | Name | Function |
|---|---|---|---|---|---|---|
| 1 | GP0 | COL0 | | 40 | VBUS | – |
| 2 | GP1 | COL1 | | 39 | VSYS | supply, XL63070 IN |
| 3 | GND | | | 38 | GND | GND to Sven's PCB |
| 4 | GP2 | COL2 | | 37 | 3V3_EN | – |
| 5 | GP3 | COL3 | | 36 | 3V3 | – |
| 6 | GP4 | COL4 | | 35 | ADC_VREF | – |
| 7 | GP5 | COL5 | | 34 | GP28 | cable data (J2 pin 1) |
| 8 | GND | | | 33 | GND | |
| 9 | GP6 | COL6 | | 32 | GP27 | EN of the XL63070 (recommended, 100 kΩ to GND) |
| 10 | GP7 | COL7 | | 31 | GP26 | LED strip |
| 11 | GP8 | ROW0 | | 30 | RUN | – |
| 12 | GP9 | ROW1 | | 29 | GP22 | Shift Lock reset (J2 pin 2 → M2 pin 11) |
| 13 | GND | | | 28 | GND | |
| 14 | GP10 | ROW2 | | 27 | GP21 | SCL (OLED) |
| 15 | GP11 | ROW3 | | 26 | GP20 | SDA (OLED) |
| 16 | GP12 | ROW4 | | 25 | GP19 | speaker |
| 17 | GP13 | ROW5 | | 24 | GP18 | Next key |
| 18 | GND | | | 23 | GND | |
| 19 | GP14 | ROW6 | | 22 | GP17 | Prev key |
| 20 | GP15 | ROW7 | | 21 | GP16 | RESTORE |

Pin 1 of the Pico is top left next to the USB socket (seen from above, USB at the top); the count
runs down the left side to 20 and up the right side to 40.

## 11. Kernal switching over the air (planned)

Kernal selection (RESTORE + Prev/Next), reset and EXROM reset of the original firmware act on lines
inside the C64. Without a cable to the keyboard, the Pico64 in the C64 has to do that:

- Pico64: **GP18–GP22 are free** and 5 V tolerant – enough for RESET, EXROM, A13, A14 and A15 to
  the Kernal adapter (like J2 of Sven's PCB, open-collector behaviour: low or high impedance only).
- Protocol: an additional command (Bluetooth and cable) "reset / EXROM reset / Kernal n".
- Nothing else is needed on the keyboard – RESTORE and Prev/Next are already on the Pico.
