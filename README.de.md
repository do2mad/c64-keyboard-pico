# C64 Keyboard Pico

*English version: [README.md](README.md)*

Firmware und Umbauanleitung, mit der das [C64 Keyboard](https://github.com/svenpetersen1965/C64-Keyboard)
von **Sven Petersen** (Standardversion, Rev. 2) zur **schnurlosen C64-Tastatur** wird. Ein
**Raspberry Pi Pico 2 W** auf einer [CBM2-Keyboard-Platine](https://github.com/do2mad/cbm2-keyboard/tree/main/hardware)
(mit Lademodul, Akku und Kabelbuchse) ersetzt Pro Micro und PCF8575. Svens Platine bleibt, wie sie ist.

```
C64 Keyboard ──J1-Kabel──> Pico 2 W (CBM2-Platine) ──Bluetooth oder Kabel (J2)──> Pico64 im C64
                                     └─────────────────USB───────────────────> MiSTer / PC / Mac / VICE
```

![C64 Keyboard mit Pico 2 W](docs/images/top.jpg)

> **Stand v0.2.16:** an Martins Tastatur aufgebaut und getestet: Bluetooth zum Pico64 mit Koppeln,
> USB-Tastatur, Display mit Menü, Lautsprecher, LED-Streifen, Akku mit Ruhemodus. Mit zwei Tastaturen und
> zwei C64 mit Pico64 nebeneinander ausprobiert: Profile und Umschalten funktionieren.

| | |
|---|---|
| ![Innenleben](docs/images/inside.jpg) | ![Rückseite](docs/images/back.jpg) |
| Innen: Trägerplatine mit Pico 2 W und Lademodul, XL63070 (links), Akku 5000 mAh, Schalter und Buchsen nach außen geführt | Rückseite: Buchse fürs Kabel zum Pico64, Anschluss LED-Streifen, Schalter Ein/Aus, USB des Pico 2 W, USB-C zum Laden |
| ![Display](docs/images/display.jpg) | ![Meldung auf dem C64](docs/images/display-messages.jpg) |
| Display: verbunden mit Pico64 `03ec`, Akkustand | Auf dem C64: Meldung nach dem Koppeln und CTRL + C= + F1 |

![LED-Streifen zur Demo](docs/images/led-demo.jpg)

*Zur Demo ein kurzer WS2812B-Streifen am Anschluss auf der Rückseite (Effekt Regenbogen). Am Akku ist der Streifen
ab Werk aus, siehe Menü „LED-Streifen“ und [Stromverbrauch](#stromverbrauch).*

## Funktionen

- **Bluetooth** zum [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) (oder BT-64 / Blue-64) – ohne PIN, **gekoppelt an genau einen Pico64**
- **Kabel** zum Pico64 (J2 der CBM2-Platine → Pico64 J3, Pin 2 an M2 Pin 11 statt zum Pico64): 3–5 ms
  Verzögerung, Strom vom C64, Bluetooth aus – im Menü „Betrieb: Kabel“ wählen
- **Shift Lock** nach dem Einschalten immer aus (ab 0.2.9: Reset-Impuls über GP22 an `!C64RES`)
- **USB-Tastatur** für MiSTer (C64-Core), PC und Mac (deutsch / US) und **VICE** (positionsgleich)
- **Akku** (LiPo + Lademodul TP4056 auf der CBM2-Platine) mit Spannungsanzeige, Stromsparen und
  **Ruhemodus** (ab 0.2.8: nach 10 min ohne Taste, mit Warnton; Aufwecken mit jeder Buchstabentaste)
- Von Svens Platine weiter genutzt: **Prev/Next-Taster**, **Lautsprecher**, **LED-Streifen**
  (standardmäßig aus), **OLED-Display** (0,91" / 0,96" / 1,3"), Shift Lock, TL7705 – die Platine
  läuft über ein Buck-Boost-Modul (XL63070) weiter mit 5 V
- **Konfigurationsmenü** auf dem Display, bedient mit Prev/Next, während man weiter auf dem C64 tippt
- Startmelodie „Are you keeping up with the Commodore?“ wie in der Originalfirmware

## Bedienung

Ausführlich mit allen Menüpunkten: **[Bedienungsanleitung](docs/BEDIENUNG.de.md)**

| Tasten | Wirkung |
|---|---|
| Prev / Next | LED-Effekt − / + (nur wenn der LED-Streifen leuchtet), oder Emulator-Tasten (siehe Menü) |
| Prev + Next 1 s halten | Menü öffnen / schließen |
| CTRL + C= + F1 | tippt Version und Versorgung, z. B. `c64kbp v0.2.12 akku 3.92v 80%` |
| CTRL + C= + F7 | sofort in den Ruhemodus (am Akku), Aufwecken mit einer Buchstabentaste |
| CTRL + C= + F3 / F5 | Info des Pico64 / Kernal-Umschaltung an-aus (Pico64 ab 0.15.0) |
| RESTORE + 1 … 8, RESTORE lange halten | Kernal wählen, Reset / Hard-Reset (Pico64 ab 0.15.0, wenn dort eingeschaltet); ab 0.2.13 zeigt das Display auch RESTORE + Ziffer, beim Halten piept es beim Reset (Pico64 0.15.1: nach gut 3 s) und beim Hard-Reset |
| **CTRL + F1 … F8** kurz | eigenen Text abspielen (ab 0.2.13, F2/F4/F6/F8 mit SHIFT) |
| **CTRL + F-Taste 2 s halten** | Text aufnehmen: danach ganz normal tippen (geht wie immer an den C64), Ende mit CTRL + F-Taste; 8 Texte mit je 500 Tasten |
| **RESTORE halten + Prev / Next**, RESTORE loslassen | Kernal zurück / weiter mit Namen im Display (ab 0.2.12, Menü „Kernal“), am USB mit VICE Alt+8 / Alt+C |
| RESTORE halten + **Next / Prev** (Menü „Kernal“ = Aus) | **C64 Ultimate** mit Pico64 0.15.3: Menü / Freeze (ab 0.2.14) |
| C= + CTRL beim Einschalten | einen weiteren Pico64 koppeln (bis zu 4, siehe unten) |
| **C= + Next / Prev**, oder **C= 1,5 s halten, dann + / −** | zum nächsten / vorigen gekoppelten C64, der an ist – sein Profil kommt mit (ab 0.2.15) |
| **C= 1,5 s halten, dann 1 / 2 / 3** | F-Tasten-Satz wählen, jeder C64 merkt sich seinen (ab 0.2.16) |
| RESTORE + F1 / F2 / F3 / F5 / F7 / F8 | USB-Ausgabe: MiSTer / VICE / PC DE / PC US / Mac DE / Mac US |

**Im Menü** bedient man nur Prev und Next – die Tastatur tippt währenddessen weiter auf dem C64:

| Taster | Wirkung |
|---|---|
| Next kurz | nächster Punkt |
| Next halten (ab 0,7 s, wiederholt) | vorheriger Punkt |
| Prev kurz | Wert + |
| Prev halten (ab 0,7 s, wiederholt) | Wert − |
| Prev + Next 1 s, „Ende“ | schließen und speichern (auch nach 60 s ohne Prev/Next) |

| Menüpunkt | Werte |
|---|---|
| Prev/Next | **LED-Effekt** · Emulator (VICE: Alt+8 Disk / Alt+C Modul, MiSTer: F12 Menü) |
| LED-Streifen | **Aus** · Ein · Auto (nur mit USB- oder Kabelstrom) |
| LED-Effekt | 1–3 Regenbogen (schnell … langsam), 4–9 Welle rot / grün / blau / magenta / gelb / cyan |
| LED-Helligkeit, LED-Anzahl | 8–128, 1–60 (Standard 32, 23) |
| USB-Tastatur | **Ein** · Aus (am USB nur die Konsole, z. B. beim Programmieren) |
| USB-Ausgabe | MiSTer · PC DE · PC US · Mac DE · Mac US · VICE |
| Ton | **Ein** · Aus |
| Startmelodie | **Jingle** („Are you keeping up with the Commodore?“, wie in Svens Firmware) · kurz |
| Display aus | nach 10 s · **30 s** · 45 s · 1 min · 1,5 min · 2 min · 3 min · 5 min · nie |
| Ruhemodus | nach 5 min · **10 min** · 20 min · 30 min · nie (nur am Akku) |
| Ruhemodus-Toene | **Ein** · Aus (Warn-, Einschlaf-, Wecktöne, unabhängig von „Ton“) |
| Betrieb | **Akku (Bluetooth)** · Kabel |
| Kernal | **Aus** · Liste 1 · Liste 2 · Liste 3, jeweils mit 8 oder 7 Kernal (7 = C64C-Umschalter, Pico64 ab 0.15.1 mit `!km7`) |
| Kernal-Namen | 8 Namen je Liste, auf der Tastatur eintippen (bis 12 Zeichen) |
| F-Texte | Prev wählt F1 … F8, RETURN startet die Aufnahme, SHIFT + CLR/HOME leert |
| F-Satz | Prev wählt Satz 1–3, Namen tippen (bis 10 Zeichen) |
| Display | keins · **0,91" 128x32** · 0,96" 128x64 · 1,3" SH1106 |
| Display drehen | nein · ja |
| Bluetooth | Pico64 dazu koppeln |
| Profil-Name | Prev wählt P1 … P4 / Kabel, Namen tippen (bis 10 Zeichen) |
| Profil loeschen | Prev wählt, RETURN vergisst den Pico64 samt Einstellungen |
| Info | Firmware-Version |

**VICE:** RESTORE allein = F12 (RESTORE), 3 s halten = Soft-Reset (Alt+F9), 5 s = Hard-Reset
(Alt+F12) – mit Ton, RESTORE + Prev / Next = Alt+8 (Diskette) / Alt+C (Modul), wie bei der Originalfirmware. In VICE die positionsgleiche Tastaturbelegung
für ein deutsches PC-Layout wählen.

## Stromverbrauch

Gemessen von Martin am Akku (5000 mAh), Tastatur per Bluetooth verbunden:

| Betrieb | Strom | Laufzeit mit 5000 mAh (etwa) |
|---|---|---|
| Display aus, ohne LED-Streifen | 53–54 mA | 83 h |
| Display an, ohne LED-Streifen | 60–62 mA | 73 h |
| LED-Streifen gesteckt, LEDs aus | 92 mA | 49 h |
| LEDs an (23 LEDs, Helligkeit 32) | bis 160 mA | 28 h |
| **Ruhemodus** mit EN des XL63070 an GP27 ([Umbau](docs/UMBAU.de.md#7-stromversorgung)) | 3,9 mA | ca. 7 Wochen |
| Ruhemodus mit EN an 3V3 (Pin 36) | 15,9 mA | ca. 2 Wochen |

Ein WS2812B-Streifen zieht auch ausgeschaltet etwa 1 mA pro LED. Am Akku lohnt es sich, ihn abzuziehen.

## Koppeln und Profile

Die Tastatur merkt sich **bis zu 4 Pico64** (ab 0.2.15) und verbindet sich nur mit ihnen, egal wie
weit weg, auch wenn noch andere Pico64 im Raum sind. Sind mehrere davon an, nimmt sie den mit dem
stärksten Signal, also meist den nächsten.

1. **C= + CTRL beim Einschalten halten** oder im Menü „Bluetooth: Pico64 dazu koppeln“ wählen. Eine
   neue Tastatur koppelt beim ersten Einschalten von selbst. Die gekoppelten bleiben; sind es 4,
   ersetzt der neue den am längsten nicht benutzten.
2. Die Tastatur **10–40 cm an den gewünschten C64** halten (bei geschlossenem Gehäuse eher dichter).
   Das Display zeigt „Koppeln: nah an C64“, die LED am Pico blinkt schnell. Genommen wird nur ein
   Pico64 in der Nähe, der stärkste gewinnt.
3. Gekoppelt: Das Display zeigt „Gekoppelt Pico64 3f2a“, und auf dem C64 erscheint z. B.
   `gekoppelt 3f2a c64kbp v0.2.12 akku 3.92v 80%` (Adresse, Firmware, Versorgung).

Das schützt vor Verwechslungen, ist aber keine Sperre: Die App oder andere Geräte können sich weiter
mit dem Pico64 verbinden.

**Profile:** Jeder gekoppelte Pico64 hat eigene Einstellungen – Kernal (Aus / Liste, 7 oder 8,
aktueller), Prev/Next und LED-Streifen. Sie werden beim Verbinden geladen, das Display zeigt z. B.
`Profil C64U`. Das Kabel hat ein eigenes Profil. Display, Ton, Ruhemodus, Betrieb und die
Kernal-Namen gelten für alle. Eine schon vor 0.2.15 gekoppelte Tastatur behält ihren Pico64 als
Profil 1 mit seinen Einstellungen.

**Umschalten im Betrieb:** **C= + Next / Prev** oder **C= allein 1,5 s halten, dann + / −** (+ und −
gehen dabei nicht an den C64). Die Tastatur sucht etwa 1,5 s und nimmt den nächsten gekoppelten
Pico64, der an ist. Namen und Löschen: Menü „Profil-Name“ / „Profil loeschen“ oder die
[Einstellungsseite](https://1mhz.de/Pico64/konsole.html) („C64 & Profile“, ab Firmware 0.2.15).

## Umbau

Schritt für Schritt mit allen Verbindungen, Pinnummern und der Lage jedes Kontakts in den
Buchsen: **[docs/UMBAU.de.md](docs/UMBAU.de.md)**

Kurz: Pro Micro und PCF8575 abziehen. Der Pico 2 W sitzt auf einer **CBM2-Keyboard-Platine**
(Trägerplatine). Deren 23-polige Leiste J1 wird per Kabel mit den leeren Buchsen M1 und M2 auf
Svens Platine verbunden, ganz ohne Löten auf Svens Platine. Ein **XL63070** (Buck-Boost) macht aus
VSYS 5,0 V für Svens Platine, deshalb bleibt der TL7705 drin.

| J1 Träger | Pico | Pico-Pin | Svens Platine | Signal |
|---|---|---|---|---|
| 1–8 | GP0–GP7 | 1, 2, 4, 5, 6, 7, 9, 10 | M1 Reihe A Pin 10 … 3 | COL0–COL7 |
| 9–16 | GP8–GP15 | 11, 12, 14, 15, 16, 17, 19, 20 | M1 Reihe B Pin 3 … 10 | ROW0–ROW7 |
| 17 | GP16 | 21 | M2 Pin 7 | RESTORE |
| 18 / 19 | GP17 / GP18 | 22 / 24 | M2 Pin 18 / 19 | Prev / Next |
| 20 | GP19 | 25 | M2 Pin 8 | Lautsprecher |
| 21 / 23 | GP20 / GP21 | 26 / 27 | M2 Pin 5 / 6 | SDA / SCL (OLED) |
| – | GP26 | 31 | M2 Pin 9 | LED-Streifen (eigener Draht) |
| – | XL63070 5,0 V / GND | – / 38 | M2 Pin 21 / Pin 3 + 23 | +5V / GND |

J1 Pin 22 der Trägerplatine ist nicht angeschlossen. Auf der Trägerplatine selbst: GP22 =
Shift-Lock-Reset (J2 Pin 2 → M2 Pin 11 `!C64RES`), GP27 = EN des XL63070 (5 V an/aus, Ruhemodus) und
GP28 = Kabel-Daten (J2 zum Pico64).

## Firmware

Am einfachsten auf der **[Flash-Seite](https://1mhz.de/Pico64/)** direkt aus Chrome oder Edge
(Gerät „C64 Keyboard Pico“). Oder `c64-keyboard-pico-vX.Y.Z.uf2` aus dem
[neuesten Release](https://github.com/do2mad/c64-keyboard-pico/releases/latest) auf den Pico ziehen:
BOOTSEL halten, USB einstecken, Datei auf das Laufwerk `RP2350` ziehen. Die Einstellungen aus dem
Menü bleiben bei einem Update erhalten.

Selbst bauen (Pico SDK 2.2.0, Arm GNU Toolchain ab 12):

```sh
cd firmware && mkdir build && cd build
cmake -DPICO_SDK_PATH=/pfad/zu/pico-sdk ..
make -j
```

**Einstellungen im Browser (ab 0.2.13):** [1mhz.de/Pico64/konsole.html](https://1mhz.de/Pico64/konsole.html)
– Tastatur per USB anstecken, „Verbinden“ (Chrome / Edge). Alle Menüpunkte, Kernal-Namen und Texte
zum Anklicken, dazu die Konsole mit erklärter Befehlsliste.

USB-Konsole (115200 Baud): `d` Tasten-Protokoll, `!s` Status, `!r` Bluetooth neu suchen,
`!v` Spannung, `!u` / `!u0`…`!u5` USB-Ausgabe, `!m` Texte, `!?` alle Einstellungen als Datenzeilen,
`!=<key> <wert>` eine Einstellung setzen (für die Browser-Seite).

## Links

| | |
|---|---|
| **C64 Keyboard** von Sven Petersen (Platine, Originalfirmware) | https://github.com/svenpetersen1965/C64-Keyboard |
| **Pico64 Keyboard** (Adapter im C64, Gegenstelle für Bluetooth und Kabel) | https://github.com/do2mad/pico64-keyboard |
| **Flash-Seite** (Firmware direkt aus dem Browser aufspielen) | https://1mhz.de/Pico64/ |
| **CBM2 Keyboard** (Trägerplatine) | https://github.com/do2mad/cbm2-keyboard |
| Bedienungsanleitung · Umbauanleitung | [docs/BEDIENUNG.de.md](docs/BEDIENUNG.de.md) · [docs/UMBAU.de.md](docs/UMBAU.de.md) |

## Forum

Fragen und Erfahrungen gern im Forum [1MHz.de](https://1mhz.de).

## Dank

Hardware: **Sven Petersen**, [C64-Keyboard](https://github.com/svenpetersen1965/C64-Keyboard).
Die Firmware baut auf [CBM2 Keyboard](https://github.com/do2mad/cbm2-keyboard) und
[Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard) auf.

## Lizenz

Firmware und Dokumentation: MIT, siehe [LICENSE](LICENSE). Hinweise zu Fremdkomponenten: [NOTICE](NOTICE).
Die Platine gehört zum Projekt von Sven Petersen und steht unter dessen Lizenz.
