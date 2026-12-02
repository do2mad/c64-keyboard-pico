# Umbauanleitung: C64 Keyboard mit Pico 2 W

*English version: [CONVERSION.md](CONVERSION.md)*

Für das [C64 Keyboard](https://github.com/svenpetersen1965/C64-Keyboard) von **Sven Petersen**,
Standardversion **Rev. 2 (V0.2)**. Svens Platine bleibt, wie sie ist: Pro Micro und PCF8575 werden
nur abgezogen. Der **Raspberry Pi Pico 2 W** sitzt auf einer
[CBM2-Keyboard-Platine](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware) als
**Trägerplatine**. Sie hat schon Lademodul, Akkuanschluss und die Kabelbuchse zum Pico64.

```
            Trägerplatine (CBM2 Keyboard)                          C64 Keyboard (Sven Petersen)
 ┌──────────────────────────────────────────────┐  J1-Kabel   ┌──────────────────────────────┐
 │ Pico 2 W   TP4056 + Akku   J2 ──> Pico64     │────────────>│ M1 (PCF8575-Buchse): Matrix  │
 │            VSYS ── XL63070 ── 5,0 V ─────────┼────────────>│ M2 (Pro-Micro-Buchse): Rest  │
 └──────────────────────────────────────────────┘  + 5 V/GND  └──────────────────────────────┘
```

> Getestet mit Firmware v0.2.12: Bluetooth zum Pico64, USB-Tastatur, Display, Lautsprecher,
> LED-Streifen. Die Belegung stammt aus Svens Eagle-Dateien Rev. 2. Trotzdem **jede Verbindung vor
> dem ersten Einschalten mit dem Multimeter (Durchgang) prüfen**. Die Tabellen nennen dafür
> jeweils ein Bauteil zum Gegenmessen.

## Inhalt

1. [Was sich ändert](#1-was-sich-ändert)
2. [Teile](#2-teile)
3. [Svens Platine vorbereiten](#3-svens-platine-vorbereiten)
4. [Trägerplatine bestücken](#4-trägerplatine-bestücken)
5. [Die Buchsen M1 und M2: wo welcher Pin ist](#5-die-buchsen-m1-und-m2-wo-welcher-pin-ist)
6. [Verdrahtung](#6-verdrahtung)
7. [Stromversorgung](#7-stromversorgung)
8. [Kabel zum Pico64](#8-kabel-zum-pico64)
9. [Erste Inbetriebnahme](#9-erste-inbetriebnahme)
10. [Pinbelegung des Pico 2 W](#10-pinbelegung-des-pico-2-w)
11. [Kernal-Umschaltung per Funk (vorgesehen)](#11-kernal-umschaltung-per-funk-vorgesehen)

## 1. Was sich ändert

| Vorher | Nachher |
|---|---|
| Pro Micro (ATmega32U4) | **Pico 2 W** auf der CBM2-Keyboard-Platine |
| PCF8575-Modul (liest die Matrix nur im USB-Betrieb) | entfällt, der Pico liest die Matrix direkt |
| Tastatur steckt im C64 (J1), der C64 liest die Matrix | **Bluetooth** oder **Kabel** zum [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) im C64, oder **USB** am Rechner |
| 5 V vom C64 | 5,0 V aus einem Buck-Boost-Modul **XL63070** (TPS63070) an VSYS der Trägerplatine |
| Kernal-Umschalter über J2 | später über den Pico64 (siehe Abschnitt 11), J2 bleibt frei |
| Power-LED | wird nicht benutzt: die Tastatur ist eigenständig, das Display zeigt, dass sie an ist |

Svens Platine läuft weiter mit echten 5 V. **TL7705, Shift Lock (74HC123 + 74HC74 + Q3),
Lautsprecher, Display und LED-Streifen funktionieren wie im Original.**

**Wichtig:** J1 von Svens Platine nach dem Umbau **nicht** mehr in einen C64 stecken. Sonst hängen
der C64 und der Pico gleichzeitig an der Matrix und an der Versorgung.

## 2. Teile

| Anzahl | Teil | Hinweis |
|---|---|---|
| 1 | Raspberry Pi Pico 2 W | nicht RP2040, wegen Bluetooth |
| 1 | CBM2-Keyboard-Platine mit J1, J2, R1 (330 Ω), D1, D2 (1N5817), J3 | [Stückliste](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware) |
| 1 | Lademodul TP4056 mit USB-C (4056 + DW01 + 8205A) | U1 auf der Trägerplatine |
| 1 | LiPo-Akku 3,7 V, z. B. 650 mAh … 5000 mAh | Ladestrom am Modul anpassen |
| 1 | Buck-Boost-Modul XL63070 (TPS63070), Ausgang 5 V | **vorher allein messen**, siehe Abschnitt 7 |
| 1 | Flachbandkabel oder Einzeldrähte, 2,54-mm-Stiftleisten | J1 → Buchsen M1/M2 |
| 1 | JST-XH-Kabel 4-polig, 1:1 | nur für die Kabelverbindung zum Pico64 |

## 3. Svens Platine vorbereiten

1. **Pro Micro (M2) und PCF8575-Modul (M1) abziehen.** Die Buchsenleisten bleiben drin. Laut
   Platinendatei sitzen beide auf der **Unterseite** der Platine.
2. **IC3 (TL7705) bleibt drin.** Er bekommt seine 5,0 V vom XL63070.
3. **JP3 offen lassen**, die Power-LED wird nicht benutzt.
4. *Empfohlen:* **C4 (1000 µF) entfernen**, solange kein LED-Streifen angeschlossen ist. Er hält die
   5 V nach dem Ausschalten noch kurz aufrecht, wenn der Pico schon aus ist (siehe Abschnitt 7,
   „5-V-Toleranz“). Mit LED-Streifen einen kleineren Elko nehmen (z. B. 100 µF).
5. *Optional für Akku:* R1 (100 Ω, Shift-Lock-LED) durch 1 kΩ ersetzen. Sonst zieht die LED bei
   eingerastetem Shift Lock rund 30 mA.
6. J6 (TX/RX/A3) und J2 (Kernal) werden nicht gebraucht.

## 4. Trägerplatine bestücken

Wie im [CBM2-Keyboard-Hardware-README](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware),
mit diesen Abweichungen:

| Bauteil | |
|---|---|
| A1 | **Pico 2 W** |
| J1 | Stiftleiste 1 × 23. Pin 1–21 = GP0–GP20, **Pin 22 ist nicht angeschlossen** (Kodierplatz), **Pin 23 = GP21** |
| J2, R1, D2 | wie beim CBM2 Keyboard: Kabel zum Pico64 |
| U1, J3, D1, Akkubuchse | wie beim CBM2 Keyboard: Lademodul TP4056 + DW01, Jumper J3 = Akku ein/aus |
| R2, R3 | **nicht bestücken**: GP26 wird für den LED-Streifen gebraucht. Der Pico 2 W misst die Akkuspannung selbst. |
| **neu: XL63070** | Eingang an VSYS (Pico-Pin 39) und GND, Ausgang 5,0 V zu Svens Platine |

## 5. Die Buchsen M1 und M2: wo welcher Pin ist

Ohne gestecktes Modul sind die Buchsen nicht beschriftet. Damit man keinen Pro Micro zum
Nachschauen braucht, hier die Lage, ausgelesen aus Svens Platinendatei. Die Beschreibung bezieht
sich auf Nachbarbauteile und gilt deshalb von oben wie von unten gesehen.

### M2: Buchse des Pro Micro (2 × 12)

- Zwei Reihen mit je 12 Kontakten. Gezählt wird wie beim Pro Micro: **Pin 1–12** in der einen
  Reihe, **Pin 13–24** in der anderen, gegenläufig. Pin 12 liegt gegenüber von Pin 13, Pin 1
  gegenüber von Pin 24.
- **Pin 1 und Pin 24 liegen an dem Ende, das zur Stiftleiste J6 zeigt** (weg von M1).
- Die Reihe **Pin 1–12** liegt auf der Seite **zum rechten Platinenrand** (Seite der
  Funktionstasten), die Reihe **Pin 13–24** zur Tastaturmitte.

| Pin | Pro-Micro-Name | Netz auf Svens Platine | gebraucht |
|---|---|---|---|
| 1 | TX0 | TX (J6 Pin 3) | – |
| 2 | RX1 | RX (J6 Pin 2) | – |
| 3 | GND | GND | **ja** (Masse) |
| 4 | GND | GND | ja (Masse) |
| 5 | 2 (SDA) | SDA | **ja** |
| 6 | 3 (SCL) | SCL | **ja** |
| 7 | 4 | !RESTORE | **ja** |
| 8 | 5 | SND_OUT (Lautsprecher) | **ja** |
| 9 | 6 | RGBOUT (LED-Streifen) | **ja** |
| 10 | 7 | !INT (PCF8575) | – |
| 11 | 8 | !C64RES (macht der TL7705) | **ja** (Shift-Lock-Reset, über J2 Pin 2 an GP22, siehe Abschnitt 8) |
| 12 | 9 | PWRLED | – |
| 13 | 10 | !EXROM | – |
| 14 | 16 | KSW_A15 | – |
| 15 | 14 | KSW_A14 | – |
| 16 | 15 | KSW_A13 | – |
| 17 | A0 | !SHORT_BRD | – |
| 18 | A1 | !P1 (Prev-Taste) | **ja** |
| 19 | A2 | !P2 (Next-Taste) | **ja** |
| 20 | A3 | A3 (J6 Pin 4) | – |
| 21 | VCC | +5V | **ja** (5,0 V vom XL63070) |
| 22 | RST | – | – |
| 23 | GND | GND | ja (Masse) |
| 24 | RAW | – | – |

### M1: Buchse des PCF8575-Moduls (2 × 10 + 1 × 5)

- Zwei lange Reihen mit je 10 Kontakten (**Reihe A** und **Reihe B**) und eine kurze Reihe mit 5
  Kontakten (**Reihe C**) quer am Ende, das **zu M2 zeigt**.
- **Reihe A** liegt auf der Seite **zur Tastaturmitte**, **Reihe B** zum **rechten Platinenrand**.
- In Reihe A und B ist **Pin 1 der Kontakt neben Reihe C**, Pin 10 der am anderen Ende.

| Pin | Reihe A | Reihe B | Reihe C |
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

Auf dem PCF8575-Modul selbst heißen die Kontakte P17 … P10 (Reihe A, Pin 3–10) und P00 … P07
(Reihe B, Pin 3–10). Reihe C und die GND/+5V-Pins werden nicht gebraucht.

**Gegenprobe:** A10 (COL0) hat Durchgang zu Pin 13 von Svens J1, B3 (ROW0) zu Pin 12 von Svens J1.

## 6. Verdrahtung

Ein Flachbandkabel (oder Einzeldrähte) von **J1 der Trägerplatine** zu Stiftleisten, die in die
Buchsen **M1** und **M2** gesteckt werden. So muss man auf Svens Platine nicht löten.

| J1 Träger | Pico | Pico-Pin | Ziel auf Svens Platine | Signal | prüfen gegen |
|---|---|---|---|---|---|
| 1 | GP0 | 1 | **M1 A10** | COL0 (PA0) | Svens J1 Pin 13 |
| 2 | GP1 | 2 | **M1 A9** | COL1 (PA1) | Svens J1 Pin 19 |
| 3 | GP2 | 4 | **M1 A8** | COL2 (PA2) | Svens J1 Pin 18 |
| 4 | GP3 | 5 | **M1 A7** | COL3 (PA3) | Svens J1 Pin 17 |
| 5 | GP4 | 6 | **M1 A6** | COL4 (PA4) | Svens J1 Pin 16 |
| 6 | GP5 | 7 | **M1 A5** | COL5 (PA5) | Svens J1 Pin 15 |
| 7 | GP6 | 9 | **M1 A4** | COL6 (PA6) | Svens J1 Pin 14 |
| 8 | GP7 | 10 | **M1 A3** | COL7 (PA7) | Svens J1 Pin 20 |
| 9 | GP8 | 11 | **M1 B3** | ROW0 (PB0) | Svens J1 Pin 12 |
| 10 | GP9 | 12 | **M1 B4** | ROW1 (PB1) | Svens J1 Pin 11 |
| 11 | GP10 | 14 | **M1 B5** | ROW2 (PB2) | Svens J1 Pin 10 |
| 12 | GP11 | 15 | **M1 B6** | ROW3 (PB3) | Svens J1 Pin 5 |
| 13 | GP12 | 16 | **M1 B7** | ROW4 (PB4) | Svens J1 Pin 8 |
| 14 | GP13 | 17 | **M1 B8** | ROW5 (PB5) | Svens J1 Pin 7 |
| 15 | GP14 | 19 | **M1 B9** | ROW6 (PB6) | Svens J1 Pin 6 |
| 16 | GP15 | 20 | **M1 B10** | ROW7 (PB7) | Svens J1 Pin 9 |
| 17 | GP16 | 21 | **M2 Pin 7** | !RESTORE | Svens J1 Pin 3, R15 |
| 18 | GP17 | 22 | **M2 Pin 18** | !P1 Prev-Taste | R8 |
| 19 | GP18 | 24 | **M2 Pin 19** | !P2 Next-Taste | R9 |
| 20 | GP19 | 25 | **M2 Pin 8** | SND_OUT Lautsprecher | R18 |
| 21 | GP20 | 26 | **M2 Pin 5** | SDA (OLED) | J7 Pin 2, R12 |
| 22 | – | – | *nicht angeschlossen (Kodierplatz)* | | |
| 23 | GP21 | 27 | **M2 Pin 6** | SCL (OLED) | J7 Pin 1, R13 |
| – | GP26 | **31** | **M2 Pin 9** | RGBOUT LED-Streifen, *eigener Draht vom Pico-Pin* | R16, J5 Pin 2 |
| – | XL63070 OUT+ | – | **M2 Pin 21** (VCC) | +5V | J7 Pin 3, J5 Pin 3 |
| – | GND | 38 | **M2 Pin 3** und **Pin 23** | GND | J7 Pin 4 |

**GP26 liegt nicht auf J1.** Für den LED-Streifen braucht es einen eigenen Draht von Pico-Pin 31.
Ohne diesen Draht bleibt der Streifen dunkel.

**Die 5,0 V vom XL63070 gehen nur an Svens Platine, nicht zurück an VSYS des Pico.**

### Warum das ohne Pegelwandler geht

- Die Pull-ups auf Svens Platine (RN1 47k an den Zeilen, R8/R9/R15 10k an Prev/Next/RESTORE,
  R12/R13 an I²C) hängen an deren 5,0 V. **GP0–GP22 des RP2350 sind 5-V-tolerant**, und alle
  Leitungen auf J1 liegen dort.
- GP26 (LED-Streifen) ist nicht 5-V-tolerant, ist aber ein reiner Ausgang.
- Die Spalten werden nur auf Low gezogen, nie aktiv auf High.
- Die 5-V-Toleranz gilt laut Datenblatt nur, solange der Pico seine 3,3 V hat. Im Betrieb ist das
  immer so. Für die kurzen Momente beim Ein- und Ausschalten empfiehlt sich, das XL63070 über dessen
  EN-Eingang vom Pico einschalten zu lassen (Abschnitt 7, „5-V-Toleranz und Einschaltreihenfolge“).
- Der WS2812B erwartet bei 5 V laut Datenblatt mindestens 3,5 V am Dateneingang, der Pico liefert
  3,3 V. Bei den meisten Streifen reicht das, getestet mit Martins Streifen. Flackert ein Streifen,
  die erste LED über eine Diode (1N4148) versorgen oder einen 74AHCT125 als Pegelwandler einsetzen.

So sieht das bei Martins Tastatur aus. Links das XL63070, in der Mitte die Trägerplatine mit dem
Pico 2 W und dem Lademodul, die Drähte gehen in die Buchsen M1 und M2:

![Verdrahtung Trägerplatine](images/carrier-wiring.jpg)

## 7. Stromversorgung

```
LiPo ── TP4056 + DW01 ── J3 (Jumper) ── D1 1N5817 ──┐
Kabel vom Pico64 (J2 Pin 3) ────────── D2 1N5817 ──┼── VSYS (Pico-Pin 39) ── XL63070 IN   OUT 5,0 V ──> Svens Platine (M2 Pin 21)
USB am Pico ──────────────── Diode auf dem Pico ──┘
                                                         XL63070 EN ── GP27 (Pico-Pin 32), 100 kΩ nach GND
                                                                       (oder ohne Ruhemodus-Umbau: 3V3, Pico-Pin 36)
```

Das ist die Versorgung der CBM2-Platine, unverändert. Neu ist nur das XL63070 an VSYS. Statt des
Jumpers J3 lässt sich auch ein Schiebeschalter im Gehäuse anschließen, wie bei Martins Tastatur:

- Der Pico misst seine Versorgung über VSYS. Das Display zeigt „Akku 3.92V 80%“, „USB 4.78V“ oder
  „Kabel 4.70V“. CTRL + C= + F1 tippt den Wert auf dem C64.
- Svens Platine bekommt in jedem Betrieb sauber 5,0 V, auch am Akku (3,3–4,2 V) und am Kabel
  (etwa 4,4 V hinter den Dioden). Der TL7705 braucht mindestens 4,55 V.
- Geladen wird über die USB-C-Buchse des Lademoduls. Ladestrom an den Akku anpassen über den
  Widerstand R3 auf dem Modul: 1,2 kΩ = 1 A (ab etwa 1000 mAh), 2,4 kΩ = 0,5 A (z. B. 650 mAh).

**XL63070 vor dem Einbau allein prüfen:** an einem Netzteil oder Akku den Ausgang messen, die
5-V-Einstellung (Lötbrücke / Jumper des Moduls) kontrollieren und auch bei etwa 3 V am Eingang
nachmessen. Erst bei sicheren 5,0 V an Svens Platine anschließen. Zu hohe Spannung zerstört die
74HC-Bausteine und kann über die Pull-ups auch den Pico beschädigen.

### 5-V-Toleranz und Einschaltreihenfolge: EN des XL63070 an GP27 (empfohlen)

> **Kurz:** Im Betrieb ist alles im grünen Bereich. Es geht nur um die Millisekunden beim Ein- und
> Ausschalten, und auch dann fließt höchstens etwa 0,5 mA. Wer schon ohne diese Änderung gebaut hat,
> muss nichts nachrüsten – beim nächsten Öffnen des Gehäuses lohnt es sich aber.

Laut RP2350-Datenblatt (Tabelle „Absolute maximum ratings“, Spannung an FT-Pins) vertragen GPIO 0–25
bis 5,5 V – **aber nur, solange IOVDD (die 3,3 V des Pico) anliegt**. Ohne 3,3 V sind auch dort nur
3,63 V erlaubt. Danke an Sven Petersen für den Hinweis.

Damit die 5 V für Svens Platine (und damit an den Pull-ups) nur da sind, wenn der Pico seine 3,3 V
hat, schaltet der Pico das XL63070 über dessen EN-Eingang ein:

1. Auf vielen XL63070-Modulen ist **EN über einen 10-kΩ-Widerstand fest mit VIN verbunden**. Diesen
   Widerstand **auslöten** (oder die Leiterbahn zwischen EN und Widerstand auftrennen). Sonst speist
   VIN über den Widerstand die 3,3-V-Leitung des Pico, und EN bleibt beim Ausschalten „high“.
2. **Empfohlen (ab Firmware 0.2.8):** einen Draht von **EN** an **GP27, Pico-Pin 32**, und einen
   Widerstand **100 kΩ von EN nach GND**. Die Firmware schaltet die 5 V gleich beim Start ein und im
   **Ruhemodus** ab – dann ist die ganze 5-V-Seite stromlos (Ruhemodus etwa **3,9 mA** statt 16 mA am
   Akku). Der 100-kΩ-Widerstand hält EN sicher auf Low, solange der Pico startet oder im
   BOOTSEL-Modus ist. GP27 ist nicht 5-V-tolerant, an EN liegen aber nur die 3,3 V des Pico.
   **Achtung:** Firmware vor 0.2.8 schaltet GP27 nicht – damit gibt es keine 5 V.
3. **Einfacher, ohne Ruhemodus-Abschaltung:** einen Draht von **EN** an **3V3(OUT) des Pico, Pin 36**
   (nicht Pin 37 3V3_EN). Ist der Pico aus, zieht seine 3,3-V-Leitung EN auf 0 V. Der Ruhemodus
   funktioniert auch so, die 5-V-Seite bleibt dann aber an (etwa 16 mA).
4. Prüfen: Ohne den Draht darf das Modul jetzt **keine** 5 V mehr liefern. Mit Draht kommen die 5 V,
   sobald der Pico läuft, und gehen mit ihm aus.

Bei Martins Tastatur getestet: erst mit Draht an Pin 36, dann umgebaut auf GP27 + 100 kΩ. Gemessen
am Akku (Multimeter): Display an 62,7 mA, Display aus 52,8 mA, **Ruhemodus 3,9 mA** (mit EN an Pin 36:
15,9 mA).

Mit EN am Pico und ohne C4 (oder mit 100 µF) liegt dann praktisch nie 5 V an den Pins, während der Pico
aus ist. Ohne diese Änderung ist der Strom über die Pull-ups (47 kΩ / 10 kΩ, höchstens etwa 0,5 mA) zwar
klein, die kurzen Momente beim Ein- und Ausschalten liegen aber außerhalb des Datenblatts.

GPIO 26–29 (ADC-Pins) sind nicht 5-V-tolerant. Dort hängen bei diesem Umbau nur reine Ausgänge
(LED-Streifen, Kabel-Daten, EN des XL63070), keine Leitungen mit Pull-up. Alle Ausgänge zu Svens Platine arbeiten
wie Open Collector: Low oder hochohmig, nie aktiv High.

## 8. Kabel zum Pico64

J2 der Trägerplatine → J3 der [Pico64-Platine V2](https://github.com/do2mad/pico64-keyboard),
JST-XH 4-polig. **Pin 2 geht nicht zum Pico64**, sondern an **M2 Pin 11** von Svens Platine:

| J2-Pin | Funktion | geht an |
|---|---|---|
| 1 | Daten (Tastatur GP28 über R1 330 Ω) | Pico64 J3 Pin 1 (GP17) |
| 2 | **Shift-Lock-Reset** (Tastatur GP22) | **M2 Pin 11** (`!C64RES`) auf Svens Platine – **nicht** zum Pico64 |
| 3 | Strom vom C64 (Pico64 VSYS → D2 → VSYS der Tastatur) | Pico64 J3 Pin 3 |
| 4 | GND | Pico64 J3 Pin 4 |

Am einfachsten ist ein kleiner **Adapter im Kabel**: J2 Pin 2 per Draht an M2 Pin 11, Pin 1, 3 und
4 1:1 weiter zum Pico64. So muss auf der Trägerplatine keine Leiterbahn aufgetrennt werden (so bei
Martins Tastatur).

**Warum:** Der TL7705 auf Svens Platine löscht beim Einschalten über `!C64RES` das Shift-Lock-Flipflop
(74HC74). Schaltet man nach kurzer Pause wieder ein, ist sein Zeitkondensator C7 noch geladen, der
Reset fällt zu kurz aus, und Shift Lock ist gesetzt. Ab Firmware 0.2.9 zieht der Pico deshalb gleich
nach dem Einschalten der 5 V `!C64RES` für 20 ms über GP22 auf Low – Shift Lock ist danach immer aus
(auch nach dem Aufwachen aus dem Ruhemodus). Idee von Sven Petersen. Am Kabel kommt die 5-V-Seite nach
längerer Pause langsamer hoch und das Flipflop kann danach noch kippen – ab 0.2.10 prüft die Firmware
deshalb 3 s lang nach und schickt bei gesetztem Shift Lock weitere Impulse (die LED leuchtet dann
höchstens kurz auf). Ginge Pin 2 zum Pico64, läge
`!C64RES` dort auf GND und Shift Lock würde nicht mehr funktionieren.

**Kabel oder Akku wählt man im Menü „Betrieb“** (Kabel / Akku (Bluetooth)) – das Kabel wird nicht
automatisch erkannt. Pico64-Firmware ab 0.13.1. Mit Kabel ist Bluetooth aus, die Tastatur wird vom
C64 versorgt, und die Verzögerung liegt bei 3–5 ms.

**Prüfen:** Im Betrieb liegen an M2 Pin 11 (`!C64RES`) etwa **5 V** (Pull-up R5). In der USB-Konsole
zieht **`!rl`** GP22 für 5 s auf Low – die **Shift-Lock-LED muss dabei ausgehen**. Bleiben 0 V dauerhaft
oder geht die LED nicht aus, kommt die Leitung nicht an (bei Martins Tastatur: Kontakt im Sockel M2 –
den Draht am besten anlöten). `!l` zeigt das Start-Protokoll mit den Reset-Impulsen.

## 9. Erste Inbetriebnahme

1. **XL63070 allein prüfen** (Abschnitt 7).
2. **Firmware aufspielen:** BOOTSEL am Pico gedrückt halten, per USB anstecken, die Datei
   `c64-keyboard-pico-vX.Y.Z.uf2` aus dem [neuesten Release](https://github.com/do2mad/c64-keyboard-pico/releases/latest)
   auf das Laufwerk `RP2350` ziehen.
3. **Kabel prüfen, ohne Strom:** jede Ader von J1 zum Ziel in M1/M2 durchmessen (Spalte „prüfen
   gegen“ in Abschnitt 6). 5,0 V und GND: kein Kurzschluss. GP0–GP15 untereinander: kein
   Durchgang, außer bei gedrückter Taste.
4. **Einschalten** (Jumper J3 oder USB). Das Display zeigt den Startbildschirm, der Lautsprecher
   spielt die Startmelodie.
5. **Terminal öffnen** mit 115200 Baud, z. B. `screen /dev/cu.usbmodem* 115200`. Jede Taste drücken:
   das Tasten-Protokoll zeigt ihren Namen (`d` schaltet es aus und ein, `!s` zeigt den Status).
   Shift Lock muss „LSHIFT“ zeigen.
6. **Menü:** Prev + Next 1 s halten. Damit beim Testen am Mac nichts in andere Fenster getippt wird:
   „USB-Tastatur: Aus“.
7. **Koppeln:** C= + CTRL beim Einschalten halten, die Tastatur 10–40 cm an den C64 mit dem Pico64
   halten. Danach tippt sie z. B. `gekoppelt 3f2a c64kbp v0.2.12 akku 3.92v 80%`.

## 10. Pinbelegung des Pico 2 W

| Pico-Pin | Name | Funktion | | Pico-Pin | Name | Funktion |
|---|---|---|---|---|---|---|
| 1 | GP0 | COL0 | | 40 | VBUS | – |
| 2 | GP1 | COL1 | | 39 | VSYS | Versorgung, XL63070 IN |
| 3 | GND | | | 38 | GND | GND zu Svens Platine |
| 4 | GP2 | COL2 | | 37 | 3V3_EN | – |
| 5 | GP3 | COL3 | | 36 | 3V3 | – |
| 6 | GP4 | COL4 | | 35 | ADC_VREF | – |
| 7 | GP5 | COL5 | | 34 | GP28 | Kabel-Daten (J2 Pin 1) |
| 8 | GND | | | 33 | GND | |
| 9 | GP6 | COL6 | | 32 | GP27 | EN des XL63070 (empfohlen, 100 kΩ nach GND) |
| 10 | GP7 | COL7 | | 31 | GP26 | LED-Streifen |
| 11 | GP8 | ROW0 | | 30 | RUN | – |
| 12 | GP9 | ROW1 | | 29 | GP22 | Shift-Lock-Reset (J2 Pin 2 → M2 Pin 11) |
| 13 | GND | | | 28 | GND | |
| 14 | GP10 | ROW2 | | 27 | GP21 | SCL (OLED) |
| 15 | GP11 | ROW3 | | 26 | GP20 | SDA (OLED) |
| 16 | GP12 | ROW4 | | 25 | GP19 | Lautsprecher |
| 17 | GP13 | ROW5 | | 24 | GP18 | Next-Taste |
| 18 | GND | | | 23 | GND | |
| 19 | GP14 | ROW6 | | 22 | GP17 | Prev-Taste |
| 20 | GP15 | ROW7 | | 21 | GP16 | RESTORE |

Pin 1 ist beim Pico oben links neben der USB-Buchse (von oben gesehen, USB oben), die Zählung
läuft links nach unten bis 20 und rechts von unten nach oben bis 40.

## 11. Kernal-Umschaltung per Funk (vorgesehen)

Die Kernal-Wahl (RESTORE + Prev/Next), Reset und EXROM-Reset der Originalfirmware wirken auf
Leitungen im C64. Ohne Kabel zur Tastatur muss das der Pico64 im C64 übernehmen:

- Pico64: **GP18–GP22 sind frei** und 5-V-tolerant. Damit gehen RESET, EXROM, A13, A14 und A15 zum
  Kernal-Adapter (wie J2 von Svens Platine, Open-Collector-Verhalten: nur Low oder hochohmig).
- Protokoll: ein zusätzlicher Befehl (Bluetooth und Kabel) „Reset / EXROM-Reset / Kernal n“.
- Auf der Tastatur ist dafür nichts weiter nötig, RESTORE und Prev/Next hängen schon am Pico.
