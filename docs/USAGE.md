# User guide: C64 Keyboard Pico

*Deutsche Version: [BEDIENUNG.de.md](BEDIENUNG.de.md)*

This guide explains how to use the finished keyboard. How to build it is described in the
[conversion guide](CONVERSION.md). The texts on the display are German; the English meaning is given
in brackets.

![Display](images/display.jpg)

## Contents

1. [Switching on](#1-switching-on)
2. [The display](#2-the-display)
3. [Connecting to the C64](#3-connecting-to-the-c64)
4. [The Prev and Next keys](#4-the-prev-and-next-keys)
5. [The menu](#5-the-menu)
6. [All menu entries](#6-all-menu-entries)
7. [As USB keyboard on a computer](#7-as-usb-keyboard-on-a-computer)
8. [Battery](#8-battery)
9. [Key combinations at a glance](#9-key-combinations-at-a-glance)
10. [Troubleshooting](#10-troubleshooting)

## 1. Switching on

- **On the battery:** switch on with the switch (or jumper J3).
- **On USB:** plug the USB cable into the Pico – the keyboard then also runs without a battery.
- **On the cable to the Pico64:** the cable powers the keyboard from the C64.

The start screen appears and the speaker plays the start-up tune "Are you keeping up with the
Commodore?". The keyboard is ready right away, the tune plays in the background.

## 2. The display

In normal operation the display (0.91", 128 × 32 pixels) shows:

| Line | Content | Example |
|---|---|---|
| top, big | connection | `Pico64` (Bluetooth), `Kabel` (cable), `USB` |
| top right | | `1MHz.de` |
| third line | details | `Bluetooth 03ec` (coupled Pico64), `Ausgabe PC DE` (USB output) |
| bottom | power supply | `Akku 3.92V 80%` (battery), `USB 4.78V`, `Kabel 4.70V` |

Without a connection, the top line shows `Suche Pico64 ...` (searching) or `keine Verbindung`
(no connection) in small letters.

**Messages** (e.g. after pressing Prev/Next) appear in big letters for 2 seconds, then the start
screen returns.

**Display off:** after the set time without a key press the display switches off (default 30 s) to
save power. Any key switches it on again – the key press still goes to the C64 as usual.

With a 0.96" or 1.3" display (128 × 64) the start screen also shows the LED effect, the function of
the Prev/Next keys and the firmware version.

## 3. Connecting to the C64

A [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) sits inside the C64. The keyboard
connects to it in two ways:

- **Bluetooth:** just switch on. The keyboard looks for its Pico64 and connects by itself, no PIN.
  The display then shows `Pico64`.
- **Cable:** plug the 4-pin cable into J2 of the keyboard and J3 of the Pico64. Bluetooth switches
  off and the keyboard reacts as fast as a built-in one (3–5 ms).

### Coupling: binding the keyboard to one C64

The keyboard remembers **one** Pico64 and from then on only connects to that one – important when
several C64 with a Pico64 are in the room.

1. **Hold C= and CTRL while switching on.** Or choose "Bluetooth" in the menu (see below). A new
   keyboard couples by itself on the first start.
2. The display shows `Koppeln: nah an C64` (coupling: close to the C64), the Pico LED flashes fast.
3. Hold the keyboard **10–40 cm from the C64** you want – closer with the case closed.
4. After a few seconds the display shows `Gekoppelt Pico64 03ec` (coupled), and the C64 screen shows
   e.g. `gekoppelt 03ec c64kbp v0.2.7 akku 3.92v 80%`. The four characters after "gekoppelt" identify
   the Pico64.

From then on the distance does not matter. Also after switching off and on, the keyboard only
connects to this Pico64.

## 4. The Prev and Next keys

The two keys below the space bar have two jobs:

**In normal operation**, depending on the menu setting "Prev/Next":

| Setting | Prev | Next |
|---|---|---|
| **LED-Effekt** (default) | previous LED effect | next LED effect |
| **Emulator** | VICE: Alt+8 (attach disk), MiSTer: F12 (menu) | VICE: Alt+C (attach cartridge), MiSTer: F12 |

With the LED strip off, Prev and Next do nothing in LED mode. The emulator keys only work while the
keyboard is connected to a computer via USB.

**Holding both for 1 second** opens the menu.

## 5. The menu

**Open:** hold Prev and Next together for **1 second**. A short beep confirms.

The display then shows:

```
 Menue 3/15            ← entry number of total
 LED-Effekt            ← name of the entry
 ▶ 1 Regenbogen 1      ← current value
 Next:Punkt Prev:Wert  ← help (Next: entry, Prev: value)
```

**Operate** – with Prev and Next only:

| Key | Action |
|---|---|
| **Next** short | to the **next** entry |
| **Next** held (from 0.7 s) | to the **previous** entry, repeats while held |
| **Prev** short | **next** value (+) |
| **Prev** held (from 0.7 s) | **previous** value (−), repeats while held |

**Close:** hold Prev and Next together for **1 second**, or confirm the last entry "Ende" (end) with
Prev. After 60 seconds without Prev/Next the menu closes by itself. Closing saves everything, the
display briefly shows "Gespeichert" (saved). The settings survive switching off and firmware updates.

**While the menu is open, the keyboard keeps typing on the C64 as usual.**

## 6. All menu entries

| No. | Entry | Values (default bold) | Meaning |
|---|---|---|---|
| 1 | Prev/Next | **LED-Effekt** · Emulator | what the keys do in normal operation (section 4) |
| 2 | LED-Streifen (LED strip) | **Aus** (off) · Ein (on) · Auto | Auto = only with USB or cable power, off on the battery |
| 3 | LED-Effekt | **1** … 9 | 1–3 rainbow fast / medium / slow, 4–9 wave red, green, blue, magenta, yellow, cyan |
| 4 | LED-Helligkeit (brightness) | 8 · 16 · **32** · 64 · 128 | higher = brighter and more current |
| 5 | LED-Anzahl (number of LEDs) | 1 … 60, **23** | number of LEDs on the strip |
| 6 | USB-Tastatur (USB keyboard) | **Ein** · Aus (Konsole) | off = no keys to the computer, only the console on USB |
| 7 | USB-Ausgabe (USB output) | **MiSTer** · PC DE · PC US · Mac DE · Mac US · VICE | what the USB keyboard is made for (section 7) |
| 8 | Ton (sound) | **Ein** · Aus | all speaker sounds |
| 9 | Startmelodie (start tune) | **Jingle** · kurz (short) | plays as a preview when changed |
| 10 | Display aus (display off) | 10 s · **30 s** · 45 s · 1 min · 1.5 min · 2 min · 3 min · 5 min · nie (never) | switch-off time without a key press |
| 11 | Display | keins (none) · **0.91" 128x32** · 0.96" 128x64 · 1.3" SH1106 | display type, applied when the menu closes |
| 12 | Display drehen (turn display) | **nein** · ja | turned by 180° if the display is mounted the other way round |
| 13 | Bluetooth | neu koppeln (couple again), shows the coupled Pico64 | Prev = couple again (section 3), the menu closes |
| 14 | Info | firmware version | display only |
| 15 | Ende (end) | speichern (save) | Prev = close the menu |

**LED strip on the battery:** a WS2812B strip draws about 1 mA per LED even when dark, much more when
lit. For a long battery life choose "Auto" or unplug the strip.

## 7. As USB keyboard on a computer

Connect the keyboard's Pico via USB to a Mac, PC, Raspberry Pi or MiSTer. As long as there is no
connection to a Pico64, it works there as a normal USB keyboard.

Choose the output for the target system in the menu ("USB-Ausgabe") or with **RESTORE + function
key**:

| Keys | Output | Notes |
|---|---|---|
| RESTORE + F1 | **MiSTer**, C64 core | RESTORE alone = F11 |
| RESTORE + F2 (SHIFT + F1) | **VICE**, positional | RESTORE = F12, hold RESTORE 1.5 s = soft reset, 3 s = hard reset (with a beep) |
| RESTORE + F3 | PC, German layout | types what is printed on the key |
| RESTORE + F5 | PC, US layout | |
| RESTORE + F7 | Mac, German layout | |
| RESTORE + F8 (SHIFT + F7) | Mac, US layout | |

In VICE choose the positional keymap for a German PC layout.

**While programming or testing**, keys landing on the computer get in the way – set
"USB-Tastatur: Aus" in the menu. Only the console (115200 baud) with the key log stays on USB.

## 8. Battery

- **Charging:** via the USB-C socket of the charger module; its LED shows the charging.
- **Display:** bottom line, e.g. `Akku 3.81V 53%`. Fully charged is about 4.1–4.2 V.
- **Query on the C64:** CTRL + C= + F1 types version and supply, e.g. `c64kbp v0.2.7 akku 3.92v 80%`.
- **Run time** with 5000 mAh (measured): about 73 h with display, 83 h with the display off, without
  LED strip. Much less with the LED strip, see [README](../README.md#power-consumption).

## 9. Key combinations at a glance

| Keys | Action |
|---|---|
| hold Prev + Next 1 s | open / close the menu |
| Prev / Next | LED effect − / + or emulator keys |
| hold C= + CTRL while switching on | couple again |
| CTRL + C= + F1 | type version and battery level on the C64 |
| RESTORE + F1 / F2 / F3 / F5 / F7 / F8 | choose the USB output (USB only) |
| hold RESTORE 1.5 s / 3 s | soft / hard reset in VICE (USB output VICE only) |

Shift Lock latches like on the original and acts like a held SHIFT.

## 10. Troubleshooting

| Problem | Solution |
|---|---|
| The keyboard does not connect | Is the Pico64 switched on? Is the keyboard coupled to another Pico64? Then couple again (C= + CTRL while switching on). |
| Keys land on the computer instead of the C64 | The keyboard is on USB without a connection to the Pico64. Switch on the Pico64 or set "USB-Tastatur: Aus". |
| The LED strip stays dark | Menu "LED-Streifen: Ein" (not "Auto" on the battery). Is GP26 wired to M2 pin 9? |
| Prev/Next do nothing | Intended in LED mode with the strip off. In emulator mode only on USB. |
| The display stays dark | Display time elapsed: press a key. Otherwise check the menu entry "Display" (type). |
| The display is upside down | Menu "Display drehen: ja". |
| No sound | Menu "Ton: Ein". |

Questions and experiences are welcome in the [1MHz.de](https://1mhz.de) forum (German).
