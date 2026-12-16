# Änderungen / Changelog

C64 Keyboard Pico. Neueste Version zuerst.

## v0.2.16 – 2026-12-16

### Deutsch

Erste Veröffentlichung seit v0.2.13 – enthält auch 0.2.14 und 0.2.15 (unten, nicht einzeln veröffentlicht):
C64 Ultimate mit RESTORE + Next / Prev, bis zu 4 Pico64 mit Profilen, Wechsel per C= + Next / Prev oder
C= 1,5 s + / −, Sicherung auf der Einstellungsseite.

- **F-Tasten-Sätze:** 3 Sätze mit je 8 Texten. **C= allein 1,5 s halten, dann 1 / 2 / 3** wählt den Satz (Display z. B. `F-Satz 2 Turbo Ass`); jedes Profil (jeder C64, das Kabel) merkt sich seinen Satz. Neuer Menüpunkt 17 „F-Satz“ (Prev = Satz, Namen tippen), das Menü hat jetzt 24 Punkte. Die bisherigen Texte sind Satz 1.
- Konsole `!ms`, `!ms<n>`, `!mn<n> <name>`; Einstellungsseite: Satz und Name über den F-Tasten, Sicherung aller Sätze, Zurückladen in einen wählbaren Satz.
- **SHIFT kommt nicht mehr abhanden:** beim Abspielen geht SHIFT (CTRL, C=) 25 ms vor der Taste runter und danach hoch – auch bei den getippten Meldungen. Vorher kam am C64U ab und zu „lo“ statt „lO“ oder „2“ statt „\"“ an.
- Von Martin getestet, auch am C64U.

### English

First release since v0.2.13 – includes 0.2.14 and 0.2.15 (below, not released on their own): C64 Ultimate
with RESTORE + Next / Prev, up to 4 Pico64 with profiles, switching with C= + Next / Prev or C= 1.5 s + / −,
backup on the settings page.

- **F-key sets:** 3 sets of 8 texts. **Hold C= alone 1.5 s, then 1 / 2 / 3** chooses the set (display e.g. `F-Satz 2 Turbo Ass`); every profile (every C64, the cable) keeps its own set. New menu entry 17 "F-Satz" (Prev = set, type the name), the menu now has 24 entries. The texts you had are set 1.
- Console `!ms`, `!ms<n>`, `!mn<n> <name>`; settings page: set and name above the F keys, backup of all sets, loading back into a set of your choice.
- **SHIFT no longer gets lost:** when playing, SHIFT (CTRL, C=) goes down 25 ms before the key and up after it – also for the typed messages. Before, the C64U sometimes got "lo" instead of "lO" or "2" instead of "\"".
- Tested by Martin, also on the C64U.

## v0.2.15 – 2026-12-16

### Deutsch

- **Bis zu 4 Pico64 gekoppelt:** C= + CTRL beim Einschalten (oder Menü „Bluetooth“) koppelt einen weiteren **dazu**, die anderen bleiben. Sind mehrere an, nimmt die Tastatur den mit dem stärksten Signal. Eine schon gekoppelte Tastatur behält ihren Pico64.
- **Profile:** jeder Pico64 (und das Kabel) hat eigene Einstellungen – Kernal, Prev/Next, LED-Streifen. Beim Verbinden wird das Profil geladen, das Display zeigt z. B. „Profil C64U“. Menü „Profil-Name“ (tippen, bis 10 Zeichen) und „Profil loeschen“.
- **Zu einem anderen C64 wechseln:** C= + Next / Prev oder C= 1,5 s allein halten, dann + / − (gleich bei CBM2- und C64-Tastatur). Ausgeschaltete C64 werden übersprungen.
- Einstellungsseite: Bereich „C64 & Profile“ (Namen, vergessen, wechseln, dazu koppeln). Konsole `!c`, `!cn`, `!cp`, `!cf1`…`!cf5`, `!=pname`.
- **Sicherung auf der Einstellungsseite:** alles, nur F-Tasten oder nur Kernal-Namen als Datei sichern und zurückladen – auch auf ein anderes Gerät, Kernal-Namen in eine wählbare Liste 1–3. Dafür nimmt die Konsole lange Texte stückweise an (`!m<n>+<text>`) und versteht aufgenommene Tasten wie `{CTRL+3}`.
- Mit zwei Tastaturen und zwei C64 mit Pico64 nebeneinander getestet.

### English

- **Up to 4 coupled Pico64:** C= + CTRL while switching on (or menu "Bluetooth") couples one **more**, the others stay. With several on, the keyboard takes the strongest signal. A keyboard coupled before keeps its Pico64.
- **Profiles:** every Pico64 (and the cable) has its own settings – kernal, Prev/Next, LED strip. Loaded on connecting, the display shows e.g. "Profil C64U". Menu "Profil-Name" (type, up to 10 characters) and "Profil loeschen".
- **Switching to another C64:** C= + Next / Prev or hold C= alone 1.5 s, then + / − (the same on the CBM2 and C64 keyboards). C64 switched off are skipped.
- Settings page: section "C64 & profiles" (names, forget, switch, couple one more). Console `!c`, `!cn`, `!cp`, `!cf1`…`!cf5`, `!=pname`.
- **Backup on the settings page:** save everything, only the F keys or only the kernal names as a file and load it back – also onto another device, kernal names into a list 1–3 of your choice. For this the console takes long texts in pieces (`!m<n>+<text>`) and reads recorded keys like `{CTRL+3}`.
- Tested with two keyboards and two C64 with a Pico64 side by side.

## v0.2.14 – 2026-12-15

### Deutsch

- **C64 Ultimate:** mit dem Pico64 0.15.2 im C64U und Menü „Kernal“ = „Aus“ ist **RESTORE + Next = Menü** und **RESTORE + Prev = Freeze** (wie in Sven Petersens Firmware). Die Tastatur schickt dafür RESTORE + M / F an den Pico64, das Display zeigt „C64U Menue“ / „C64U Freeze“.
- Nach RESTORE + Next / Prev oder RESTORE + M / F / P (Kernal „Aus“) kein Reset-Ton und keine Reset-Anzeige mehr für diesen Druck.

### English

- **C64 Ultimate:** with the Pico64 0.15.2 in a C64U and the menu "Kernal" = "Aus" (off), **RESTORE + Next = menu** and **RESTORE + Prev = freeze** (like Sven Petersen's firmware). The keyboard sends RESTORE + M / F to the Pico64, the display shows "C64U Menue" / "C64U Freeze".
- After RESTORE + Next / Prev or RESTORE + M / F / P (kernal "Aus") no reset beep and no reset message for that press.

## v0.2.13 – 2026-12-06

### Deutsch

- **Eigene Texte auf CTRL + F1 … F8:** kurz = abspielen, 2 s halten = aufnehmen (direkt auf der Tastatur tippen, geht wie immer an den C64), CTRL + F-Taste = Ende. 8 Texte mit je 500 Tasten (mit SHIFT, CTRL, C=), eigener Flash-Bereich. Auch im Menü „F-Texte“ und über die Konsole (`!m`). Gleiche Bedienung wie die Makros im Pico64 0.15.1.
- **RESTORE + 1 … 8** wird jetzt auch im Display angezeigt (vorher nur Prev / Next).
- **RESTORE lange halten:** Ton und Anzeige, wenn der Pico64 den Reset (nach gut 3 s) und den Hard-Reset auslöst (passend zum Pico64 0.15.1: 2 s / 4 s nach dem Weitergeben).
- **Menü „Kernal“** mit 8 oder 7 Kernal je Liste – 7 für den C64C-Umschalter (Pico64 `!km7`), Prev / Next laufen dann bei 7 um.
- **Einstellungen im Browser:** [1mhz.de/Pico64/konsole.html](https://1mhz.de/Pico64/konsole.html) (Web Serial, Chrome/Edge) – alle Menüpunkte, Kernal-Namen und Texte zum Anklicken. Dafür neu `!?` (alles als Datenzeilen) und `!=<key> <wert>` (eine Einstellung setzen, sofort gespeichert).
- Makro-Zeichen: `"` und `*` gingen nicht (standen versehentlich in einem Kommentar), neu `# & ' < > ? [ ] ^`.

### English

- **Your own texts on CTRL + F1 … F8:** short = play, held 2 s = record (type on the keyboard, it goes to the C64 as always), CTRL + F key = end. 8 texts of 500 keys each (with SHIFT, CTRL, C=), own flash area. Also in the menu "F-Texte" and from the console (`!m`). Same handling as the macros in the Pico64 0.15.1.
- **RESTORE + 1 … 8** now shows on the display too (before: only Prev / Next).
- **Holding RESTORE:** beep and display when the Pico64 does the reset (after a good 3 s) and the hard reset (matching the Pico64 0.15.1: 2 s / 4 s after RESTORE goes out).
- **Menu "Kernal"** with 8 or 7 kernals per list – 7 for the C64C switch (Pico64 `!km7`), Prev / Next then wrap at 7.
- **Settings in the browser:** [1mhz.de/Pico64/konsole.html](https://1mhz.de/Pico64/konsole.html) (Web Serial, Chrome/Edge) – all menu entries, kernal names and texts by clicking. For it: new `!?` (everything as data lines) and `!=<key> <value>` (set one setting, stored at once).
- Macro characters: `"` and `*` did not work (they ended up inside a comment by mistake), new `# & ' < > ? [ ] ^`.

## v0.2.12 – 2026-12-03

### Deutsch

- **Kernal wechseln mit RESTORE + Prev / Next** (wie in Sven Petersens Original-Firmware, für den Pico64 ab 0.15.0): RESTORE halten, Prev/Next antippen (auch mehrmals, das Display zeigt `Kernal n ?` mit Namen), beim Loslassen von RESTORE wechselt der Pico64 den Kernal mit einem Reset. RESTORE wird dafür kurz zurückgehalten; allein gedrückt bleibt es RESTORE (kurz beim Loslassen, länger als 1 s gehalten geht es durch).
- **Menü „Kernal“** (Aus / Liste 1 / 2 / 3) und **„Kernal-Namen“**: je Liste 8 Namen bis 12 Zeichen, direkt auf der Tastatur eingetippt.
- **Startbild** mit eingeschalteter Kernal-Wahl: Kernal-Name groß, darunter Verbindung mit 1MHz.de und `K1 Liste 1` mit Akkustand.
- **VICE am USB:** RESTORE + Prev / Next = Alt+8 (Diskette) / Alt+C (Modul), MiSTer: F12; Soft-/Hard-Reset jetzt nach **3 s / 5 s** (wie Sven).
- Shift Lock: die Firmware wartet beim Start, bis die 5 V stehen, und prüft 5 s lang nach. Neue Konsolenbefehle zur Fehlersuche: `!l` Start-Protokoll, `!rp` Reset-Impuls, `!rl` GP22 5 s Low (zum Messen an M2 Pin 11).
- Doku: Prüfhinweis für `!C64RES` (5 V an M2 Pin 11, `!rl` muss die Shift-Lock-LED ausschalten).

### English

- **Switching the kernal with RESTORE + Prev / Next** (like Sven Petersen's original firmware, for the Pico64 0.15.0 or newer): hold RESTORE, tap Prev/Next (several times if you like, the display shows `Kernal n ?` with the name), on releasing RESTORE the Pico64 switches the kernal with one reset. RESTORE is held back briefly for this; pressed alone it stays RESTORE (short: on release, held longer than 1 s: it goes through).
- **Menu "Kernal"** (off / list 1 / 2 / 3) and **"Kernal-Namen"**: 8 names of up to 12 characters per list, typed straight on the keyboard.
- **Start screen** with the kernal choice on: kernal name big, below it the connection with 1MHz.de and `K1 Liste 1` with the battery level.
- **VICE on USB:** RESTORE + Prev / Next = Alt+8 (disk) / Alt+C (cartridge), MiSTer: F12; soft / hard reset now after **3 s / 5 s** (like Sven).
- Shift Lock: the firmware waits for the 5 V at start-up and checks for 5 s. New console commands for troubleshooting: `!l` start log, `!rp` reset pulse, `!rl` GP22 low for 5 s (to measure on M2 pin 11).
- Docs: check for `!C64RES` (5 V on M2 pin 11, `!rl` must switch the Shift Lock LED off).

## v0.2.11 – 2026-12-02

### Deutsch

- Die Meldungen auf dem C64 (CTRL + C= + F1 und „gekoppelt …“) enden mit SHIFT + RETURN: der Cursor steht danach am Anfang der nächsten Zeile, ohne SYNTAX ERROR.
- Textpuffer für diese Meldungen auf 63 Zeichen vergrößert (mit langen Versionsnummern wurde das Ende abgeschnitten).
- Doku: Tastenkombinationen für den Pico64 ab 0.15.0 (CTRL + C= + F3 Info, F5 Kernal-Umschaltung an/aus, RESTORE + 1 … 8 Kernal, RESTORE lange halten Reset / Hard-Reset).

### English

- The messages on the C64 (CTRL + C= + F1 and "gekoppelt …") end with SHIFT + RETURN: the cursor then stands at the start of the next line, no SYNTAX ERROR.
- Text buffer for these messages enlarged to 63 characters (with long version numbers the end was cut off).
- Docs: key combinations for the Pico64 0.15.0 or newer (CTRL + C= + F3 info, F5 kernal switching on/off, RESTORE + 1 … 8 kernal, hold RESTORE for reset / hard reset).

## v0.2.10 – 2026-11-30

### Deutsch

- **Shift Lock am Kabel:** Nach längerer Pause kommt die 5-V-Seite mit der C64-Versorgung langsamer hoch, und das Shift-Lock-Flipflop konnte nach dem ersten Reset-Impuls noch kippen. Die Firmware prüft jetzt 3 s lang nach dem Start nach und schickt bei gesetztem Shift Lock weitere Impulse (alle 300 ms, höchstens 5). Die LED leuchtet dann höchstens kurz auf.

### English

- **Shift Lock on the cable:** after a longer break the 5 V side comes up more slowly with the C64's supply, and the Shift Lock flip-flop could still flip after the first reset pulse. The firmware now checks for 3 s after the start and sends more pulses while Shift Lock is set (every 300 ms, at most 5). The LED then lights up briefly at most.

## v0.2.9 – 2026-11-30

### Deutsch

- **Shift Lock nach dem Einschalten immer aus:** Der TL7705 auf Svens Platine löscht das Shift-Lock-Flipflop beim Einschalten nicht zuverlässig, wenn man nach kurzer Pause wieder einschaltet (C7 noch geladen). Die Firmware zieht jetzt gleich nach dem Einschalten der 5 V `!C64RES` für 20 ms über **GP22** auf Low – auch nach dem Aufwachen aus dem Ruhemodus. Idee von Sven Petersen.
- **Kabel geändert:** J2 Pin 2 geht **nicht mehr zum Pico64**, sondern an **M2 Pin 11** (`!C64RES`) auf Svens Platine, am einfachsten mit einem kleinen Adapter im Kabel. Die bisherige Kabelerkennung über GP22 entfällt.
- **Neuer Menüpunkt „Betrieb“:** Akku (Bluetooth) oder Kabel. Mit „Kabel“ ist Bluetooth aus, kein Ruhemodus nach Zeit, das Display zeigt `Pico64` / `Kabelverbindung`. Die Akku-leer-Abschaltung bleibt auch dann aktiv.
- Das Display wird alle 3 s neu eingerichtet, solange es an ist (das Modul startet bei einem Einbruch der 5 V neu und blieb dann dunkel).
- Umbauanleitung: der Entladewiderstand am zweiten Schalterpol ist gestrichen – er belastete am Kabel die ohnehin knappe Versorgung (Display aus, Shift Lock an, ungewolltes Menü). Stattdessen C4 entfernen oder durch 100 µF ersetzen.

### English

- **Shift Lock always off after switching on:** the TL7705 on Sven's PCB does not reliably clear the Shift Lock flip-flop when switched on again after a short break (C7 still charged). The firmware now pulls `!C64RES` low for 20 ms through **GP22** right after switching on the 5 V – also after waking up from the sleep mode. Idea by Sven Petersen.
- **Cable changed:** J2 pin 2 **no longer goes to the Pico64** but to **M2 pin 11** (`!C64RES`) of Sven's PCB, easiest with a small adapter in the cable. The cable detection through GP22 is gone.
- **New menu entry "Betrieb":** battery (Bluetooth) or cable. With "Kabel" Bluetooth is off, no sleep after time, the display shows `Pico64` / `Kabelverbindung`. The battery-empty shut-off stays active.
- The display is set up again every 3 s while it is on (the module restarts on a dip of the 5 V and stayed dark).
- Conversion guide: the discharge resistor on the second switch pole is gone – on the cable it loaded the already low supply (display off, Shift Lock on, unwanted menu). Remove C4 or replace it with 100 µF instead.

## v0.2.8 – 2026-11-30

### Deutsch

- **Ruhemodus am Akku:** nach 5 / **10** / 20 / 30 min ohne Taste (Menü „Ruhemodus“, auch „nie“) schlafen Display, Bluetooth und Pico. Vorher piept die Tastatur 1 min und 30 s vorher und zeigt es an, jede Taste bricht ab. Aufwecken mit einer Buchstaben- oder Zifferntaste (Neustart ohne Startmelodie, steigende Töne, „Aufgewacht“), die Verbindung zum Pico64 ist nach 1–2 s wieder da. Sofort schlafen: CTRL + C= + F7. Am USB und am Kabel kein Ruhemodus.
- **Menü „Ruhemodus-Toene“:** Warn-, Einschlaf- und Wecktöne kommen auch bei „Ton: Aus“ und lassen sich nur hier bewusst abschalten.
- **Akku-Warnung:** unter 3,40 V Warnton und „Akku schwach“, unter 3,30 V „Akku leer“ und Ruhemodus (die Schutzschaltung DW01 trennt erst bei etwa 2,4 V).
- **Empfohlener Umbau: EN des XL63070 an GP27 (Pin 32) + 100 kΩ nach GND** statt an 3V3. Die Firmware schaltet damit die ganze 5-V-Seite im Ruhemodus ab. Gemessen am Akku: Ruhemodus **3,9 mA** (mit EN an 3V3: 15,9 mA), wach 52,8 mA (Display aus) / 62,7 mA (Display an). **Firmware vor 0.2.8 schaltet GP27 nicht** – mit diesem Umbau also mindestens 0.2.8 aufspielen.
- Im Ruhemodus werden die Leitungen zur 5-V-Seite auf Low gelegt (keine schwebenden Eingänge), das Wecken prüft nach 30 ms, ob wirklich eine Taste gedrückt ist (Störimpulse wecken nicht). Das Display wird nach dem Aufwachen sicherheitshalber neu eingerichtet.
- Konsole: `!z` sofort schlafen, `!zt<min>` Testzeit bis zum Neustart.
- Umbauanleitung: Hinweis zum Entladewiderstand am zweiten Schalterpol – nach kurzem Aus/Ein (10–30 s) kann Shift Lock gesetzt sein.

### English

- **Sleep mode on the battery:** after 5 / **10** / 20 / 30 min without keys (menu "Ruhemodus", also "never") the display, Bluetooth and the Pico go to sleep. The keyboard beeps 1 min and 30 s before and shows it, any key cancels. A letter or digit key wakes it up (restart without the start-up tune, rising tones, "Aufgewacht"); the link to the Pico64 is back after 1–2 s. Sleep right now: CTRL + C= + F7. No sleep mode on USB or on the cable.
- **Menu "Ruhemodus-Toene":** warning, sleep and wake-up tones also sound with "Ton: Aus" and can be switched off only here, on purpose.
- **Battery warning:** below 3.40 V a warning tone and "Akku schwach", below 3.30 V "Akku leer" and sleep mode (the DW01 protection cuts off only at about 2.4 V).
- **Recommended modification: EN of the XL63070 to GP27 (pin 32) + 100 kΩ to GND** instead of 3V3. The firmware then switches off the whole 5 V side in the sleep mode. Measured at the battery: sleep mode **3.9 mA** (with EN on 3V3: 15.9 mA), awake 52.8 mA (display off) / 62.7 mA (display on). **Firmware before 0.2.8 does not switch GP27** – with this modification use 0.2.8 or later.
- In the sleep mode the lines to the 5 V side are driven low (no floating inputs); waking up checks after 30 ms that a key is really pressed (spikes do not wake it). The display is set up again after waking up, to be safe.
- Console: `!z` sleep now, `!zt<min>` test time until restart.
- Conversion guide: note on the discharge resistor on the second switch pole – after a short off/on (10–30 s) Shift Lock may be set.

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
