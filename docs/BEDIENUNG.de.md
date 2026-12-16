# Bedienungsanleitung: C64 Keyboard Pico

*English version: [USAGE.md](USAGE.md)*

Diese Anleitung beschreibt die Bedienung der fertig umgebauten Tastatur. Wie man sie baut, steht in
der [Umbauanleitung](UMBAU.de.md).

![Display](images/display.jpg)

## Inhalt

1. [Einschalten](#1-einschalten)
2. [Das Display](#2-das-display)
3. [Mit dem C64 verbinden](#3-mit-dem-c64-verbinden)
4. [Die Taster Prev und Next](#4-die-taster-prev-und-next)
5. [Das Menü](#5-das-menü)
6. [Alle Menüpunkte](#6-alle-menüpunkte)
7. [Als USB-Tastatur am Rechner](#7-als-usb-tastatur-am-rechner)
8. [Akku](#8-akku)
9. [Tastenkombinationen auf einen Blick](#9-tastenkombinationen-auf-einen-blick)
10. [Wenn etwas nicht geht](#10-wenn-etwas-nicht-geht)

## 1. Einschalten

- **Am Akku:** mit dem Schalter (bzw. Jumper J3) einschalten.
- **Am USB:** das USB-Kabel am Pico einstecken. Dann läuft die Tastatur auch ohne Akku.
- **Am Kabel zum Pico64:** Das Kabel versorgt die Tastatur vom C64 aus.

Beim Einschalten erscheint das Startbild, und der Lautsprecher spielt die Startmelodie
„Are you keeping up with the Commodore?“. Die Tastatur ist sofort bereit, die Melodie läuft im
Hintergrund.

## 2. Das Display

Im Normalbetrieb zeigt das Display (0,91", 128 × 32 Punkte):

| Zeile | Inhalt | Beispiel |
|---|---|---|
| oben, groß | Verbindung | `Pico64` (Bluetooth oder Kabel), `USB` |
| oben rechts | | `1MHz.de` |
| dritte Zeile | Einzelheiten | `Bluetooth 03ec` (gekoppelter Pico64), `Kabelverbindung`, `Ausgabe PC DE` (USB) |
| unten | Versorgung | `Akku 3.92V 80%`, `USB 4.78V`, `Kabel 4.70V` |

Solange keine Verbindung besteht, steht oben klein `Suche Pico64 ...` oder `keine Verbindung`.

**Meldungen** (z. B. nach einem Tastendruck auf Prev/Next) stehen 2 Sekunden lang groß im Display,
danach kommt wieder das Startbild.

**Display aus:** Nach der eingestellten Zeit ohne Tastendruck schaltet sich das Display ab
(Standard 30 s). Das spart Strom. Jede Taste schaltet es wieder ein, der Tastendruck geht trotzdem
normal an den C64.

Bei einem 0,96"- oder 1,3"-Display (128 × 64) zeigt das Startbild zusätzlich den LED-Effekt, die
Funktion der Prev/Next-Taster und die Firmware-Version.

**Mit eingeschalteter Kernal-Wahl** (Menü „Kernal“, Abschnitt 4) steht der Kernal-Name groß oben,
darunter klein die Verbindung (`Pico64 BT 03ec  1MHz.de`) und `K1 Liste 1` mit dem Akkustand.

## 3. Mit dem C64 verbinden

Im C64 steckt ein [Pico64 Keyboard](https://github.com/do2mad/pico64-keyboard). Die Tastatur
verbindet sich damit auf zwei Wegen:

- **Bluetooth:** einfach einschalten. Die Tastatur sucht ihren Pico64 und verbindet sich selbst,
  ohne PIN. Das Display zeigt dann `Pico64`.
- **Kabel:** das 4-polige Kabel (mit Adapter, siehe [Umbau-Anleitung](UMBAU.de.md#8-kabel-zum-pico64))
  an J2 der Tastatur und J3 des Pico64 stecken und im Menü **„Betrieb: Kabel“** wählen. Bluetooth ist
  dann aus, und die Tastatur reagiert so schnell wie eine eingebaute (3–5 ms). Das Display zeigt
  `Pico64` und darunter `Kabelverbindung`. Zurück zum Akku: „Betrieb: Akku (Bluetooth)“.

### Koppeln: die Tastatur an bestimmte C64 binden

Die Tastatur merkt sich **bis zu 4 Pico64** (ab 0.2.15) und verbindet sich nur mit ihnen. Das ist
wichtig, wenn mehrere C64 mit Pico64 im Raum stehen. Sind mehrere davon an, nimmt sie den mit dem
stärksten Signal.

1. **C= und CTRL gedrückt halten und dabei einschalten.** Alternativ im Menü „Bluetooth“ wählen
   (siehe unten). Eine neue Tastatur koppelt beim ersten Einschalten von selbst. Die schon
   gekoppelten Pico64 bleiben; sind es 4, ersetzt der neue den am längsten nicht benutzten.
2. Das Display zeigt `Koppeln: nah an C64`, die LED am Pico blinkt schnell.
3. Die Tastatur **10–40 cm an den gewünschten C64** halten. Bei geschlossenem Gehäuse eher dichter.
4. Nach wenigen Sekunden zeigt das Display `Gekoppelt Pico64 03ec`. Auf dem C64-Bildschirm erscheint
   z. B. `gekoppelt 03ec c64kbp v0.2.12 akku 3.92v 80%`. Die vier Zeichen nach „gekoppelt“ sind die
   Kennung des Pico64.

Danach ist die Entfernung egal. Die Tastatur verbindet sich auch nach dem Aus- und Einschalten nur
noch mit den gekoppelten Pico64.

### Profile: jeder C64 mit eigenen Einstellungen (ab 0.2.15)

Jeder gekoppelte Pico64 hat ein eigenes **Profil**. Beim Verbinden lädt die Tastatur es automatisch,
das Display zeigt kurz z. B. `Profil C64U` und `Kernal aus`. So steht am C64U „Kernal = Aus“, am C64C
die Liste mit 7 Kernals und am Brotkasten die mit 8 – ohne umzustellen.

- **Im Profil:** Kernal (Aus / Liste, 7 oder 8, aktueller Kernal), Prev/Next, LED-Streifen (an/aus,
  Effekt, Helligkeit). **Für alle gleich:** Display, Ton, Ruhemodus, Betrieb, LED-Anzahl,
  Kernal-Namen und USB.
- Ein neues Profil startet mit den gerade aktiven Einstellungen. Das Kabel hat ein eigenes Profil.
- Eine schon vor 0.2.15 gekoppelte Tastatur behält ihren Pico64 als Profil 1 mit allen Einstellungen.
- **Name:** Menü „Profil-Name“ – Prev wählt P1 … P4 / Kabel, dann den Namen tippen (bis 10 Zeichen).
  Das Startbild zeigt dann `BT C64U` statt der Kennung.
- **Löschen:** Menü „Profil loeschen“ – Prev wählt, RETURN vergisst den Pico64 samt Einstellungen.
- Auch auf der [Einstellungsseite](https://1mhz.de/Pico64/konsole.html) unter „C64 & Profile“.

### Zu einem anderen C64 wechseln (ab 0.2.15)

| Tasten | Wirkung |
|---|---|
| **C= halten + Next** | zum nächsten C64 |
| **C= halten + Prev** | zum vorigen C64 |
| **C= allein 1,5 s halten**, dann **+** / **−** | nächster / voriger C64 (das Display zeigt „C64 wechseln“) |

Die Tastatur trennt, sucht etwa 1,5 s nach den gekoppelten Pico64 und nimmt den nächsten in der
Reihenfolge P1 → P4, der gerade an ist. Ausgeschaltete werden übersprungen; ist kein anderer an,
verbindet sie sich wieder mit dem alten. + und − gehen dabei nicht an den C64. Nur mit Bluetooth.

## 4. Die Taster Prev und Next

Die beiden Taster unter der Leertaste haben zwei Aufgaben:

**Im Normalbetrieb**, je nach Einstellung im Menü (Punkt „Prev/Next“):

| Einstellung | Prev | Next |
|---|---|---|
| **LED-Effekt** (Standard) | vorheriger LED-Effekt | nächster LED-Effekt |
| **Emulator** | VICE: Alt+8 (Diskette einlegen), MiSTer: F12 (Menü) | VICE: Alt+C (Modul einlegen), MiSTer: F12 |

Ist der LED-Streifen aus, tun Prev und Next im LED-Modus nichts. Die Emulator-Tasten gehen nur,
wenn die Tastatur per USB an einem Rechner hängt.

**Beide zusammen 1 Sekunde halten** öffnet das Menü.

### Kernal wechseln: RESTORE + Prev / Next

Mit einem Kernal-Umschalter im C64 und dem [Pico64 ab 0.15.0](https://github.com/do2mad/pico64-keyboard#kernal-umschaltung-und-reset)
(dort die Kernal-Funktion eingeschaltet) wählt die Tastatur den Kernal – wie in Sven Petersens
Original-Firmware:

1. Im Menü „Kernal“ eine Liste wählen (Liste 1–3, je 8 Namen, siehe „Kernal-Namen“).
2. **RESTORE gedrückt halten**, innerhalb einer Sekunde **Prev** (zurück) oder **Next** (weiter)
   antippen – auch mehrmals. Das Display zeigt `Kernal 4 ?` und den Namen, solange RESTORE gehalten
   wird.
3. **RESTORE loslassen:** erst jetzt wechselt der Pico64 den Kernal, mit Reset – nur einmal, egal
   wie oft geblättert wurde.

Damit das nicht beim Tippen passiert, braucht es immer RESTORE dazu. RESTORE allein bleibt RESTORE:
kurz gedrückt geht es beim Loslassen an den C64 (RUN/STOP + RESTORE funktioniert), länger als eine
Sekunde gehalten geht es durch (langes Halten = Reset / Hard-Reset am Pico64). Die Tastatur kennt nur
den Kernal, den sie selbst zuletzt gewählt hat.

**Am USB mit VICE** bedeutet RESTORE + Prev / Next **Alt+8** (Diskette) / **Alt+C** (Modul), mit
MiSTer **F12** – ebenfalls wie bei Sven.

Ab 0.2.13 zeigt das Display auch die Wahl mit **RESTORE + 1 … 8**. Hält man RESTORE lange, piept die
Tastatur, wenn der Pico64 den Reset auslöst (Pico64 0.15.1: 1 s Rückhalt + 2 s = gut 3 s), und doppelt
beim Hard-Reset (2 s später). Für den **C64C-Umschalter** (7 Kernals, Pico64 `!km7`) im Menü „Kernal“
die Liste mit „7 Kernal“ wählen – dann laufen Prev / Next bei 7 um.

### C64 Ultimate: RESTORE + Next / Prev = Menü / Freeze (ab 0.2.14)

Steckt der [Pico64 ab 0.15.3](https://github.com/do2mad/pico64-keyboard#c64-ultimate-c64u-ab-0152) im
**C64 Ultimate**, bedient er dessen Taster. Wie in Sven Petersens Firmware:

| Tasten | C64U |
|---|---|
| RESTORE halten + **Next** | Menü |
| RESTORE halten + **Prev** | Freeze |
| RESTORE + M / F / P | Menü / Freeze / Ausschalten |
| RESTORE 2 s halten | Reset (mit Ton) |

- Im Menü **„Kernal“ = „Aus“** stellen. Sonst hält die Tastatur RESTORE 1 s für die Kernal-Wahl zurück
  und RESTORE + Prev / Next wechselt den Kernal statt Menü / Freeze.
- Die Tastatur schickt dem Pico64 RESTORE + M bzw. RESTORE + F; das Display zeigt „C64U Menue“ bzw.
  „C64U Freeze“. Danach (und nach RESTORE + M / F / P) gibt es für diesen Druck weder Ton noch
  „Reset“-Anzeige – der Pico64 macht dann auch keinen Reset.
- Mit RESTORE allein lange gehalten erscheint nach 4 s noch „Hard-Reset“; den macht der Pico64 im C64U
  nicht.

### Eigene Texte: CTRL + F1 … F8

Ab 0.2.13 merkt sich die Tastatur **8 Texte** mit je 500 Tasten (mit SHIFT, CTRL und C=, also auch
RETURN, Cursor, Farben und Grafikzeichen):

- **CTRL + F1 / F3 / F5 / F7** kurz, mit SHIFT **F2 / F4 / F6 / F8**: Text abspielen.
- **CTRL + F-Taste 2 s halten:** Aufnahme in diese Taste (Ton, Display „Aufnahme“). Dann ganz normal
  tippen – alles geht wie immer an den C64. **CTRL + F-Taste** beendet und speichert.
- Oder im Menü „F-Texte“: Prev wählt die Taste, RETURN startet die Aufnahme.
- Beim Abspielen geht SHIFT (CTRL, C=) 25 ms vor der Taste runter und danach wieder hoch, wie beim
  Tippen von Hand (ab 0.2.16 – vorher wurde am C64U ab und zu „lo“ statt „lO“ getippt).
- Beim Laden fragt der C64 die Tastatur nicht ab – für „Laden und danach LIST“ den Tastaturpuffer
  nutzen: `poke631,76:poke632,201:poke633,13:poke198,3:lO"$",8` + RETURN als Text aufnehmen.
- Konsole: `!m` Liste, `!m1 text` setzen (`|` = RETURN), `!m1-` leeren, `!mr1` / `!mp1`.

### F-Tasten-Sätze (ab 0.2.16)

Es gibt **3 Sätze** mit je 8 Texten, z. B. einen für BASIC, einen für den Assembler und einen für
Spiele. Die bisherigen Texte sind Satz 1.

- **C= allein 1,5 s halten, dann 1 / 2 / 3:** Satz wählen. Das Display zeigt z. B. `F-Satz 2 Turbo Ass`,
  die Ziffer geht nicht an den C64.
- **Jeder C64 (Profil) merkt sich seinen Satz**, auch das Kabel. Wechselt man den C64, kommt sein Satz mit.
- Menü „F-Satz“: Prev wählt den Satz, den Namen auf der Tastatur tippen (bis 10 Zeichen).
- Aufnehmen, Abspielen und Leeren gelten immer für den gewählten Satz.
- Konsole: `!ms` Liste, `!ms2` Satz 2 wählen, `!mn2 Turbo Ass` Namen geben.
- Einstellungsseite: Satz und Name über den F-Tasten; die Sicherung nimmt alle Sätze mit und lädt
  jeden in einen wählbaren Satz zurück – so lassen sich fertige Sätze auf andere Tastaturen verteilen.
- Der Pico64 ab 0.15.1 hat dieselbe Bedienung für die echte C64-Tastatur, mit eigenen Makros. Die
  Tastatur fängt CTRL + F-Taste selbst ab, der Pico64 bekommt es von ihr nicht.

## 5. Das Menü

**Öffnen:** Prev und Next zusammen **1 Sekunde** halten. Ein kurzer Ton bestätigt.

Das Display zeigt dann:

```
 Menue 3/20            ← welcher Punkt von wie vielen
 LED-Effekt            ← Name des Menüpunkts
 ▶ 1 Regenbogen 1      ← aktueller Wert
 Next:Punkt Prev:Wert  ← Hilfe
```

**Bedienen** – nur mit Prev und Next:

| Taster | Wirkung |
|---|---|
| **Next** kurz | zum **nächsten** Menüpunkt |
| **Next** halten (ab 0,7 s) | zum **vorherigen** Menüpunkt, wiederholt sich, solange man hält |
| **Prev** kurz | Wert **weiterschalten** (+) |
| **Prev** halten (ab 0,7 s) | Wert **zurückschalten** (−), wiederholt sich, solange man hält |

**Schließen:** Prev und Next zusammen **1 Sekunde** halten, oder den letzten Punkt „Ende“ mit Prev
bestätigen. Nach 60 Sekunden ohne Prev/Next schließt sich das Menü von selbst. Beim Schließen wird
alles gespeichert, das Display zeigt kurz „Gespeichert“. Die Einstellungen bleiben auch beim
Ausschalten und bei einem Firmware-Update erhalten.

**Während das Menü offen ist, tippt die Tastatur ganz normal weiter auf dem C64.**

## 6. Alle Menüpunkte

| Nr. | Menüpunkt | Werte (Standard fett) | Bedeutung |
|---|---|---|---|
| 1 | Prev/Next | **LED-Effekt** · Emulator | was die Taster im Normalbetrieb tun (Abschnitt 4) |
| 2 | LED-Streifen | **Aus** · Ein · Auto | Auto = nur mit USB- oder Kabelstrom, am Akku aus |
| 3 | LED-Effekt | **1** … 9 | 1–3 Regenbogen schnell / mittel / langsam, 4–9 Welle rot, grün, blau, magenta, gelb, cyan |
| 4 | LED-Helligkeit | 8 · 16 · **32** · 64 · 128 | höher = heller und mehr Strom |
| 5 | LED-Anzahl | 1 … 60, **23** | Anzahl der LEDs am Streifen |
| 6 | USB-Tastatur | **Ein** · Aus (Konsole) | Aus = am USB keine Tasten an den Rechner, nur die Konsole |
| 7 | USB-Ausgabe | **MiSTer** · PC DE · PC US · Mac DE · Mac US · VICE | wofür die USB-Tastatur passt (Abschnitt 7) |
| 8 | Ton | **Ein** · Aus | alle Töne des Lautsprechers |
| 9 | Startmelodie | **Jingle** · kurz | beim Umschalten wird die Melodie vorgespielt |
| 10 | Display aus | 10 s · **30 s** · 45 s · 1 min · 1,5 min · 2 min · 3 min · 5 min · nie | Abschaltzeit ohne Tastendruck |
| 11 | Ruhemodus | nach 5 min · **nach 10 min** · nach 20 min · nach 30 min · nie | am Akku ohne Tastendruck in den Ruhemodus (Abschnitt 8) |
| 12 | Ruhemodus-Toene | **Ein** · Aus | Warn-, Einschlaf- und Wecktöne – unabhängig von „Ton“, nur hier bewusst abschaltbar |
| 13 | Betrieb | **Akku (Bluetooth)** · Kabel | Verbindung zum Pico64; Kabel: Bluetooth aus, kein Ruhemodus nach Zeit (Abschnitt 3) |
| 14 | Kernal | **Aus** · Liste 1, 8 Kernal · … · Liste 3, 7 Kernal | Kernal-Wahl mit RESTORE + Prev / Next, welche Namensliste gilt und wie viele Kernals (7 = C64C-Umschalter am Pico64 mit `!km7`, ab 0.2.13; Abschnitt 4) |
| 15 | Kernal-Namen | z. B. `L1 K3:JiffyDOS_` | Prev = Kernal 1–8 wählen, Namen **auf der Tastatur tippen** (bis 12 Zeichen, DEL löscht, SHIFT + CLR leert); solange der Punkt angezeigt wird, geht nichts an den C64. Gilt für die gewählte Liste (bei „Aus“ Liste 1), gespeichert beim Schließen |
| 16 | F-Texte | z. B. `CTRL+F1 9 Tasten` | Prev = F1 … F8 wählen, RETURN = Aufnahme starten (Menü schließt sich), SHIFT + CLR/HOME = leeren (Abschnitt 4) |
| 17 | F-Satz | z. B. `Satz 2 Turbo Ass_` | Prev = Satz 1–3 wählen (für diesen C64), Namen **auf der Tastatur tippen** (bis 10 Zeichen), ab 0.2.16 |
| 18 | Display | keins · **0,91" 128x32** · 0,96" 128x64 · 1,3" SH1106 | Art des Displays, wird beim Schließen übernommen |
| 19 | Display drehen | **nein** · ja | um 180° gedreht, falls das Display andersherum eingebaut ist |
| 20 | Bluetooth | Pico64 dazu koppeln | Prev = einen weiteren Pico64 koppeln (Abschnitt 3), das Menü schließt sich dabei |
| 21 | Profil-Name | z. B. `*P1 a3f1 C64U_` | Prev = Profil wählen (P1–P4, Kabel; `*` = aktiv), Namen **auf der Tastatur tippen** (bis 10 Zeichen) |
| 22 | Profil loeschen | z. B. `P2 7c20 ?` | Prev = Profil wählen, RETURN = Pico64 und Einstellungen vergessen |
| 23 | Info | Firmware-Version | nur Anzeige |
| 24 | Ende | speichern | Prev = Menü schließen |

**LED-Streifen am Akku:** Ein WS2812B-Streifen braucht auch dunkel etwa 1 mA pro LED, leuchtend
deutlich mehr. Für lange Akkulaufzeit „Auto“ wählen oder den Streifen abziehen.

## 7. Als USB-Tastatur am Rechner

Die Tastatur am Pico per USB an Mac, PC, Raspberry Pi oder MiSTer anschließen. Solange keine
Verbindung zu einem Pico64 besteht, arbeitet sie dort als normale USB-Tastatur.

Die Ausgabe passt man an das Zielsystem an, im Menü (Punkt „USB-Ausgabe“) oder mit
**RESTORE + Funktionstaste**:

| Tasten | Ausgabe | Besonderheiten |
|---|---|---|
| RESTORE + F1 | **MiSTer**, C64-Core | RESTORE allein = F11 |
| RESTORE + F2 (SHIFT + F1) | **VICE**, positionsgleich | RESTORE = F12, RESTORE 3 s halten = Soft-Reset, 5 s = Hard-Reset (mit Ton), RESTORE + Prev / Next = Alt+8 / Alt+C |
| RESTORE + F3 | PC, deutsches Layout | es kommt an, was auf der Taste steht |
| RESTORE + F5 | PC, US-Layout | |
| RESTORE + F7 | Mac, deutsches Layout | |
| RESTORE + F8 (SHIFT + F7) | Mac, US-Layout | |

Bei VICE in den Einstellungen die positionsgleiche Tastaturbelegung („positional“) für ein deutsches
PC-Layout wählen.

**Beim Programmieren oder Testen** stört es, wenn jede Taste im Rechner landet. Dann im Menü
„USB-Tastatur: Aus“ einstellen. Am USB bleibt nur die Konsole (115200 Baud) mit dem
Tasten-Protokoll.

## 8. Akku

- **Laden:** über die USB-C-Buchse des Lademoduls. Die LED am Modul zeigt den Ladevorgang.
- **Anzeige:** unten im Display, z. B. `Akku 3.81V 53%`. Voll geladen sind es etwa 4,1–4,2 V.
- **Abfragen auf dem C64:** CTRL + C= + F1 tippt Version und Versorgung (der Cursor steht danach am
  Anfang der nächsten Zeile), z. B.
  `c64kbp v0.2.12 akku 3.92v 80%`.
- **Laufzeit** mit 5000 mAh (gemessen): etwa 73 h mit Display, 83 h mit abgeschaltetem Display, ohne
  LED-Streifen. Mit LED-Streifen deutlich weniger, siehe [README](../README.de.md#stromverbrauch).
- **Akku schwach:** unter 3,40 V piept die Tastatur zweimal und zeigt „Akku schwach“. Unter 3,30 V
  zeigt sie „Akku leer“ und geht in den Ruhemodus. Diese Warnung kommt immer, auch bei „Ton: Aus“.

### Ruhemodus

Bei abgeschaltetem Display sieht man nicht, dass die Tastatur noch an ist. Damit der Akku dann nicht
leer läuft, geht sie **am Akku** nach einer einstellbaren Zeit ohne Tastendruck in den Ruhemodus
(Menü „Ruhemodus“, Standard 10 Minuten). Am USB und am Kabel zum Pico64 nicht.

1. **1 Minute vorher** piept sie dreimal, das Display zeigt „Ruhemodus in 1 Minute“. **30 Sekunden
   vorher** noch einmal. Jede Taste bricht ab.
2. **Einschlafen:** eine fallende Tonfolge, dann sind Display, Bluetooth und die 5 V für Svens Platine
   aus.
3. **Aufwecken:** eine **Buchstaben- oder Zifferntaste** drücken (nicht ganz kurz antippen). RESTORE,
   Prev und Next wecken nicht. Eine steigende Tonfolge, das Display zeigt „Aufgewacht“, nach 1–2
   Sekunden ist die Verbindung zum Pico64 wieder da. Die Wecktaste selbst geht nicht an den C64.

**Sofort schlafen legen:** CTRL + C= + F7.

**Strom im Ruhemodus** (gemessen): etwa **3,9 mA** mit dem empfohlenen Umbau „EN an GP27“ (siehe
[Umbau-Anleitung](UMBAU.de.md#7-stromversorgung)), sonst etwa 16 mA. Mit 5000 mAh hält eine
vergessene Tastatur damit etwa 7 Wochen bzw. 2 Wochen statt gut 3 Tagen.

Die Töne (Warnung, Einschlafen, Aufwecken) kommen auch bei „Ton: Aus“ – sonst wäre die Warnung
sinnlos. Wer sie nicht möchte, schaltet sie bewusst mit „Ruhemodus-Toene: Aus“ ab.

## 9. Tastenkombinationen auf einen Blick

| Tasten | Wirkung |
|---|---|
| Prev + Next 1 s halten | Menü öffnen / schließen |
| Prev / Next | LED-Effekt − / + oder Emulator-Tasten |
| RESTORE halten + Prev / Next, RESTORE loslassen | Kernal zurück / weiter (Menü „Kernal“ an, Pico64 ab 0.15.0) |
| RESTORE + Prev / Next (USB, VICE / MiSTer) | Alt+8 / Alt+C bzw. F12 |
| RESTORE + Next / Prev (Kernal „Aus“, Pico64 im C64U) | Menü / Freeze (ab 0.2.14) |
| C= + CTRL beim Einschalten halten | einen weiteren Pico64 koppeln |
| C= + Next / Prev, oder C= 1,5 s halten + **+** / **−** | nächster / voriger C64 (ab 0.2.15) |
| C= 1,5 s halten + **1** / **2** / **3** | F-Tasten-Satz wählen (ab 0.2.16) |
| CTRL + C= + F1 | Version und Akkustand auf den C64 tippen |
| CTRL + C= + F7 | sofort in den Ruhemodus (am Akku) |
| CTRL + C= + F3 | Info des Pico64 auf den C64 tippen (Pico64 ab 0.15.0) |
| CTRL + C= + F5 | Kernal-Umschaltung des Pico64 an / aus (Pico64 ab 0.15.0) |
| RESTORE + 1 … 8 / RESTORE halten | Kernal wählen / Reset / Hard-Reset (Pico64 ab 0.15.0, dort eingeschaltet; Pico64 0.15.1: gut 3 s / 5 s, mit Ton) |
| CTRL + F1 … F8 kurz / 2 s halten | eigenen Text abspielen / aufnehmen (ab 0.2.13) |
| Buchstaben-/Zifferntaste | aus dem Ruhemodus aufwecken |
| RESTORE + F1 / F2 / F3 / F5 / F7 / F8 | USB-Ausgabe wählen (nur am USB) |
| RESTORE 3 s / 5 s halten | Soft- / Hard-Reset in VICE (nur USB-Ausgabe VICE) |

Shift Lock rastet wie beim Original ein und wirkt wie gehaltenes SHIFT.

## 10. Wenn etwas nicht geht

| Problem | Lösung |
|---|---|
| Am Kabel kommt nichts an | Menü „Betrieb: Kabel“ gewählt? Pico64-Firmware ab 0.13.1? |
| Tastatur verbindet sich nicht | Ist der Pico64 eingeschaltet? Ist dieser Pico64 gekoppelt? Sonst dazu koppeln (C= + CTRL beim Einschalten). Mehrere an: C= + Next wechselt. |
| Tasten landen im Rechner statt im C64 | Die Tastatur hängt am USB und hat keine Verbindung zum Pico64. Pico64 einschalten oder „USB-Tastatur: Aus“. |
| LED-Streifen bleibt dunkel | Menü „LED-Streifen: Ein“ (am Akku nicht „Auto“). Ist GP26 mit M2 Pin 9 verbunden? |
| Prev/Next reagieren nicht | Im LED-Modus bei ausgeschaltetem Streifen gewollt. Im Emulator-Modus nur am USB. |
| Tastatur reagiert nicht, Display dunkel | Ruhemodus: eine Buchstabentaste drücken. Ist der Akku leer, laden. |
| Shift Lock ist nach dem Einschalten an | M2 Pin 11 (`!C64RES`) muss im Betrieb etwa 5 V haben; in der USB-Konsole schaltet `!rl` GP22 5 s auf Low – die Shift-Lock-LED muss dabei ausgehen. Sonst Kontakt prüfen (bei Martin: Sockel M2). `!l` zeigt das Start-Protokoll. |
| Display bleibt dunkel | Display-Zeit abgelaufen: eine Taste drücken. Sonst Menü „Display“ prüfen (Typ). |
| Display steht auf dem Kopf | Menü „Display drehen: ja“. |
| Kein Ton | Menü „Ton: Ein“. |

Fragen und Erfahrungen gern im Forum [1MHz.de](https://1mhz.de).
