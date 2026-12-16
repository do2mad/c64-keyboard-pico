# C64 Keyboard Pico

*Deutsche Version: [README.de.md](README.de.md)*

Firmware and conversion guide that turn the [C64 Keyboard](https://github.com/svenpetersen1965/C64-Keyboard)
by **Sven Petersen** (standard version, Rev. 2) into a **wireless C64 keyboard**. A
**Raspberry Pi Pico 2 W** on a [CBM2 Keyboard PCB](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware)
(with charger, battery and cable socket) replaces the Pro Micro and the PCF8575. Sven's PCB stays as it is.

```
C64 Keyboard ──J1 cable──> Pico 2 W (CBM2 PCB) ──Bluetooth or cable (J2)──> Pico64 in the C64
                                    └────────────────USB─────────────────> MiSTer / PC / Mac / VICE
```

![C64 Keyboard with Pico 2 W](docs/images/top.jpg)

> **Status v0.2.16:** built and tested on Martin's keyboard: Bluetooth to the Pico64 with coupling,
> USB keyboard, display with menu, speaker, LED strip, battery with sleep mode. Tried with two keyboards and two
> C64 with a Pico64 side by side: profiles and switching work.

| | |
|---|---|
| ![Inside](docs/images/inside.jpg) | ![Back](docs/images/back.jpg) |
| Inside: carrier with Pico 2 W and charger, XL63070 (left), 5000 mAh battery, switch and sockets led to the outside | Back: socket for the cable to the Pico64, LED strip connector, on/off switch, USB of the Pico 2 W, USB-C for charging |
| ![Display](docs/images/display.jpg) | ![Message on the C64](docs/images/display-messages.jpg) |
| Display: connected to Pico64 `03ec`, battery level | On the C64: message after coupling and CTRL + C= + F1 |

![LED strip demo](docs/images/led-demo.jpg)

*For a demo, a short WS2812B strip on the connector at the back (rainbow effect). On the battery the strip is off by
default, see the menu "LED-Streifen" and [power consumption](#power-consumption).*

## Features

- **Bluetooth** to a [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) (or BT-64 / Blue-64) – no PIN, **coupled to exactly one Pico64**
- **Cable** to the Pico64 (J2 of the CBM2 PCB → Pico64 J3, pin 2 to M2 pin 11 instead of the Pico64): 3–5 ms
  latency, powered by the C64, Bluetooth off – choose "Betrieb: Kabel" in the menu
- **Shift Lock** always off after switching on (from 0.2.9: reset pulse through GP22 on `!C64RES`)
- **USB keyboard** for MiSTer (C64 core), PC and Mac (German / US) and **VICE** (positional)
- **Battery** (LiPo + TP4056 charger on the CBM2 PCB) with voltage display, power saving and
  **sleep mode** (from 0.2.8: after 10 min without keys, with a warning tone; any letter key wakes it)
- Still used from Sven's PCB: **Prev/Next keys**, **speaker**, **LED strip** (off by default),
  **OLED display** (0.91" / 0.96" / 1.3"), Shift Lock, TL7705 – the PCB keeps running on 5 V from a
  buck-boost module (XL63070)
- **Config menu** on the display, worked with Prev/Next while you keep typing on the C64
- Start-up tune "Are you keeping up with the Commodore?" like the original firmware

## Usage

In detail with all menu entries: **[user guide](docs/USAGE.md)**

| Keys | Action |
|---|---|
| Prev / Next | LED effect − / + (only while the LED strip is lit), or emulator keys (see menu) |
| hold Prev + Next 1 s | open / close the menu |
| CTRL + C= + F1 | types version and supply, e.g. `c64kbp v0.2.12 akku 3.92v 80%` |
| CTRL + C= + F7 | sleep right now (on the battery), a letter key wakes it up |
| CTRL + C= + F3 / F5 | the Pico64's info / kernal switching on-off (Pico64 0.15.0 or newer) |
| RESTORE + 1 … 8, hold RESTORE | choose a kernal, reset / hard reset (Pico64 0.15.0 or newer, if switched on there); from 0.2.13 the display also shows RESTORE + digit, while held it beeps at the reset (Pico64 0.15.1: after a good 3 s) and the hard reset |
| **CTRL + F1 … F8** short | play your own text (from 0.2.13, F2/F4/F6/F8 with SHIFT) |
| **hold CTRL + F key 2 s** | record a text: then type as usual (it goes to the C64 as always), end with CTRL + F key; 8 texts of 500 keys each |
| **hold RESTORE + Prev / Next**, let go of RESTORE | kernal back / forward with its name on the display (from 0.2.12, menu "Kernal"), on USB with VICE Alt+8 / Alt+C |
| hold RESTORE + **Next / Prev** (menu "Kernal" = Aus) | **C64 Ultimate** with the Pico64 0.15.3: menu / freeze (from 0.2.14) |
| C= + CTRL while switching on | couple one more Pico64 (up to 4, see below) |
| **C= + Next / Prev**, or **hold C= 1.5 s, then + / −** | to the next / previous coupled C64 that is on – its profile comes along (from 0.2.15) |
| **hold C= 1.5 s, then 1 / 2 / 3** | choose the F-key set, every C64 keeps its own (from 0.2.16) |
| RESTORE + F1 / F2 / F3 / F5 / F7 / F8 | USB output: MiSTer / VICE / PC DE / PC US / Mac DE / Mac US |

**In the menu** only Prev and Next are used – the keyboard keeps typing on the C64 meanwhile.
The menu texts are German.

| Key | Action |
|---|---|
| Next short | next entry |
| Next held (from 0.7 s, repeats) | entry before |
| Prev short | value + |
| Prev held (from 0.7 s, repeats) | value − |
| Prev + Next 1 s, "Ende" | close and save (also after 60 s without Prev/Next) |

| Menu entry | Values |
|---|---|
| Prev/Next | **LED-Effekt** · Emulator (VICE: Alt+8 disk / Alt+C cartridge, MiSTer: F12 menu) |
| LED-Streifen (LED strip) | **Aus** (off) · Ein (on) · Auto (only with USB or cable power) |
| LED-Effekt | 1–3 rainbow (fast … slow), 4–9 wave red / green / blue / magenta / yellow / cyan |
| LED-Helligkeit, LED-Anzahl | brightness 8–128, number of LEDs 1–60 (default 32, 23) |
| USB-Tastatur | **Ein** · Aus (only the console on USB, e.g. while programming) |
| USB-Ausgabe | MiSTer · PC DE · PC US · Mac DE · Mac US · VICE |
| Ton (sound) | **Ein** · Aus |
| Startmelodie | **Jingle** · kurz (short) |
| Display aus (display off) | after 10 s · **30 s** · 45 s · 1 min · 1.5 min · 2 min · 3 min · 5 min · never |
| Ruhemodus (sleep mode) | after 5 min · **10 min** · 20 min · 30 min · never (battery only) |
| Ruhemodus-Toene (sleep tones) | **Ein** · Aus (warning, sleep, wake-up tones, independent of "Ton") |
| Betrieb (operation) | **Akku (Bluetooth)** (battery) · Kabel (cable) |
| Kernal | **Aus** (off) · Liste 1 · Liste 2 · Liste 3 (list), each with 8 or 7 kernals (7 = C64C switch, Pico64 0.15.1 or newer with `!km7`) |
| Kernal-Namen (kernal names) | 8 names per list, typed on the keyboard (up to 12 characters) |
| F-Texte (F-key texts) | Prev chooses F1 … F8, RETURN starts recording, SHIFT + CLR/HOME empties it |
| F-Satz (F-key set) | Prev chooses set 1–3, type the name (up to 10 characters) |
| Display | none · **0.91" 128x32** · 0.96" 128x64 · 1.3" SH1106 |
| Display drehen | turned 180°: no · yes |
| Bluetooth | couple one more Pico64 |
| Profil-Name (profile name) | Prev chooses P1 … P4 / Kabel, type the name (up to 10 characters) |
| Profil loeschen (delete profile) | Prev chooses, RETURN forgets that Pico64 and its settings |
| Info | firmware version |

**VICE:** RESTORE alone = F12 (RESTORE), hold 3 s = soft reset (Alt+F9), 5 s = hard reset
(Alt+F12) – with a beep, RESTORE + Prev / Next = Alt+8 (disk) / Alt+C (cartridge), like the original firmware. Choose the positional keymap for a German PC
layout in VICE.

## Power consumption

Measured by Martin at the battery (5000 mAh), keyboard connected via Bluetooth:

| Mode | Current | Run time with 5000 mAh (approx.) |
|---|---|---|
| display off, no LED strip | 53–54 mA | 83 h |
| display on, no LED strip | 60–62 mA | 73 h |
| LED strip plugged in, LEDs off | 92 mA | 49 h |
| LEDs on (23 LEDs, brightness 32) | up to 160 mA | 28 h |
| **sleep mode** with EN of the XL63070 on GP27 ([conversion](docs/CONVERSION.md#7-power-supply)) | 3.9 mA | about 7 weeks |
| sleep mode with EN on 3V3 (pin 36) | 15.9 mA | about 2 weeks |

A WS2812B strip draws about 1 mA per LED even when dark – on the battery it is worth unplugging it.

## Coupling and profiles

The keyboard remembers **up to 4 Pico64** (from 0.2.15) and only connects to those – at any distance,
even with several Pico64 in the room. Several of them on: it takes the strongest signal.

1. **Hold C= + CTRL while switching on**, or choose "Bluetooth: Pico64 dazu koppeln" in the menu. A
   new keyboard couples by itself on the first start. The coupled ones stay; with 4 the new one
   replaces the one not used longest.
2. Hold the keyboard **10–40 cm from the C64** you want (closer with the case closed). The display
   shows "Koppeln: nah an C64", the Pico LED flashes fast. Only a Pico64 close by is taken, the
   strongest one wins.
3. Coupled: the display shows "Gekoppelt Pico64 3f2a", and the C64 shows e.g.
   `gekoppelt 3f2a c64kbp v0.2.12 akku 3.92v 80%` (address, firmware, supply).

This prevents mix-ups but is no lock: the app or other devices can still connect to the Pico64.

**Profiles:** every coupled Pico64 has its own settings – kernal (off / list, 7 or 8, current),
Prev/Next and LED strip. They are loaded on connecting, the display shows e.g. `Profil C64U`. The
cable has a profile of its own. Display, sound, sleep, "Betrieb" and the kernal names are the same
for all. A keyboard coupled before 0.2.15 keeps its Pico64 as profile 1 with its settings.

**Switching while on:** **C= + Next / Prev**, or **hold C= alone 1.5 s, then + / −** (+ and − do not
reach the C64 then). The keyboard searches for about 1.5 s and takes the next coupled Pico64 that
is on. Names and deleting: menu "Profil-Name" / "Profil loeschen", or the
[settings page](https://1mhz.de/Pico64/konsole.html) ("C64 & Profile").

## Conversion

Step by step with all connections, pin numbers and the position of every contact in the sockets:
**[docs/CONVERSION.md](docs/CONVERSION.md)** (German: [docs/UMBAU.de.md](docs/UMBAU.de.md))

In short: pull out the Pro Micro and the PCF8575 module. The Pico 2 W sits on a **CBM2 Keyboard
PCB** (carrier); its 23-pin header J1 is cabled to the empty sockets M1 and M2 of Sven's PCB – no
soldering on Sven's PCB. An **XL63070** (buck-boost) makes 5.0 V from VSYS for Sven's PCB, so the
TL7705 stays.

| J1 carrier | Pico | Pico pin | Sven's PCB | Signal |
|---|---|---|---|---|
| 1–8 | GP0–GP7 | 1, 2, 4, 5, 6, 7, 9, 10 | M1 row A pin 10 … 3 | COL0–COL7 |
| 9–16 | GP8–GP15 | 11, 12, 14, 15, 16, 17, 19, 20 | M1 row B pin 3 … 10 | ROW0–ROW7 |
| 17 | GP16 | 21 | M2 pin 7 | RESTORE |
| 18 / 19 | GP17 / GP18 | 22 / 24 | M2 pin 18 / 19 | Prev / Next |
| 20 | GP19 | 25 | M2 pin 8 | speaker |
| 21 / 23 | GP20 / GP21 | 26 / 27 | M2 pin 5 / 6 | SDA / SCL (OLED) |
| – | GP26 | 31 | M2 pin 9 | LED strip (own wire) |
| – | XL63070 5.0 V / GND | – / 38 | M2 pin 21 / pins 3 + 23 | +5V / GND |

Pin 22 of the carrier's J1 is not connected. On the carrier itself: GP22 = Shift Lock reset (J2 pin 2
→ M2 pin 11 `!C64RES`), GP27 = EN of the XL63070 (5 V on/off, sleep mode) and GP28 = cable data (J2 to
the Pico64).

## Firmware

Easiest on the **[flash page](https://1mhz.de/Pico64/)** right from Chrome or Edge (device "C64
Keyboard Pico"). Or copy `c64-keyboard-pico-vX.Y.Z.uf2` from the
[latest release](https://github.com/do2mad/c64-keyboard-pico/releases/latest) to the Pico: hold
BOOTSEL, plug in USB, drag the file onto the drive `RP2350`. The menu settings are kept across updates.

Build it yourself (Pico SDK 2.2.0, Arm GNU Toolchain 12 or newer):

```sh
cd firmware && mkdir build && cd build
cmake -DPICO_SDK_PATH=/path/to/pico-sdk ..
make -j
```

**Settings in the browser (from 0.2.13):** [1mhz.de/Pico64/konsole.html](https://1mhz.de/Pico64/konsole.html)
– plug the keyboard in via USB, “Connect” (Chrome / Edge). All menu entries, kernal names and texts
by clicking, plus the console with an explained command list.

USB console (115200 baud): `d` key log, `!s` status, `!r` Bluetooth search again, `!v` voltage,
`!u` / `!u0`…`!u5` USB output, `!m` texts, `!?` all settings as data lines, `!=<key> <value>` set one
setting (for the browser page).

## Links

| | |
|---|---|
| **C64 Keyboard** by Sven Petersen (PCB, original firmware) | https://github.com/svenpetersen1965/C64-Keyboard |
| **Pico64 Keyboard** (adapter in the C64, the other end for Bluetooth and cable) | https://github.com/do2mad/pico64-keyboard |
| **Flash page** (flash the firmware right from the browser) | https://1mhz.de/Pico64/ |
| **CBM2 Keyboard** (carrier PCB) | https://github.com/do2mad/cbm2-keyboard |
| User guide · conversion guide | [docs/USAGE.md](docs/USAGE.md) · [docs/CONVERSION.md](docs/CONVERSION.md) |

## Forum

Questions and experiences are welcome in the [1MHz.de](https://1mhz.de) forum (German).

## Credits

Hardware: **Sven Petersen**, [C64-Keyboard](https://github.com/svenpetersen1965/C64-Keyboard).
The firmware is based on [CBM2 Keyboard](https://github.com/do2mad/cbm2-keyboard) and
[Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard).

## License

Firmware and documentation: MIT, see [LICENSE](LICENSE); third-party notes in [NOTICE](NOTICE).
The PCB belongs to Sven Petersen's project and is under its license.
