// C64 Keyboard Pico – display, Prev / Next keys and the config menu
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// Prev / Next (the two extra keys of the PCB):
//   pressed alone       - LED effect - / +   (setting "Prev/Next: LED-Effekt", default)
//                       - emulator keys      (setting "Prev/Next: Emulator"):
//                         VICE Alt+8 / Alt+C, MiSTer F12 - only while USB is the output
//   both held 1 s       - open / close the config menu
//
// The menu is worked with Prev / Next only - the keyboard keeps typing on the C64 meanwhile:
//   Next short   next entry          Next held (0.7 s, repeats)   entry before
//   Prev short   value +             Prev held (0.7 s, repeats)   value -
//   Prev + Next 1 s, entry "Ende" or 60 s without Prev / Next: close and save
//
// Display: status (link, USB output, supply), messages for 2 s; off after the time set in
// the menu without keys, any key switches it on again. The power LED of the PCB is not
// used (stand-alone keyboard, the display shows that it is on).

#include "ui.h"
#include "pswitch.h"

#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"

#include "settings.h"
#include "board.h"
#include "oled.h"
#include "ledstrip.h"
#include "battery.h"
#include "ble_link.h"
#include "wire.h"
#include "usb_kbd.h"
#include "usb_out.h"
#include "ftext.h"

#define MENU_HOLD_MS     1000
#define MSG_MS           2000
#define MENU_TIMEOUT_MS  60000
#define SUPPLY_EVERY_MS  5000
#define REDRAW_EVERY_MS  500
#define SAVE_DELAY_MS    3000       // LED effect changed with Prev / Next: save a bit later

static const char *fw_version;

// ---------------------------------------------------------------------------
// supply

static char supply[24];
static char supply_short[8];        // "80%", "USB", "Kabel" - next to the kernal on the start screen
static bool ext_power = true;       // USB or cable: the LED strip may light ("Auto")
static float bat_v;                 // battery voltage, 0 = USB / cable
static float bat_raw_v;             // VSYS + diode drop without USB, also with "cable" (0 = USB)

static void measure_supply(void) {
    bool usb;
    float vsys = battery_vsys(&usb);
    bool cable = wire_powered();
    ext_power = usb || cable;
    bat_v = ext_power ? 0.0f : vsys + BATTERY_DIODE_DROP;
    bat_raw_v = usb ? 0.0f : vsys + BATTERY_DIODE_DROP;
    int mv;
    if (usb) {
        mv = (int)(vsys * 1000.0f + 0.5f);
        snprintf(supply, sizeof(supply), "USB %d.%02dV", mv / 1000, (mv % 1000) / 10);
        snprintf(supply_short, sizeof(supply_short), "USB");
    } else if (cable) {
        mv = (int)((vsys + BATTERY_DIODE_DROP) * 1000.0f + 0.5f);
        snprintf(supply, sizeof(supply), "Kabel %d.%02dV", mv / 1000, (mv % 1000) / 10);
        snprintf(supply_short, sizeof(supply_short), "Kabel");
    } else {
        float bat = vsys + BATTERY_DIODE_DROP;
        mv = (int)(bat * 1000.0f + 0.5f);
        snprintf(supply, sizeof(supply), "Akku %d.%02dV %d%%", mv / 1000, (mv % 1000) / 10, battery_percent(bat));
        snprintf(supply_short, sizeof(supply_short), "%d%%", battery_percent(bat));
    }
}

const char *ui_supply_text(void) { return supply; }
float ui_battery_v(void) { return bat_v; }
float ui_battery_raw_v(void) { return bat_raw_v; }

// ---------------------------------------------------------------------------
// display state

static absolute_time_t last_activity, msg_until, redraw_at, save_at, supply_at;
static bool save_pending;
static char msg1[24], msg2[24];
static bool menu;
static int  item;
static absolute_time_t menu_activity;   // last Prev / Next in the menu (timeout)
static uint8_t applied_oled, applied_flip;
// Display check after the start: once seen dark after a wake-up from the sleep mode (the 5 V
// side, and so the display, had just been off). So the display is set up again 1 s after a
// wake-up, and while it does not answer it is tried again every second (max. 10 times).
static absolute_time_t oled_retry_at;
static int  oled_retries;
static bool oled_reinit_once;

void ui_wake(void) {
    last_activity = get_absolute_time();
    if (oled_present() && !oled_is_on()) oled_power(true);
}

static void message(const char *a, const char *b) {
    snprintf(msg1, sizeof(msg1), "%s", a);
    snprintf(msg2, sizeof(msg2), "%s", b ? b : "");
    msg_until = make_timeout_time_ms(MSG_MS);
    redraw_at = get_absolute_time();
    ui_wake();
}

void ui_message(const char *a, const char *b) { message(a, b); }

static void apply_display(void) {
    if (applied_oled != OLED_NONE && oled_present()) oled_power(false);
    oled_init(cfg.oled, cfg.oled_flip);
    applied_oled = cfg.oled;
    applied_flip = cfg.oled_flip;
    redraw_at = get_absolute_time();
}

// ---------------------------------------------------------------------------
// menu entries

enum { M_BTN, M_LED, M_EFFECT, M_BRIGHT, M_COUNT, M_USBKBD, M_USB, M_SOUND, M_TUNE, M_DIM,
       M_SLEEP, M_SLEEPTONE, M_LINK, M_KERNAL, M_KNAMES, M_FTEXT, M_FSET, M_OLED, M_FLIP, M_BT, M_PROF, M_PDEL, M_INFO, M_END, M_ITEMS };

static const char *const item_name[M_ITEMS] = {
    "Prev/Next", "LED-Streifen", "LED-Effekt", "LED-Helligkeit", "LED-Anzahl", "USB-Tastatur", "USB-Ausgabe",
    "Ton", "Startmelodie", "Display aus", "Ruhemodus", "Ruhemodus-Toene", "Betrieb", "Kernal", "Kernal-Namen", "F-Texte", "F-Satz", "Display", "Display drehen", "Bluetooth", "Profil-Name", "Profil loeschen", "Info", "Ende",
};

static const char *const onoff_name[ONOFF_COUNT] = { "Aus", "Ein", "Auto" };
static const char *const oled_name[OLED_COUNT] = { "keins", "0,91\" 128x32", "0,96\" 128x64", "1,3\" SH1106" };
static const char *const dim_name[DIM_COUNT] = {
    "nach 10 s", "nach 30 s", "nach 45 s", "nach 1 min", "nach 1,5 min", "nach 2 min", "nach 3 min", "nach 5 min", "nie",
};

static const char *const sleep_name[SLEEP_COUNT] = { "nach 5 min", "nach 10 min", "nach 20 min", "nach 30 min", "nie" };

// Kernal names: edited on the menu entry "Kernal-Namen" for the chosen list (list 1 while "Aus")
static uint8_t kname_k;                  // kernal being named, 0..7
static bool    knames_dirty;
// F-key texts: entry "F-Texte" - Prev chooses the key, RETURN records, CLR (SHIFT + HOME) empties
static uint8_t ftext_f = 1;              // F-key 1..8
static int ftext_slot_of(int f) { return (f & 1) ? (f - 1) / 2 : 4 + f / 2 - 1; }

// Profiles (0.2.15): "Profil-Name" - Prev chooses the profile, typing names it; "Profil loeschen" -
// Prev chooses, RETURN forgets the Pico64 and its settings
static uint8_t prof_k;                   // profile shown, 0..PROFILES-1
static bool    pname_dirty;
static bool    fsname_dirty;              // F-key set name typed (0.2.16), stored when closing
static const char *prof_label(int p, char *buf, size_t n) {   // buf: 16
    if (p == PROFILE_CABLE) snprintf(buf, n, "Kabel");
    else if (ble_link_place_short(p)[0]) snprintf(buf, n, "P%u %s", (unsigned)(p & 7) + 1, ble_link_place_short(p));
    else snprintf(buf, n, "P%u frei", (unsigned)(p & 7) + 1);
    return buf;
}

static uint8_t kname_list(void) { uint8_t l = settings_kernal_list(); return l ? l : 1; }

// ---------------------------------------------------------------------------
// web console (1mhz.de/Pico64/konsole.html): "!?" lists every menu value with its choices,
// "!=<key> <value>" sets one (stored at once, like closing the menu)

typedef struct { const char *key, *label; int lo, hi; } webitem_t;
static const webitem_t webitems[] = {
    { "btn", "Prev/Next", 0, BTN_COUNT - 1 },          { "led", "LED-Streifen", 0, ONOFF_COUNT - 1 },
    { "effect", "LED-Effekt", 1, LED_MODES },          { "bright", "LED-Helligkeit", 0, 4 },
    { "count", "LED-Anzahl", 1, LED_COUNT_MAX },       { "usbkbd", "USB-Tastatur", 0, 1 },
    { "usb", "USB-Ausgabe", 0, OUT_COUNT - 1 },        { "sound", "Ton", 0, 1 },
    { "tune", "Startmelodie", 0, 1 },                  { "dim", "Display aus", 0, DIM_COUNT - 1 },
    { "sleep", "Ruhemodus", 1, SLEEP_COUNT },          { "sleeptone", "Ruhemodus-Toene", 0, 1 },
    { "link", "Betrieb", LINK_BT, LINK_CABLE },        { "kernal", "Kernal", 0, 6 },
    { "oled", "Display", 0, OLED_COUNT - 1 },          { "flip", "Display drehen", 0, 1 },
};

static int web_get(const char *k) {
    if (!strcmp(k, "btn"))       return cfg.btn_func;
    if (!strcmp(k, "led"))       return cfg.led_strip;
    if (!strcmp(k, "effect"))    return cfg.led_mode;
    if (!strcmp(k, "bright"))    return cfg.led_bright;
    if (!strcmp(k, "count"))     return cfg.led_count;
    if (!strcmp(k, "usbkbd"))    return cfg.usb_kbd_off;
    if (!strcmp(k, "usb"))       return usb_out_mode();
    if (!strcmp(k, "sound"))     return cfg.sound;
    if (!strcmp(k, "tune"))      return cfg.start_tune;
    if (!strcmp(k, "dim"))       return cfg.oled_dim;
    if (!strcmp(k, "sleep"))     return cfg.sleep_sel ? cfg.sleep_sel : 2;
    if (!strcmp(k, "sleeptone")) return cfg.sleep_tones_off;
    if (!strcmp(k, "link"))      return cfg.link == LINK_CABLE ? LINK_CABLE : LINK_BT;
    if (!strcmp(k, "kernal"))    return settings_kernal_list() ? settings_kernal_list() + (settings_kernal_count() == 7 ? 3 : 0) : 0;
    if (!strcmp(k, "oled"))      return cfg.oled;
    if (!strcmp(k, "flip"))      return cfg.oled_flip;
    return -1;
}

static const char *web_opt(const char *k, int v, char *buf, size_t n) {
    static const char *const btn[] = { "LED-Effekt", "Emulator" };
    static const char *const bright[] = { "8", "16", "32", "64", "128" };
    if (!strcmp(k, "btn"))       return btn[v];
    if (!strcmp(k, "led"))       return onoff_name[v];
    if (!strcmp(k, "effect"))    { snprintf(buf, n, "%d %s", v, ledstrip_mode_name(v)); return buf; }
    if (!strcmp(k, "bright"))    return bright[v];
    if (!strcmp(k, "usbkbd"))    return v ? "Aus (Konsole)" : "Ein";
    if (!strcmp(k, "usb"))       return usb_out_mode_short((uint8_t)v);
    if (!strcmp(k, "sound"))     return v ? "Ein" : "Aus";
    if (!strcmp(k, "tune"))      return v ? "kurz" : "Jingle";
    if (!strcmp(k, "dim"))       return dim_name[v];
    if (!strcmp(k, "sleep"))     return sleep_name[v - 1];
    if (!strcmp(k, "sleeptone")) return v ? "Aus" : "Ein";
    if (!strcmp(k, "link"))      return v == LINK_CABLE ? "Kabel" : "Akku (Bluetooth)";
    if (!strcmp(k, "kernal")) {
        if (!v) return "Aus";
        snprintf(buf, n, "Liste %d, %d Kernal", v > 3 ? v - 3 : v, v > 3 ? 7 : 8);
        return buf;
    }
    if (!strcmp(k, "oled"))      return oled_name[v];
    if (!strcmp(k, "flip"))      return v ? "ja" : "nein";
    return NULL;                                       // a plain number
}

void ui_web_dump(void) {
    char buf[32];
    for (size_t i = 0; i < sizeof(webitems) / sizeof(webitems[0]); i++) {
        const webitem_t *w = &webitems[i];
        printf("#set %s %d %d %d %s\n", w->key, web_get(w->key), w->lo, w->hi, w->label);
        for (int v = w->lo; v <= w->hi; v++) {
            const char *o = web_opt(w->key, v, buf, sizeof(buf));
            if (!o) break;
            printf("#opt %s %d %s\n", w->key, v, o);
        }
    }
    for (uint8_t l = 1; l <= 3; l++)
        for (uint8_t k = 0; k < 8; k++) printf("#kname %u %u %s\n", l, k + 1, settings_kernal_name(l, k));
}

int ui_web_set(const char *k, int v) {
    const webitem_t *w = NULL;
    for (size_t i = 0; i < sizeof(webitems) / sizeof(webitems[0]); i++) if (!strcmp(webitems[i].key, k)) w = &webitems[i];
    if (!w) return -1;
    if (v < w->lo || v > w->hi) return -2;
    if (!strcmp(k, "btn"))            cfg.btn_func = (uint8_t)v;
    else if (!strcmp(k, "led"))       cfg.led_strip = (uint8_t)v;
    else if (!strcmp(k, "effect"))    cfg.led_mode = (uint8_t)v;
    else if (!strcmp(k, "bright"))    cfg.led_bright = (uint8_t)v;
    else if (!strcmp(k, "count"))     cfg.led_count = (uint8_t)v;
    else if (!strcmp(k, "usbkbd"))    cfg.usb_kbd_off = (uint8_t)v;
    else if (!strcmp(k, "usb"))       usb_out_set_mode((uint8_t)v);
    else if (!strcmp(k, "sound"))     cfg.sound = (uint8_t)v;
    else if (!strcmp(k, "tune"))      cfg.start_tune = (uint8_t)v;
    else if (!strcmp(k, "dim"))       cfg.oled_dim = (uint8_t)v;
    else if (!strcmp(k, "sleep"))     cfg.sleep_sel = (uint8_t)v;
    else if (!strcmp(k, "sleeptone")) cfg.sleep_tones_off = (uint8_t)v;
    else if (!strcmp(k, "link"))      cfg.link = (uint8_t)v;
    else if (!strcmp(k, "kernal")) {
        settings_set_kernal_count(v > 3 ? 7 : 8);
        settings_set_kernal((uint8_t)(v > 3 ? v - 3 : v), settings_kernal_cur());
    }
    else if (!strcmp(k, "oled"))      cfg.oled = (uint8_t)v;
    else if (!strcmp(k, "flip"))      cfg.oled_flip = (uint8_t)v;
    settings_save();
    if (cfg.oled != applied_oled || cfg.oled_flip != applied_flip) apply_display();
    redraw_at = get_absolute_time();
    return 0;
}

bool ui_web_kname(uint8_t list, uint8_t k, const char *name) {
    if (list < 1 || list > 3 || k < 1 || k > 8) return false;
    char n[KERNAL_NAME_LEN + 1];
    snprintf(n, sizeof(n), "%s", name);
    settings_set_kernal_name(list, (uint8_t)(k - 1), n);
    settings_save_kernal_names(list);
    redraw_at = get_absolute_time();
    return true;
}

static const char *item_value(int i) {
    static char buf[24];
    switch (i) {
    case M_BTN:    return cfg.btn_func == BTN_LED ? "LED-Effekt" : "Emulator";
    case M_LED:    return onoff_name[cfg.led_strip];
    case M_EFFECT: snprintf(buf, sizeof(buf), "%d %s", cfg.led_mode, ledstrip_mode_name(cfg.led_mode)); return buf;
    case M_BRIGHT: snprintf(buf, sizeof(buf), "%d", settings_bright()); return buf;
    case M_COUNT:  snprintf(buf, sizeof(buf), "%d LEDs", cfg.led_count); return buf;
    case M_USBKBD: return cfg.usb_kbd_off ? "Aus (Konsole)" : "Ein";
    case M_USB:    return usb_out_mode_short(usb_out_mode());
    case M_SOUND:  return cfg.sound ? "Ein" : "Aus";
    case M_TUNE:   return cfg.start_tune ? "kurz" : "Jingle";
    case M_DIM:    return dim_name[cfg.oled_dim];
    case M_SLEEP:  return sleep_name[(cfg.sleep_sel ? cfg.sleep_sel : 2) - 1];
    case M_SLEEPTONE: return cfg.sleep_tones_off ? "Aus" : "Ein";
    case M_LINK:   return cfg.link == LINK_CABLE ? "Kabel" : "Akku (Bluetooth)";
    case M_KERNAL: {
        uint8_t l = settings_kernal_list();
        if (!l) return "Aus";
        snprintf(buf, sizeof(buf), "Liste %u, %u Kernal", l, settings_kernal_count());
        return buf;
    }
    case M_KNAMES: {
        const char *n = settings_kernal_name(kname_list(), kname_k);
        snprintf(buf, sizeof(buf), "L%u K%u:%s_", kname_list(), kname_k + 1, n);
        return buf;
    }
    case M_FTEXT: {
        uint16_t n = ftext_len(ftext_slot_of(ftext_f));
        if (n) snprintf(buf, sizeof(buf), "CTRL+F%u %u Tasten", ftext_f, n);
        else   snprintf(buf, sizeof(buf), "CTRL+F%u leer", ftext_f);
        return buf;
    }
    case M_FSET:   snprintf(buf, sizeof(buf), "Satz %d %s_", ftext_set() + 1, ftext_set_name(ftext_set())); return buf;
    case M_OLED:   return oled_name[cfg.oled];
    case M_FLIP:   return cfg.oled_flip ? "ja" : "nein";
    case M_BT:
        if (ble_link_pairing()) return "koppelt ...";
        snprintf(buf, sizeof(buf), "Pico64 dazu koppeln");
        return buf;
    case M_PROF: case M_PDEL: {
        char l[16];
        prof_label(prof_k, l, sizeof(l));
        bool usable = prof_k == PROFILE_CABLE || ble_link_place_short(prof_k)[0];
        const char *mark = prof_k == settings_profile_cur() ? "*" : "";
        if (i == M_PROF && usable) snprintf(buf, sizeof(buf), "%s%s %s_", mark, l, settings_profile_name(prof_k));
        else if (usable)           snprintf(buf, sizeof(buf), "%s%s %s?", mark, l, settings_profile_name(prof_k));
        else                       snprintf(buf, sizeof(buf), "%s", l);
        return buf;
    }
    case M_INFO:   snprintf(buf, sizeof(buf), "v%s", fw_version); return buf;
    case M_END:    return "speichern";
    }
    return "";
}

static uint8_t wrap(int v, int lo, int hi) {
    if (v < lo) return (uint8_t)hi;
    if (v > hi) return (uint8_t)lo;
    return (uint8_t)v;
}

static void menu_close(void);

static void item_change(int i, int dir) {
    switch (i) {
    case M_BTN:    cfg.btn_func  = wrap(cfg.btn_func + dir, 0, BTN_COUNT - 1); break;
    case M_LED:    cfg.led_strip = wrap(cfg.led_strip + dir, 0, ONOFF_COUNT - 1); break;
    case M_EFFECT: cfg.led_mode  = wrap(cfg.led_mode + dir, 1, LED_MODES); break;
    case M_BRIGHT: cfg.led_bright = wrap(cfg.led_bright + dir, 0, 4); break;
    case M_COUNT:  cfg.led_count = wrap(cfg.led_count + dir, 1, LED_COUNT_MAX); break;
    case M_USBKBD: cfg.usb_kbd_off = !cfg.usb_kbd_off; break;
    case M_USB:    usb_out_set_mode(wrap(usb_out_mode() + dir, 0, OUT_COUNT - 1)); break;
    case M_SOUND:  cfg.sound = !cfg.sound; break;
    case M_TUNE:   cfg.start_tune = !cfg.start_tune; board_start_sound(); break;   // play it as a preview
    case M_DIM:    cfg.oled_dim = wrap(cfg.oled_dim + dir, 0, DIM_COUNT - 1); break;
    case M_SLEEP:  cfg.sleep_sel = wrap((cfg.sleep_sel ? cfg.sleep_sel : 2) + dir, 1, SLEEP_COUNT); break;
    case M_SLEEPTONE:
        cfg.sleep_tones_off = !cfg.sleep_tones_off;
        if (!cfg.sleep_tones_off) { board_tone_always(500, 80); board_tone_always(800, 80); board_tone_always(1200, 120); }
        break;
    case M_LINK:   cfg.link = cfg.link == LINK_CABLE ? LINK_BT : LINK_CABLE; break;
    case M_KERNAL: {             // Aus, Liste 1..3 with 8 kernals, Liste 1..3 with 7 (C64C switch)
        int v = settings_kernal_list() ? settings_kernal_list() + (settings_kernal_count() == 7 ? 3 : 0) : 0;
        v = wrap(v + dir, 0, 6);
        settings_set_kernal_count(v > 3 ? 7 : 8);
        settings_set_kernal(v > 3 ? v - 3 : v, settings_kernal_cur());
        break;
    }
    case M_KNAMES: kname_k = wrap(kname_k + dir, 0, 7); break;
    case M_FTEXT:  ftext_f = wrap(ftext_f + dir, 1, 8); break;
    case M_FSET:
        if (!ftext_select_set(wrap(ftext_set() + dir, 0, FTEXT_SETS - 1))) board_beep_error();
        break;
    case M_OLED:   cfg.oled = wrap(cfg.oled + dir, 0, OLED_COUNT - 1); break;   // applied when closing
    case M_FLIP:   cfg.oled_flip = !cfg.oled_flip; apply_display(); break;
    case M_BT:     ble_link_pair_new(); menu_close(); message("Koppeln", "nah an den C64"); return;
    case M_PROF: case M_PDEL:
        if (pname_dirty) { pname_dirty = false; settings_save_profile_name(prof_k); }
        prof_k = wrap(prof_k + dir, 0, PROFILES - 1);
        break;
    case M_END:    menu_close(); return;
    default: break;
    }
    if (i == M_SOUND && cfg.sound) board_beep_ok();
}

static void menu_open(void) {
    menu = true;
    item = 0;
    prof_k = settings_profile_cur() >= 0 ? (uint8_t)settings_profile_cur() : 0;
    menu_activity = get_absolute_time();
    board_tone(3000, 60);
    ui_wake();
    redraw_at = get_absolute_time();
    printf("menu open\n");
}

static void menu_close(void) {
    menu = false;
    if (knames_dirty) { knames_dirty = false; settings_save_kernal_names(kname_list()); }
    if (pname_dirty) { pname_dirty = false; settings_save_profile_name(prof_k); }
    if (fsname_dirty) { fsname_dirty = false; ftext_save_names(); }
    save_pending = false;
    settings_save();
    if (cfg.oled != applied_oled || cfg.oled_flip != applied_flip) apply_display();
    board_tone(1500, 60);
    message("Gespeichert", NULL);
    printf("menu closed\n");
}

// ---------------------------------------------------------------------------
// drawing

static const char *link_text(bool *big) {
    *big = true;
    if (wire_connected() || ble_link_ready()) return "Pico64";   // the second line tells cable / Bluetooth
    if (usb_kbd_mounted()) return "USB";
    *big = false;
    if (ble_link_pairing()) return "Koppeln: nah an C64";
    return ble_link_scanning() ? "Suche Pico64 ..." : "keine Verbindung";
}

#define BIG_CHARS 10            // 128 pixels / 12 pixels per character in double size

static void draw_home(void) {
    bool big;
    const char *link = link_text(&big);
    char line[24];
    bool to_c64 = wire_connected() || ble_link_ready();
    if (usb_kbd_mounted() && !to_c64) {
        if (cfg.usb_kbd_off) snprintf(line, sizeof(line), "USB-Tastatur aus");
        else                 snprintf(line, sizeof(line), "Ausgabe %s", usb_out_mode_short(usb_out_mode()));
    }
    else if (wire_connected())        snprintf(line, sizeof(line), "Kabelverbindung");
    else if (ble_link_ready())        snprintf(line, sizeof(line), "BT %s", settings_profile_name(ble_link_place())[0] ?
                                               settings_profile_name(ble_link_place()) : ble_link_partner_short());
    else if (ble_link_pairing())      snprintf(line, sizeof(line), "10-40 cm halten");
    else                              snprintf(line, sizeof(line), "Prev+Next = Menue");

    if (settings_kernal_list() && oled_height() == 32) {
        // 128x32 with the kernal keys on: the kernal name big, connection and supply small
        uint8_t kc = settings_kernal_cur();
        const char *kn = settings_kernal_name(settings_kernal_list(), kc);
        char bigk[BIG_CHARS + 1], l2[48], l3[24];
        if (kn[0]) snprintf(bigk, sizeof(bigk), "%s", kn);
        else       snprintf(bigk, sizeof(bigk), "Kernal %u", kc + 1);
        oled_text(0, 0, 2, bigk);
        // second line: connection short on the left, 1MHz.de on the right (as on the normal screen)
        if (big && wire_connected())     snprintf(l2, sizeof(l2), "%s Kabel", link);
        else if (big && ble_link_ready()) snprintf(l2, sizeof(l2), "%s BT %s", link, settings_profile_name(ble_link_place())[0] ?
                                                   settings_profile_name(ble_link_place()) : ble_link_partner_short());
        else if (big)                     snprintf(l2, sizeof(l2), "%s", link);   // USB
        else                              snprintf(l2, sizeof(l2), "%s", link);   // searching / no link
        oled_text(0, 2, 1, l2);
        if (strlen(l2) <= 14) oled_text(128 - 7 * 6, 2, 1, "1MHz.de");
        snprintf(l3, sizeof(l3), "K%u Liste %u", kc + 1, settings_kernal_list());
        oled_text(0, 3, 1, l3);
        oled_text(128 - 6 * (int)strlen(supply_short), 3, 1, supply_short);
        return;
    }
    if (big) oled_text(0, 0, 2, link);
    else     oled_text(0, 0, 1, link);
    oled_text(0, 2, 1, line);
    oled_text(0, 3, 1, supply);
    if (oled_height() == 32) oled_text(128 - 7 * 6, 1, 1, "1MHz.de");   // right of the big link text
    if (oled_height() == 64) {
        oled_hline(3);
        char l[24];
        if (settings_kernal_list()) {                       // kernal: name big, number and list small
            uint8_t kc = settings_kernal_cur();
            const char *kn = settings_kernal_name(settings_kernal_list(), kc);
            char big[BIG_CHARS + 1];
            if (kn[0]) snprintf(big, sizeof(big), "%s", kn);              // first 10 characters in big
            else       snprintf(big, sizeof(big), "Kernal %u", kc + 1);
            oled_text(0, 4, 2, big);
            snprintf(l, sizeof(l), "Kernal %u  Liste %u", kc + 1, settings_kernal_list());
            oled_text(0, 6, 1, l);
            snprintf(l, sizeof(l), "v%s", fw_version);
            oled_text(0, 7, 1, l);
            oled_text(128 - 7 * 6, 7, 1, "1MHz.de");
            return;
        }
        bool lit = cfg.led_strip == ONOFF_ON || (cfg.led_strip == ONOFF_AUTO && ext_power);
        snprintf(l, sizeof(l), "LED: %s", lit ? ledstrip_mode_name(cfg.led_mode) : "aus");
        oled_text(0, 5, 1, l);
        snprintf(l, sizeof(l), "Prev/Next: %s", cfg.btn_func == BTN_LED ? "LED" : "Emulator");
        oled_text(0, 6, 1, l);
        snprintf(l, sizeof(l), "v%s", fw_version);
        oled_text(0, 7, 1, l);
        oled_text(128 - 7 * 6, 7, 1, "1MHz.de");
    }
}

static void draw_menu(void) {
    char head[24];
    snprintf(head, sizeof(head), "Menue %d/%d", item + 1, M_ITEMS);
    if (oled_height() == 32) {
        oled_text(0, 0, 1, head);
        oled_text(0, 1, 1, item_name[item]);
        int x = oled_text(0, 2, 1, "\xE2\x96\xB6 ");                 // ▶
        oled_text(x, 2, 1, item_value(item));
        oled_text(0, 3, 1, item == M_KNAMES || item == M_PROF ? "Prev:Nr Tippen:Name" : item == M_FSET ? "Prev:Satz Tippen:Name" : item == M_FTEXT ? "Prev:F RETURN:Aufn." : item == M_PDEL ? "Prev:Nr RETURN:weg" : "Next:Punkt Prev:Wert");
        oled_invert_line(0);
        return;
    }
    // 128x64: title + 6 entries with value, the chosen one inverted
    oled_text(0, 0, 1, head);
    oled_invert_line(0);
    int first = item - 2;
    if (first < 0) first = 0;
    if (first > M_ITEMS - 6) first = M_ITEMS - 6;
    for (int r = 0; r < 6; r++) {
        int i = first + r;
        char l[32];
        snprintf(l, sizeof(l), "%-10.10s %s", item_name[i], item_value(i));
        oled_text(0, 1 + r, 1, l);
        if (i == item) oled_invert_line(1 + r);
    }
    oled_text(0, 7, 1, item == M_KNAMES || item == M_PROF ? "Prev:Nr Tippen:Name" : item == M_FSET ? "Prev:Satz Tippen:Name" : item == M_FTEXT ? "Prev:F RETURN:Aufn." : item == M_PDEL ? "Prev:Nr RETURN:weg" : "Next:Punkt Prev:Wert");
}

// characters on the display (UTF-8: continuation bytes do not count, ß is shown as "ss")
static int text_len(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if ((*p & 0xC0) != 0x80) n++;
        if (p[0] == 0xC3 && p[1] == 0x9F) n++;
    }
    return n;
}


static void draw(void) {
    oled_clear();
    if (menu) draw_menu();
    else if (!time_reached(msg_until)) {
        // big letters only when the text fits, otherwise small (21 characters per line)
        oled_text(0, 0, text_len(msg1) <= BIG_CHARS ? 2 : 1, msg1);
        oled_text(0, 2, (oled_height() == 64 && text_len(msg2) <= BIG_CHARS) ? 2 : 1, msg2);
    } else if (ftext_recording() >= 0) {                     // F-key text being recorded
        char l[24];
        oled_text(0, 0, 2, "Aufnahme");
        snprintf(l, sizeof(l), "CTRL+%s %u/%u Tasten", ftext_slot_name(ftext_recording()),
                 ftext_record_count(), FTEXT_MAX);
        oled_text(0, 2, 1, l);
        oled_text(0, 3, 1, "Ende: CTRL + F-Taste");
    } else draw_home();
}

// ---------------------------------------------------------------------------

void ui_init(const char *version, bool quiet) {
    fw_version = version;
    board_init();
    ledstrip_init();
    applied_oled = cfg.oled;
    applied_flip = cfg.oled_flip;
    if (!oled_init(cfg.oled, cfg.oled_flip) && cfg.oled != OLED_NONE)
        printf("no display found on J7\n");
    measure_supply();
    last_activity = get_absolute_time();
    supply_at = make_timeout_time_ms(SUPPLY_EVERY_MS);
    redraw_at = get_absolute_time();
    oled_retry_at = make_timeout_time_ms(1000);
    oled_reinit_once = quiet;
    if (quiet) {                          // woke up from the sleep mode: rising tones instead of the jingle
        message("Aufgewacht", NULL);
        if (!cfg.sleep_tones_off) {
            board_tone_always(500, 100); board_tone_always(800, 100); board_tone_always(1200, 160);
        }
    } else board_start_sound();
}

bool ui_menu_open(void) { return menu; }

void ui_ftext_set_changed(void) {
    char a[16];
    snprintf(a, sizeof(a), "F-Satz %u", (unsigned)(ftext_set() & 3) + 1);
    message(a, ftext_set_name(ftext_set()));
}

void ui_ftext_recording(void) {
    board_tone(2500, 80);
    ui_wake();
    msg_until = get_absolute_time();              // recording screen at once
    redraw_at = get_absolute_time();
}

void ui_ftext_stored(int slot, int count) {
    char a[24], b[24];
    snprintf(a, sizeof(a), "CTRL+%s ok", ftext_slot_name(slot));
    if (count > 0) snprintf(b, sizeof(b), "%d Tasten", count);
    else           snprintf(b, sizeof(b), "leer");
    message(a, b);
    board_beep_ok();
}

void ui_ftext_empty(int slot) {
    char a[24];
    snprintf(a, sizeof(a), "CTRL+%s", ftext_slot_name(slot));
    message(a, "leer: 2 s halten");
    board_beep_error();
}

void ui_coupled(void) {
    char l[24];
    snprintf(l, sizeof(l), "Pico64 %s", ble_link_partner_short());
    message("Gekoppelt", l);
    board_beep_ok();
}

// RESTORE + Prev / Next: kernal - / + (like Sven Petersen's keyboard firmware). RESTORE is held back
// (not sent to the Pico64) when the kernal keys are on and the C64 link is up:
//   - Prev / Next within RESTORE_GATE_MS: choose the kernal (display), RESTORE stays held back;
//     when RESTORE is released the keyboard sends RESTORE + digit, the Pico64 switches and resets
//     (its kernal function must be on) - one reset, however many steps.
//   - no Prev / Next and released early: a short RESTORE goes out on release (RUN/STOP + RESTORE ok).
//   - held longer than RESTORE_GATE_MS: RESTORE goes through (long press = reset on the Pico64).
// The keyboard only knows the kernal it chose itself.
#define RESTORE_GATE_MS 1000
static volatile int kernal_request = -1;
static volatile bool restore_tap;
static bool rg_held, rg_kmode, rg_forward, rg_digit;
static absolute_time_t rg_since;
static uint8_t rg_k;
int ui_take_kernal(void) { int k = kernal_request; kernal_request = -1; return k; }
bool ui_take_restore_tap(void) { bool t = restore_tap; restore_tap = false; return t; }
bool ui_restore_out(void) { return rg_held && rg_forward; }

// RESTORE + digit 1..8 (0.2.13): the Pico64 switches as well - the keyboard now takes the kernal too
// (display, stored). While RESTORE is held back the digits are held back as well and the keyboard
// sends RESTORE + digit itself; when RESTORE already goes out the Pico64 gets the keys as typed.
static const uint8_t kdigits[8] = { C_1, C_2, C_3, C_4, C_5, C_6, C_7, C_8 };
bool ui_digits_held_back(void) { return rg_held && !rg_forward; }

static void kernal_taken(uint8_t kc) {
    settings_set_kernal(settings_kernal_list(), kc);
    save_pending = true;
    save_at = make_timeout_time_ms(SAVE_DELAY_MS);
    char a[16];
    snprintf(a, sizeof(a), "Kernal %u", kc + 1);
    message(a, settings_kernal_name(settings_kernal_list(), kc));
    board_beep_ok();
}

static void restore_gate(const kb_state_t *k, const kb_state_t *before) {
    bool r = k->restore;
    bool gate = settings_kernal_list() && (ble_link_ready() || wire_connected()) && !menu;
    if (r && !rg_held) {
        rg_held = true;
        rg_since = get_absolute_time();
        rg_kmode = false;
        rg_digit = false;
        rg_forward = !gate;
        rg_k = settings_kernal_cur();
    }
    if (r && !rg_forward && !rg_kmode && absolute_time_diff_us(rg_since, get_absolute_time()) >= RESTORE_GATE_MS * 1000)
        rg_forward = true;
    if (r && rg_held && settings_kernal_list() && !menu) {
        for (uint8_t d = 0; d < settings_kernal_count(); d++) {
            if (!kb_held(k, kdigits[d]) || kb_held(before, kdigits[d])) continue;   // newly pressed only
            if (!rg_forward) {                            // held back: the keyboard sends RESTORE + digit
                kernal_request = d;
                rg_kmode = true;                          // RESTORE is not let through later
            }
            rg_digit = true;
            rg_k = d;
            kernal_taken(d);
            printf("kernal %u chosen with RESTORE + %u\n", d + 1, d + 1);
        }
    }
    if (!r && rg_held) {
        rg_held = false;
        if (rg_digit) {
            // taken already when the digit was pressed
        } else if (rg_kmode) {                            // RESTORE released: take the chosen kernal
            kernal_request = rg_k;
            kernal_taken(rg_k);
        } else if (!rg_forward) {
            restore_tap = true;                           // a normal short RESTORE
        }
    }
}

// Prev / Next while RESTORE is held back: one step, shown, taken on RESTORE release
static bool kernal_browse(bool next) {
    if (!rg_held || rg_forward) return false;
    rg_kmode = true;
    rg_digit = false;                                 // Prev / Next after a digit: taken on release again
    uint8_t cnt = settings_kernal_count();               // 8, or 7 with the C64C switch
    rg_k = (uint8_t)((rg_k + (next ? 1 : cnt - 1)) % cnt);
    char a[16];
    snprintf(a, sizeof(a), "Kernal %u ?", rg_k + 1);
    const char *n = settings_kernal_name(settings_kernal_list(), rg_k);
    message(a, n[0] ? n : "RESTORE loslassen");
    msg_until = make_timeout_time_ms(600000);        // stays until Prev / Next or RESTORE is let go
    board_tone(next ? 4000 : 2000, 60);
    return true;
}

// C64 Ultimate (Pico64 !kmu, 0.2.14): menu "Kernal" = Aus, RESTORE held (it goes out at once) +
// Next = menu, + Prev = freeze, like Sven Petersen's firmware. The keyboard sends M / F for 150 ms
// while RESTORE is still held; the Pico64 sees RESTORE + M / F and pulses its C64U button line.
static volatile int c64u_request = -1;
static bool c64u_used;                   // a C64U combination during this RESTORE hold: no reset tones
int ui_take_c64u_key(void) { int c = c64u_request; c64u_request = -1; return c; }
static bool c64u_combo(bool next, bool restore) {
    if (!restore || settings_kernal_list() || menu || !(ble_link_ready() || wire_connected())) return false;
    c64u_request = next ? C_M : C_F;
    c64u_used = true;
    message(next ? "RESTORE + M" : "RESTORE + F", next ? "C64U Menue" : "C64U Freeze");
    board_tone(next ? 4000 : 2000, 100);
    printf("C64U: RESTORE + %s to the Pico64\n", next ? "M (menu)" : "F (freeze)");
    return true;
}

// USB with VICE / MiSTer: RESTORE + Prev / Next = Alt+8 / Alt+C (VICE) or F12 (MiSTer), like Sven's firmware
static bool usb_emu_combo(bool next, bool restore) {
    bool usb_active = usb_kbd_mounted() && !ble_link_ready() && !wire_connected() && !cfg.usb_kbd_off;
    if (!restore || !usb_active || !usb_out_has_emu_keys()) return false;
    usb_out_emu_key(next);
    usb_out_restore_combo();
    if (usb_out_mode() == OUT_VICE) message(next ? "Alt+C" : "Alt+8", next ? "Modul" : "Diskette");
    else message("F12", "MiSTer-Menue");
    board_tone(next ? 4000 : 2000, 100);
    return true;
}

// C= + Prev / Next (0.2.15): to the previous / next coupled Pico64 in reach (Bluetooth only)
static bool link_switch(bool next, const kb_state_t *k) {
    if (k->restore || !kb_held(k, C_CMDR) || kb_held(k, C_CTRL)) return false;
    if (wire_connected()) { message("Wechsel", "nur mit Bluetooth"); board_beep_error(); return true; }
    if (!ble_link_switch(next ? 1 : -1)) {
        message("Wechsel", ble_link_count() ? "nur 1 Pico64 gekoppelt" : "kein Pico64 gekoppelt");
        board_beep_error();
        return true;
    }
    message(next ? "Naechster C64" : "Voriger C64", "suche ...");
    board_tone(next ? 4000 : 2000, 60);
    return true;
}

void ui_pswitch(int ev) {
    if (ev == PS_READY) {
        bool c64s = !wire_connected() && ble_link_count() >= 2;
        message(c64s ? "+/- C64 wechseln" : "C= gehalten", "1 2 3 = F-Satz");
        board_tone(3000, 60);
        return;
    }
    if (ev >= PS_SET1 && ev <= PS_SET3) {                    // F-key set (0.2.16)
        int set = ev - PS_SET1;
        if (!ftext_select_set(set)) { message("F-Satz", "erst Aufnahme beenden"); board_beep_error(); return; }
        char a[16];
        snprintf(a, sizeof(a), "F-Satz %u", (unsigned)(set & 3) + 1);
        message(a, ftext_set_name(set));
        board_tone(2000 + 1000 * set, 60);
        printf("C= + %d: F-key set %d\n", set + 1, set + 1);
        return;
    }
    kb_state_t only = {0};
    kb_press_code(&only, C_CMDR);
    link_switch(ev == PS_NEXT, &only);
}

static void prev_next_short(bool next) {
    if (cfg.btn_func == BTN_LED) {
        // LED strip off (or "Auto" on the battery): Prev / Next do nothing
        bool lit = cfg.led_strip == ONOFF_ON || (cfg.led_strip == ONOFF_AUTO && ext_power);
        if (!lit) return;
        cfg.led_mode = wrap(cfg.led_mode + (next ? 1 : -1), 1, LED_MODES);
        char l[16];
        snprintf(l, sizeof(l), "Effekt %d", cfg.led_mode);
        message(l, ledstrip_mode_name(cfg.led_mode));
        save_pending = true;
        save_at = make_timeout_time_ms(SAVE_DELAY_MS);
        board_tone(next ? 4000 : 2000, 100);
        return;
    }
    bool usb_active = usb_kbd_mounted() && !ble_link_ready() && !wire_connected() && !cfg.usb_kbd_off;
    if (!usb_active) { message("Emulator", "nur mit USB"); board_beep_error(); return; }
    usb_out_emu_key(next);
    if (usb_out_mode() == OUT_VICE) message(next ? "Alt+C" : "Alt+8", next ? "Modul" : "Diskette");
    else if (usb_out_mode() == OUT_MISTER) message("F12", "MiSTer-Menue");
    else message("Emulator", "nur VICE/MiSTer");
    board_tone(next ? 4000 : 2000, 100);
}

#define LONG_MS    700          // Prev / Next held: the other direction
#define REPEAT_MS  250

// one of Prev / Next in the menu: short = forward, held = backward with repeat
static void menu_button(bool next, int dir) {
    if (next) item = (item + M_ITEMS + dir) % M_ITEMS;
    else      item_change(item, dir);
    menu_activity = get_absolute_time();
    redraw_at = get_absolute_time();
}

// typing a name on the keyboard (menu): newly pressed keys only; DEL deletes, SHIFT + CLR empties
static bool type_name(const kb_state_t *k, const kb_state_t *before, char *name, size_t maxlen) {
    static const uint8_t letters[26] = { C_A, C_B, C_C, C_D, C_E, C_F, C_G, C_H, C_I, C_J, C_K, C_L, C_M,
                                         C_N, C_O, C_P, C_Q, C_R, C_S, C_T, C_U, C_V, C_W, C_X, C_Y, C_Z };
    static const uint8_t digits[10] = { C_0, C_1, C_2, C_3, C_4, C_5, C_6, C_7, C_8, C_9 };
    static const struct { uint8_t code; char c; } sym[] = {
        {C_SPACE, ' '}, {C_MINUS, '-'}, {C_PERIOD, '.'}, {C_SLASH, '/'}, {C_PLUS, '+'}, {C_COLON, ':'},
        {C_STAR, '*'}, {C_EQUAL, '='}, {C_AT, '@'}, {C_COMMA, ','},
    };
    bool shift = kb_held(k, C_LSHIFT) || kb_held(k, C_RSHIFT);
    size_t len = strlen(name);
    bool changed = false;
    for (uint8_t code = 0; code < 64; code++) {
        if (!kb_held(k, code) || kb_held(before, code)) continue;
        char c = 0;
        for (int i = 0; i < 26; i++) if (letters[i] == code) c = (char)((shift ? 'A' : 'a') + i);
        for (int i = 0; i < 10; i++) if (digits[i] == code) c = (char)('0' + i);
        for (unsigned i = 0; i < sizeof(sym) / sizeof(sym[0]); i++) if (sym[i].code == code) c = sym[i].c;
        if (code == C_DEL && len > 0) { name[--len] = 0; changed = true; }
        else if (code == C_HOME && shift) { len = 0; name[0] = 0; changed = true; }
        else if (c && len < maxlen) { name[len++] = c; name[len] = 0; changed = true; }
    }
    return changed;
}

// profile of the C64 we are connected to (cable = its own); before a connection the one used last
static void profile_tick(void) {
    int want = wire_connected() ? PROFILE_CABLE : ble_link_place();
    bool first = settings_profile_cur() < 0;
    if (want < 0 && first) want = cfg.link == LINK_CABLE ? PROFILE_CABLE : ble_link_last_place();
    if (want < 0 || want == settings_profile_cur() || menu) return;
    if (save_pending) { save_pending = false; settings_save(); }     // the old profile keeps its changes
    if (!settings_profile_select(want)) return;
    ftext_use_place(want);                            // its F-key set (0.2.16)
    redraw_at = get_absolute_time();
    if (first) return;
    char l[16], a[24];
    prof_label(want, l, sizeof(l));
    const char *n = settings_profile_name(want);
    snprintf(a, sizeof(a), "Profil %s", n[0] ? n : l);
    message(a, settings_kernal_list() ? "Kernal an" : "Kernal aus");
}

bool ui_tick(const kb_state_t *k) {
    static kb_state_t before;
    static bool prev_was, next_was, combo, long_fired;
    static absolute_time_t both_since, press_since, repeat_at;
    static bool both;
    static absolute_time_t restore_since;
    static int restore_level;

    board_tick();
    profile_tick();

    // display: set up again after a wake-up, try again while it does not answer
    if (oled_retries < 10 && cfg.oled != OLED_NONE && time_reached(oled_retry_at) &&
        (oled_reinit_once || !oled_present())) {
        oled_retries++;
        oled_reinit_once = false;
        oled_retry_at = make_timeout_time_ms(1000);
        apply_display();
        printf("display set up again: %s\n", oled_present() ? "ok" : "no answer");
    }

    // supply, LED strip
    if (time_reached(supply_at)) {
        measure_supply();
        supply_at = make_timeout_time_ms(SUPPLY_EVERY_MS);
    }
    ledstrip_tick(cfg.led_strip == ONOFF_ON || (cfg.led_strip == ONOFF_AUTO && ext_power));

    // any key: display on
    if (memcmp(k, &before, sizeof(before)) != 0 || board_prev() || board_next()) ui_wake();

    // Prev / Next
    bool p = board_prev(), n = board_next();
    if (p && n) {
        if (!both) { both = true; both_since = get_absolute_time(); }
        combo = true;
        if (absolute_time_diff_us(both_since, get_absolute_time()) >= MENU_HOLD_MS * 1000) {
            if (menu) menu_close(); else menu_open();
            both_since = make_timeout_time_ms(3600000);        // only once per hold
        }
    } else {
        both = false;
    }
    if ((p || n) && !(prev_was || next_was)) {                  // first one pressed
        press_since = get_absolute_time();
        long_fired = false;
    }
    restore_gate(k, &before);
    // in the menu: one key held -> backwards, repeated
    if (menu && !combo && (p != n) &&
        absolute_time_diff_us(press_since, get_absolute_time()) >= LONG_MS * 1000) {
        if (!long_fired || time_reached(repeat_at)) {
            menu_button(n, -1);
            long_fired = true;
            repeat_at = make_timeout_time_ms(REPEAT_MS);
        }
    }
    if (!p && !n) {
        if (!combo && !long_fired) {                            // short press, let go
            if (prev_was) { if (menu) menu_button(false, 1); else if (!link_switch(false, k) && !kernal_browse(false) && !usb_emu_combo(false, k->restore) && !c64u_combo(false, k->restore)) prev_next_short(false); }
            if (next_was) { if (menu) menu_button(true, 1);  else if (!link_switch(true, k) && !kernal_browse(true) && !usb_emu_combo(true, k->restore) && !c64u_combo(true, k->restore))  prev_next_short(true); }
        }
        combo = false;
        long_fired = false;
    }
    prev_was = p;
    next_was = n;

    if (menu && absolute_time_diff_us(menu_activity, get_absolute_time()) > MENU_TIMEOUT_MS * 1000ll) menu_close();

    // RESTORE held with VICE as USB output: signals for soft (3 s) / hard reset (5 s)
    bool usb_active = usb_kbd_mounted() && !ble_link_ready() && !wire_connected() && !cfg.usb_kbd_off;
    if (k->restore && !before.restore) { restore_since = get_absolute_time(); restore_level = 0; }
    if (k->restore && usb_active && usb_out_restore_resets() && !menu) {
        int64_t ms = absolute_time_diff_us(restore_since, get_absolute_time()) / 1000;
        if (restore_level == 0 && ms >= 3000) { restore_level = 1; board_tone(2000, 150); message("Reset", "loslassen"); }
        if (restore_level == 1 && ms >= 5000) {
            restore_level = 2;
            board_tone(2000, 150); board_tone(0, 50); board_tone(2000, 150);
            message("Hard-Reset", "loslassen");
        }
    }

    // RESTORE going out to the Pico64 (Bluetooth / cable): tones when its reset (2 s) and hard reset (4 s)
    // times are reached - the Pico64 counts from when it gets RESTORE (after the hold-back time here)
    static bool pr_out;
    static absolute_time_t pr_since;
    static int pr_level;
    bool pr = ui_restore_out() && (ble_link_ready() || wire_connected()) && !menu;
    if (pr && !pr_out) { pr_since = get_absolute_time(); pr_level = 0; c64u_used = false; }
    pr_out = pr;
    // C64 Ultimate (kernal keys off): RESTORE + M / F / P or Prev / Next - the Pico64 does no reset
    // after that, so no "Reset" tone / message either (0.2.14)
    if (pr && !settings_kernal_list() && (kb_held(k, C_M) || kb_held(k, C_F) || kb_held(k, C_P))) c64u_used = true;
    if (pr && !c64u_used) {
        int64_t ms = absolute_time_diff_us(pr_since, get_absolute_time()) / 1000;
        if (pr_level == 0 && ms >= 2000) { pr_level = 1; board_tone(2000, 150); message("Reset", "halten = Hard-Reset"); }
        if (pr_level == 1 && ms >= 4000) {
            pr_level = 2;
            board_tone(2000, 150); board_tone(0, 50); board_tone(2000, 150);
            message("Hard-Reset", "loslassen");
        }
    }

    // menu entries "Kernal-Namen" / "Profil-Name": the keyboard types the name (keys do not go to the C64 then)
    bool naming = menu && (item == M_KNAMES || item == M_FSET ||
                           (item == M_PROF && (prof_k == PROFILE_CABLE || ble_link_place_short(prof_k)[0])));
    if (naming && item == M_FSET) {                     // F-key set name (0.2.16)
        char name[FTEXT_SET_NAME_LEN + 1];
        snprintf(name, sizeof(name), "%s", ftext_set_name(ftext_set()));
        if (type_name(k, &before, name, FTEXT_SET_NAME_LEN)) {
            ftext_name_set(ftext_set(), name);
            fsname_dirty = true;
            menu_activity = get_absolute_time();
            redraw_at = get_absolute_time();
        }
    } else if (naming) {
        char name[KERNAL_NAME_LEN + 1];
        bool prof = item == M_PROF;
        snprintf(name, prof ? PROFILE_NAME_LEN + 1 : sizeof(name), "%s",
                 prof ? settings_profile_name(prof_k) : settings_kernal_name(kname_list(), kname_k));
        if (type_name(k, &before, name, prof ? PROFILE_NAME_LEN : KERNAL_NAME_LEN)) {
            if (prof) { settings_set_profile_name(prof_k, name); pname_dirty = true; }
            else      { settings_set_kernal_name(kname_list(), kname_k, name); knames_dirty = true; }
            menu_activity = get_absolute_time();
            redraw_at = get_absolute_time();
        }
    }

    // menu entry "Profil loeschen": RETURN forgets the chosen Pico64 and its settings
    bool pdel = menu && item == M_PDEL;
    if (pdel && kb_held(k, C_RETURN) && !kb_held(&before, C_RETURN)) {
        char l[16];
        prof_label(prof_k, l, sizeof(l));
        if (prof_k == PROFILE_CABLE || ble_link_place_short(prof_k)[0]) {
            settings_profile_forget(prof_k);
            if (prof_k != PROFILE_CABLE) ble_link_forget(prof_k);
            menu_close();
            message(l, "geloescht");
            board_beep_ok();
        } else {
            board_beep_error();
        }
    }

    // menu entry "F-Texte": RETURN starts recording (menu closes), CLR empties (keys do not go to the C64)
    bool ftexting = menu && item == M_FTEXT;
    if (ftexting) {
        bool shift = kb_held(k, C_LSHIFT) || kb_held(k, C_RSHIFT);
        int slot = ftext_slot_of(ftext_f);
        if (kb_held(k, C_RETURN) && !kb_held(&before, C_RETURN)) {
            menu_close();
            ftext_record_start(slot);
            ui_ftext_recording();
            printf("recording CTRL + %s\n", ftext_slot_name(slot));
        } else if (shift && kb_held(k, C_HOME) && !kb_held(&before, C_HOME)) {
            bool ok = ftext_clear(slot);
            if (ok) board_beep_ok(); else board_beep_error();
            menu_activity = get_absolute_time();
            redraw_at = get_absolute_time();
        }
    }

    before = *k;

    if (save_pending && time_reached(save_at)) { save_pending = false; settings_save(); }

    // display off after a while without keys
    uint32_t dim = settings_dim_ms();
    // display set-up sent again every 3 s while on (the module restarts on a 5 V dip)
    static absolute_time_t refresh_at;
    if (time_reached(refresh_at)) {
        refresh_at = make_timeout_time_ms(3000);
        if (oled_is_on() && oled_refresh()) redraw_at = get_absolute_time();
    }

    // display off after the set time (menu "Display aus", also with USB or the cable - "nie" keeps it on)
    if (oled_is_on() && dim && !menu && absolute_time_diff_us(last_activity, get_absolute_time()) > (int64_t)dim * 1000)
        oled_power(false);
    if (oled_is_on() && time_reached(redraw_at)) {
        draw();
        redraw_at = make_timeout_time_ms(REDRAW_EVERY_MS);
    }
    oled_tick();

    // the keys go to the C64 / computer - except while naming a kernal or on "F-Texte"
    // (stays held back until the keys are released after closing the menu with RETURN)
    static bool ft_hold;
    if (ft_hold && !ftexting && !pdel && kb_empty(k)) ft_hold = false;
    if (ftexting || pdel) ft_hold = true;
    return naming || ftexting || pdel || ft_hold;
}
