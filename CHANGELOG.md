# Änderungen / Changelog

C64 Keyboard Pico. Neueste Version zuerst.

## Doku 2026-11-29 (Firmware unverändert v0.2.7 / firmware unchanged)

### Deutsch

- Umbauanleitung: Abschnitt „5-V-Toleranz und Einschaltreihenfolge“ (Empfehlung, kein Muss). EN des XL63070 an 3V3 des Pico (Pin 36), 10-kΩ-Widerstand EN–VIN auf dem Modul entfernen, C4 ohne LED-Streifen entfernen oder beim Ausschalten über einen zweiten Schalterpol entladen (220 Ω an GND). Bei Martins Tastatur umgesetzt und getestet. Hinweis von Sven Petersen (RP2350: FT-Pins nur mit IOVDD 5-V-tolerant).

### English

- Conversion guide: section "5 V tolerance and power-up order" (recommendation, not a must). XL63070 EN to the Pico's 3V3 (pin 36), remove the 10 kΩ resistor EN–VIN on the module, remove C4 without an LED strip or discharge it through a second switch pole when switching off (220 Ω to GND). Built and tested in Martin's keyboard. Pointed out by Sven Petersen (RP2350: FT pins are 5 V tolerant only with IOVDD present).

## v0.2.7 – 2026-11-28

Erste Veröffentlichung auf GitHub / first public release.

### Deutsch

- Schreibweise „1MHz.de“ im Display und als USB-Hersteller.
- Umbauanleitung komplett überarbeitet: Pinnummern des Pico zu jeder Verbindung, Lage jedes Kontakts in den Buchsen M1 und M2 (kein Pro Micro zum Nachschauen nötig), Pinbelegung des Pico 2 W; dazu eine englische Fassung (docs/CONVERSION.md).
- Neue Bedienungsanleitung (docs/BEDIENUNG.de.md, englisch docs/USAGE.md): Display, Koppeln, Menü und alle Menüpunkte, USB-Betrieb, Akku, Fehlersuche.
- Fotos, Stromverbrauch, Links zu Svens Projekt, Pico64 Keyboard und Flash-Seite. Die Firmware gibt es auch auf der Flash-Seite https://1mhz.de/Pico64/.

### English

- Spelling "1MHz.de" on the display and as USB manufacturer.
- Conversion guide reworked: Pico pin number for every connection, position of every contact in the sockets M1 and M2 (no Pro Micro needed to look it up), Pico 2 W pin assignment; plus an English version (docs/CONVERSION.md).
- New user guide (docs/USAGE.md, German docs/BEDIENUNG.de.md): display, coupling, menu and all entries, USB mode, battery, troubleshooting.
- Photos, power consumption, links to Sven's project, the Pico64 Keyboard and the flash page. The firmware is also on the flash page https://1mhz.de/Pico64/.

## v0.2.6 – 2026-11-28

### Deutsch

- Startbild zeigt „1MHz.de“.
- Menü nur noch mit Prev/Next (kurz = vorwärts, halten = rückwärts mit Wiederholung). Die Tastatur tippt währenddessen weiter auf dem C64. CTRL + C= + F7 öffnet das Menü nicht mehr.

### English

- Start screen shows "1MHz.de".
- Menu with Prev/Next only (short = forward, held = backward with repeat). The keyboard keeps typing on the C64 meanwhile. CTRL + C= + F7 no longer opens the menu.

## v0.2.5 – 2026-11-28

### Deutsch

- Neuer Menüpunkt „USB-Tastatur: Ein / Aus“. Aus = am USB nur die Konsole (z. B. beim Programmieren), keine Tasten an den Rechner.

### English

- New menu entry "USB-Tastatur: Ein / Aus". Off = only the console on USB (e.g. while programming), no keys to the computer.

## v0.2.4 – 2026-11-28

### Deutsch

- Startmelodie doppelt so schnell (Achtel 84 ms statt 167 ms, Pausen 25 ms), etwa 2,7 s.

### English

- Start-up tune twice as fast (eighth 84 ms instead of 167 ms, gaps 25 ms), about 2.7 s.

## v0.2.3 – 2026-11-28

### Deutsch

- Meldungen passen aufs Display: LED-Effekt als „Effekt 2“ groß, Name klein darunter; zu lange Texte automatisch in kleiner Schrift.
- Prev/Next im LED-Modus tun nichts, solange der LED-Streifen aus ist (oder „Auto“ am Akku).

### English

- Messages fit the display: LED effect as "Effekt 2" in big letters, the name small below; texts too long for big letters are shown small.
- Prev/Next in LED mode do nothing while the LED strip is off (or "Auto" on the battery).

## v0.2.2 – 2026-11-28

### Deutsch

- Display aus: neue Stufen 10 s, 30 s, 45 s, 1 min, 1,5 min, 2 min, 3 min, 5 min, nie. Wer vorher „2 min“ oder „nie“ eingestellt hatte, bitte im Menü neu wählen.

### English

- Display off: new steps 10 s, 30 s, 45 s, 1 min, 1.5 min, 2 min, 3 min, 5 min, never. If you had "2 min" or "never" before, please choose again in the menu.

## v0.2.1 – 2026-11-28

### Deutsch

- Startmelodie wie in Svens Originalfirmware: „Are you keeping up with the Commodore?“ (gleiche Noten und Zeiten). Läuft im Hintergrund, die Tastatur ist währenddessen schon bereit. Menüpunkt „Startmelodie: Jingle / kurz“.

### English

- Start-up tune like Sven's original firmware: "Are you keeping up with the Commodore?" (same notes and timing). Plays in the background, the keyboard is ready meanwhile. Menu entry "Startmelodie: Jingle / kurz".

## v0.2.0 – 2026-11-28

### Deutsch

- **Koppeln:** Die Tastatur merkt sich einen Pico64 und verbindet sich nur noch mit ihm. C= + CTRL beim Einschalten oder Menü „Bluetooth: neu koppeln“; gekoppelt wird nur ein Pico64 in 10–40 cm Abstand. Danach Meldung im Display und auf dem C64: „gekoppelt <Adresse> <Version> <Versorgung>“.
- Erster Test bei Martin: Verbindung zum Pico64 per Bluetooth funktioniert.

### English

- **Coupling:** the keyboard remembers one Pico64 and only connects to it. C= + CTRL while switching on or menu "Bluetooth: neu koppeln"; only a Pico64 10–40 cm away is taken. Then a message on the display and on the C64: "gekoppelt <address> <version> <supply>".
- First test by Martin: Bluetooth connection to the Pico64 works.

## v0.1.0 – 2026-11-28

### Deutsch

- Erste Version: Pico 2 W statt Pro Micro + PCF8575 auf dem C64 Keyboard (Standardversion) von Sven Petersen.
- Bluetooth oder Kabel (J6) zum Pico64 Keyboard, USB-Tastatur (MiSTer, PC/Mac DE/US, neu: VICE positionsgleich).
- Prev/Next: LED-Effekt oder Emulator-Tasten; beide 1 s halten = Konfigurationsmenü auf dem OLED.
- Pico 2 W auf einer CBM2-Keyboard-Platine als Trägerplatine (Lademodul, Akku, Kabelbuchse J2); J1 per Kabel an die leeren Buchsen M1/M2 von Svens Platine.
- Lautsprecher, LED-Streifen (Standard aus), Akku mit Spannungsanzeige über VSYS.
- Svens Platine bekommt 5,0 V aus einem Buck-Boost-Modul XL63070 an VSYS: TL7705 und die ganze Platine laufen unverändert weiter. Power-LED wird nicht mehr benutzt.
- Übersetzt mit Pico SDK 2.2.0, **noch nicht auf der Hardware getestet**.

### English

- First version: Pico 2 W instead of Pro Micro + PCF8575 on the C64 Keyboard (standard version) by Sven Petersen.
- Bluetooth or cable (J6) to the Pico64 Keyboard, USB keyboard (MiSTer, PC/Mac DE/US, new: VICE positional).
- Prev/Next: LED effect or emulator keys; hold both for 1 s = config menu on the OLED.
- Pico 2 W on a CBM2 Keyboard PCB as carrier (charger, battery, cable socket J2); J1 cabled to the empty sockets M1/M2 of Sven's PCB.
- Speaker, LED strip (off by default), battery with voltage display via VSYS.
- Sven's PCB gets 5.0 V from a buck-boost module XL63070 on VSYS: the TL7705 and the whole PCB keep working. The power LED is no longer used.
- Built with Pico SDK 2.2.0, **not yet tested on the hardware**.
