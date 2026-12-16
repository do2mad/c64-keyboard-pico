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
| top, big | connection | `Pico64` (Bluetooth or cable), `USB` |
| top right | | `1MHz.de` |
| third line | details | `Bluetooth 03ec` (coupled Pico64), `Kabelverbindung` (cable), `Ausgabe PC DE` (USB output) |
| bottom | power supply | `Akku 3.92V 80%` (battery), `USB 4.78V`, `Kabel 4.70V` |

Without a connection, the top line shows `Suche Pico64 ...` (searching) or `keine Verbindung`
(no connection) in small letters.

**Messages** (e.g. after pressing Prev/Next) appear in big letters for 2 seconds, then the start
screen returns.

**Display off:** after the set time without a key press the display switches off (default 30 s) to
save power. Any key switches it on again – the key press still goes to the C64 as usual.

With a 0.96" or 1.3" display (128 × 64) the start screen also shows the LED effect, the function of
the Prev/Next keys and the firmware version.

**With the kernal choice on** (menu "Kernal", section 4) the kernal name stands big at the top, below
it small the connection (`Pico64 BT 03ec  1MHz.de`) and `K1 Liste 1` with the battery level.

## 3. Connecting to the C64

A [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) sits inside the C64. The keyboard
connects to it in two ways:

- **Bluetooth:** just switch on. The keyboard looks for its Pico64 and connects by itself, no PIN.
  The display then shows `Pico64`.
- **Cable:** plug the 4-pin cable (with the adapter, see the [conversion guide](CONVERSION.md#8-cable-to-the-pico64))
  into J2 of the keyboard and J3 of the Pico64 and choose **"Betrieb: Kabel"** in the menu. Bluetooth
  is then off and the keyboard reacts as fast as a built-in one (3–5 ms). The display shows `Pico64`
  and below it `Kabelverbindung`. Back to the battery: "Betrieb: Akku (Bluetooth)".

### Coupling: binding the keyboard to certain C64

The keyboard remembers **up to 4 Pico64** (from 0.2.15) and only connects to those – important when
several C64 with a Pico64 are in the room. With several of them on it takes the strongest signal.

1. **Hold C= and CTRL while switching on.** Or choose "Bluetooth" in the menu (see below). A new
   keyboard couples by itself on the first start. The coupled ones stay; with 4 the new one replaces
   the one not used longest.
2. The display shows `Koppeln: nah an C64` (coupling: close to the C64), the Pico LED flashes fast.
3. Hold the keyboard **10–40 cm from the C64** you want – closer with the case closed.
4. After a few seconds the display shows `Gekoppelt Pico64 03ec` (coupled), and the C64 screen shows
   e.g. `gekoppelt 03ec c64kbp v0.2.12 akku 3.92v 80%`. The four characters after "gekoppelt" identify
   the Pico64.

From then on the distance does not matter. Also after switching off and on, the keyboard only
connects to the coupled Pico64.

### Profiles: every C64 with its own settings (from 0.2.15)

Every coupled Pico64 has its own **profile**. On connecting the keyboard loads it, the display shows
e.g. `Profil C64U` and `Kernal aus`. So the C64U has "Kernal = Aus", the C64C the list with 7 kernals
and the breadbin the one with 8 – without changing anything.

- **In the profile:** kernal (off / list, 7 or 8, current kernal), Prev/Next, LED strip (on/off,
  effect, brightness). **The same for all:** display, sound, sleep, "Betrieb", LED count, kernal
  names and USB.
- A new profile starts with the settings in use. The cable has a profile of its own.
- A keyboard coupled before 0.2.15 keeps its Pico64 as profile 1 with all its settings.
- **Name:** menu "Profil-Name" – Prev chooses P1 … P4 / Kabel, then type the name (up to 10
  characters). The home screen then shows `BT C64U` instead of the address.
- **Delete:** menu "Profil loeschen" – Prev chooses, RETURN forgets the Pico64 and its settings.
- Also on the [settings page](https://1mhz.de/Pico64/konsole.html) under "C64 & profiles".

### Switching to another C64 (from 0.2.15)

| Keys | Action |
|---|---|
| **hold C= + Next** | to the next C64 |
| **hold C= + Prev** | to the previous C64 |
| **hold C= alone 1.5 s**, then **+** / **−** | next / previous C64 (the display shows "C64 wechseln") |

The keyboard disconnects, searches for about 1.5 s for the coupled Pico64 and takes the next one in
the order P1 → P4 that is on. Those switched off are skipped; with no other one on it connects to the
old one again. + and − do not reach the C64. Bluetooth only.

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

### Switching the kernal: RESTORE + Prev / Next

With a kernal switch in the C64 and the [Pico64 0.15.0 or newer](https://github.com/do2mad/pico64-keyboard#kernal-switching-and-reset)
(its kernal function switched on) the keyboard chooses the kernal – like Sven Petersen's original
firmware:

1. Choose a list in the menu "Kernal" (list 1–3, 8 names each, see "Kernal-Namen").
2. **Hold RESTORE**, within a second tap **Prev** (back) or **Next** (forward) – also several times.
   The display shows `Kernal 4 ?` and the name while RESTORE is held.
3. **Let go of RESTORE:** only now the Pico64 switches the kernal, with a reset – once, however many
   steps.

So that this cannot happen while typing, RESTORE is always needed. RESTORE alone stays RESTORE: a short
press goes to the C64 on release (RUN/STOP + RESTORE works), held longer than a second it goes through
(holding it = reset / hard reset on the Pico64). The keyboard only knows the kernal it chose itself.

**On USB with VICE** RESTORE + Prev / Next means **Alt+8** (disk) / **Alt+C** (cartridge), with MiSTer
**F12** – also like Sven's firmware.

From 0.2.13 the display also shows the choice with **RESTORE + 1 … 8**. Holding RESTORE, the keyboard
beeps when the Pico64 does the reset (Pico64 0.15.1: 1 s held back + 2 s = a good 3 s), and twice at
the hard reset (2 s later). For the **C64C switch** (7 kernals, Pico64 `!km7`) choose the list with
"7 Kernal" in the menu "Kernal" – Prev / Next then wrap at 7.

### C64 Ultimate: RESTORE + Next / Prev = menu / freeze (from 0.2.14)

With the [Pico64 0.15.3 or newer](https://github.com/do2mad/pico64-keyboard#c64-ultimate-c64u-from-0152)
in a **C64 Ultimate**, it works that machine's buttons. Like Sven Petersen's firmware:

| Keys | C64U |
|---|---|
| hold RESTORE + **Next** | menu |
| hold RESTORE + **Prev** | freeze |
| RESTORE + M / F / P | menu / freeze / power off |
| hold RESTORE 2 s | reset (with a beep) |

- Set the menu **"Kernal" to "Aus"** (off). Otherwise the keyboard holds RESTORE back for 1 s for the
  kernal choice, and RESTORE + Prev / Next switches the kernal instead of menu / freeze.
- The keyboard sends RESTORE + M or RESTORE + F to the Pico64; the display shows "C64U Menue" or
  "C64U Freeze". After that (and after RESTORE + M / F / P) there is no beep and no "Reset" message for
  that press – the Pico64 then does no reset either.
- With RESTORE alone held long, "Hard-Reset" still shows after 4 s; the Pico64 does not do one in the C64U.

### Your own texts: CTRL + F1 … F8

From 0.2.13 the keyboard keeps **8 texts** of 500 keys each (with SHIFT, CTRL and C=, so RETURN,
cursor keys, colours and graphic characters too):

- **CTRL + F1 / F3 / F5 / F7** short, with SHIFT **F2 / F4 / F6 / F8**: play the text.
- **Hold CTRL + F key 2 s:** record into this key (beep, display "Aufnahme"). Then type as usual –
  everything goes to the C64 as always. **CTRL + F key** ends and stores it.
- Or in the menu "F-Texte": Prev chooses the key, RETURN starts recording.
- When playing, SHIFT (CTRL, C=) goes down 25 ms before the key and up again after it, like typing by
  hand (from 0.2.16 – before, the C64U sometimes got "lo" instead of "lO").
- While loading the C64 does not scan the keyboard – for "load, then LIST" use the keyboard buffer:
  record `poke631,76:poke632,201:poke633,13:poke198,3:lO"$",8` + RETURN as a text.
- Console: `!m` list, `!m1 text` set (`|` = RETURN), `!m1-` empty, `!mr1` / `!mp1`.
- The Pico64 0.15.1 or newer works the same way for the real C64 keyboard, with its own macros. The
  keyboard catches CTRL + F key itself, the Pico64 never gets it from it.

### F-key sets (from 0.2.16)

There are **3 sets** of 8 texts each, e.g. one for BASIC, one for the assembler and one for games.
The texts you had are set 1.

- **Hold C= alone 1.5 s, then 1 / 2 / 3:** choose the set. The display shows e.g. `F-Satz 2 Turbo Ass`,
  the digit does not reach the C64.
- **Every C64 (profile) keeps its own set**, the cable too. Switch the C64 and its set comes along.
- Menu "F-Satz": Prev chooses the set, type the name on the keyboard (up to 10 characters).
- Recording, playing and emptying always work on the chosen set.
- Console: `!ms` list, `!ms2` choose set 2, `!mn2 Turbo Ass` name it.
- Settings page: set and name above the F keys; the backup takes all sets and loads each one back
  into a set of your choice – handy for handing finished sets to other keyboards.

## 5. The menu

**Open:** hold Prev and Next together for **1 second**. A short beep confirms.

The display then shows:

```
 Menue 3/20            ← entry number of total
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
| 11 | Ruhemodus (sleep mode) | nach (after) 5 min · **10 min** · 20 min · 30 min · nie (never) | on the battery: sleep after this time without keys (section 8) |
| 12 | Ruhemodus-Toene (sleep tones) | **Ein** · Aus | warning, sleep and wake-up tones – independent of "Ton", switched off only here, on purpose |
| 13 | Betrieb (operation) | **Akku (Bluetooth)** (battery) · Kabel (cable) | link to the Pico64; cable: Bluetooth off, no sleep after time (section 3) |
| 14 | Kernal | **Aus** (off) · Liste 1, 8 Kernal · … · Liste 3, 7 Kernal (list) | kernal choice with RESTORE + Prev / Next, which name list applies and how many kernals (7 = C64C switch on the Pico64 with `!km7`, from 0.2.13; section 4) |
| 15 | Kernal-Namen (kernal names) | e.g. `L1 K3:JiffyDOS_` | Prev = choose kernal 1–8, **type the name on the keyboard** (up to 12 characters, DEL deletes, SHIFT + CLR clears); while this entry is shown nothing goes to the C64. For the chosen list ("Aus": list 1), saved when the menu closes |
| 16 | F-Texte (F-key texts) | e.g. `CTRL+F1 9 Tasten` | Prev = choose F1 … F8, RETURN = start recording (the menu closes), SHIFT + CLR/HOME = empty it (section 4) |
| 17 | F-Satz (F-key set) | e.g. `Satz 2 Turbo Ass_` | Prev = choose set 1–3 (for this C64), **type the name on the keyboard** (up to 10 characters), from 0.2.16 |
| 18 | Display | keins (none) · **0.91" 128x32** · 0.96" 128x64 · 1.3" SH1106 | display type, applied when the menu closes |
| 19 | Display drehen (turn display) | **nein** · ja | turned by 180° if the display is mounted the other way round |
| 20 | Bluetooth | Pico64 dazu koppeln (couple one more) | Prev = couple one more Pico64 (section 3), the menu closes |
| 21 | Profil-Name (profile name) | e.g. `*P1 a3f1 C64U_` | Prev = choose the profile (P1–P4, Kabel; `*` = active), **type the name on the keyboard** (up to 10 characters) |
| 22 | Profil loeschen (delete profile) | e.g. `P2 7c20 ?` | Prev = choose, RETURN = forget the Pico64 and its settings |
| 23 | Info | firmware version | display only |
| 24 | Ende (end) | speichern (save) | Prev = close the menu |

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
| RESTORE + F2 (SHIFT + F1) | **VICE**, positional | RESTORE = F12, hold RESTORE 3 s = soft reset, 5 s = hard reset (with a beep), RESTORE + Prev / Next = Alt+8 / Alt+C |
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
- **Query on the C64:** CTRL + C= + F1 types version and supply (the cursor then stands at the start
  of the next line), e.g. `c64kbp v0.2.12 akku 3.92v 80%`.
- **Run time** with 5000 mAh (measured): about 73 h with display, 83 h with the display off, without
  LED strip. Much less with the LED strip, see [README](../README.md#power-consumption).
- **Battery low:** below 3.40 V the keyboard beeps twice and shows `Akku schwach` (battery low).
  Below 3.30 V it shows `Akku leer` (battery empty) and goes to sleep. This warning always sounds,
  also with "Ton: Aus".

### Sleep mode

With the display off you cannot see that the keyboard is still on. So that the battery does not run
flat, the keyboard goes to sleep **on the battery** after a set time without keys (menu "Ruhemodus",
default 10 minutes). Not on USB and not on the cable to the Pico64.

1. **1 minute before**, it beeps three times and the display shows `Ruhemodus in 1 Minute`. **30 seconds
   before**, once more. Any key cancels.
2. **Going to sleep:** falling tones, then the display, Bluetooth and the 5 V for Sven's PCB are off.
3. **Waking up:** press a **letter or digit key** (not just a very short tap). RESTORE, Prev and Next do
   not wake it. Rising tones, the display shows `Aufgewacht` (woke up), after 1–2 seconds the link to
   the Pico64 is back. The wake-up key itself does not go to the C64.

**Sleep right now:** CTRL + C= + F7.

**Current in the sleep mode** (measured): about **3.9 mA** with the recommended modification "EN on
GP27" (see the [conversion guide](CONVERSION.md#7-power-supply)), otherwise about 16 mA. With 5000 mAh a
forgotten keyboard lasts about 7 weeks or 2 weeks instead of 3 days.

The tones (warning, going to sleep, waking up) also sound with "Ton: Aus" – otherwise the warning
would be useless. To get rid of them, switch them off on purpose with "Ruhemodus-Toene: Aus".

## 9. Key combinations at a glance

| Keys | Action |
|---|---|
| hold Prev + Next 1 s | open / close the menu |
| Prev / Next | LED effect − / + or emulator keys |
| hold RESTORE + Prev / Next, let go of RESTORE | kernal back / forward (menu "Kernal" on, Pico64 0.15.0 or newer) |
| RESTORE + Prev / Next (USB, VICE / MiSTer) | Alt+8 / Alt+C or F12 |
| RESTORE + Next / Prev (kernal "Aus", Pico64 in a C64U) | menu / freeze (from 0.2.14) |
| hold C= + CTRL while switching on | couple one more Pico64 |
| C= + Next / Prev, or hold C= 1.5 s + **+** / **−** | next / previous C64 (from 0.2.15) |
| hold C= 1.5 s + **1** / **2** / **3** | choose the F-key set (from 0.2.16) |
| CTRL + C= + F1 | type version and battery level on the C64 |
| CTRL + C= + F7 | sleep right now (on the battery) |
| CTRL + C= + F3 | type the Pico64's info on the C64 (Pico64 0.15.0 or newer) |
| CTRL + C= + F5 | the Pico64's kernal switching on / off (Pico64 0.15.0 or newer) |
| RESTORE + 1 … 8 / hold RESTORE | choose a kernal / reset / hard reset (Pico64 0.15.0 or newer, switched on there; Pico64 0.15.1: a good 3 s / 5 s, with beeps) |
| CTRL + F1 … F8 short / held 2 s | play / record your own text (from 0.2.13) |
| letter / digit key | wake up from the sleep mode |
| RESTORE + F1 / F2 / F3 / F5 / F7 / F8 | choose the USB output (USB only) |
| hold RESTORE 3 s / 5 s | soft / hard reset in VICE (USB output VICE only) |

Shift Lock latches like on the original and acts like a held SHIFT.

## 10. Troubleshooting

| Problem | Solution |
|---|---|
| Nothing arrives over the cable | Menu "Betrieb: Kabel" chosen? Pico64 firmware 0.13.1 or newer? |
| The keyboard does not connect | Is the Pico64 switched on? Is this Pico64 coupled? Otherwise couple it too (C= + CTRL while switching on). Several on: C= + Next switches. |
| Keys land on the computer instead of the C64 | The keyboard is on USB without a connection to the Pico64. Switch on the Pico64 or set "USB-Tastatur: Aus". |
| The LED strip stays dark | Menu "LED-Streifen: Ein" (not "Auto" on the battery). Is GP26 wired to M2 pin 9? |
| Prev/Next do nothing | Intended in LED mode with the strip off. In emulator mode only on USB. |
| The keyboard does not react, display dark | Sleep mode: press a letter key. If the battery is empty, charge it. |
| Shift Lock is on after switching on | M2 pin 11 (`!C64RES`) must be at about 5 V in operation; in the USB console `!rl` pulls GP22 low for 5 s – the Shift Lock LED must go off then. Otherwise check the contact (Martin's keyboard: socket M2). `!l` shows the start log. |
| The display stays dark | Display time elapsed: press a key. Otherwise check the menu entry "Display" (type). |
| The display is upside down | Menu "Display drehen: ja". |
| No sound | Menu "Ton: Ein". |

Questions and experiences are welcome in the [1MHz.de](https://1mhz.de) forum (German).
