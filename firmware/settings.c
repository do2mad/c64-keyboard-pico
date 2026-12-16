// C64 Keyboard Pico – settings (config menu), stored in flash
// Copyright (c) 2026 Martin Oswald (1MHz.de) - SPDX-License-Identifier: MIT
//
// Stored with the BTstack TLV store (the flash sector BTstack uses on the Pico 2 W),
// like the USB output mode in usb_out.c.

#include "settings.h"

#include <stdio.h>
#include <string.h>
#include "btstack.h"
#include "btstack_tlv.h"

#define TLV_TAG         0x43364b50u     // 'C6KP'
#define SETTINGS_MAGIC  0xA2

settings_t cfg;
static void load_kernal_names(void);
static void load_profiles(void);
static int prof_cur;
static void prof_save_cur(void);

static void defaults(void) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.magic      = SETTINGS_MAGIC;
    cfg.btn_func   = BTN_LED;
    cfg.led_strip  = ONOFF_OFF;         // a LED strip on a battery makes no sense
    cfg.led_mode   = 1;
    cfg.led_bright = 2;                 // 32 like the original firmware
    cfg.led_count  = 23;
    cfg.sound      = 1;
    cfg.oled       = OLED_091;
    cfg.oled_dim   = 1;                 // 30 s
}

void settings_load(void) {
    defaults();
    load_kernal_names();
    load_profiles();
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    settings_t s;
    if (!tlv || tlv->get_tag(ctx, TLV_TAG, (uint8_t *)&s, sizeof(s)) != (int)sizeof(s)) return;
    if (s.magic != SETTINGS_MAGIC) return;
    if (s.btn_func >= BTN_COUNT || s.led_strip >= ONOFF_COUNT || s.led_mode < 1 || s.led_mode > LED_MODES ||
        s.led_bright > 4 || s.led_count < 1 || s.led_count > LED_COUNT_MAX || s.oled >= OLED_COUNT ||
        s.oled_dim >= DIM_COUNT || s.start_tune > 1 ||
        s.usb_kbd_off > 1 || s.sleep_sel > SLEEP_COUNT || s.sleep_tones_off > 1 ||
        s.link >= LINK_COUNT) return;
    cfg = s;
}

// ---- kernal lists: own TLV tags 'KNM1'..'KNM3', 8 names of up to KERNAL_NAME_LEN characters each
#define TLV_KNAMES 0x4B4E4D31u              // 'KNM1' (+ list - 1)
static char knames[3][8][KERNAL_NAME_LEN + 1];

static void load_kernal_names(void) {
    memset(knames, 0, sizeof(knames));
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (!tlv) return;
    for (int l = 0; l < 3; l++) {
        char buf[sizeof(knames[0])];
        if (tlv->get_tag(ctx, TLV_KNAMES + (uint32_t)l, (uint8_t *)buf, sizeof(buf)) != (int)sizeof(buf)) continue;
        for (int k = 0; k < 8; k++) buf[k * (KERNAL_NAME_LEN + 1) + KERNAL_NAME_LEN] = 0;
        memcpy(knames[l], buf, sizeof(buf));
    }
}

static bool ksel_valid(void) {
    uint8_t m = cfg.kernal_sel & 0xE0;
    return m == KERNAL_SEL_MARK || m == KERNAL_SEL_MARK7;
}

uint8_t settings_kernal_count(void) {
    return (cfg.kernal_sel & 0xE0) == KERNAL_SEL_MARK7 ? 7 : 8;
}

uint8_t settings_kernal_list(void) {
    return ksel_valid() ? (cfg.kernal_sel & 3) : 0;
}

uint8_t settings_kernal_cur(void) {
    uint8_t c = ksel_valid() ? ((cfg.kernal_sel >> 2) & 7) : 0;
    return c < settings_kernal_count() ? c : 0;
}

static void set_sel(uint8_t count, uint8_t list, uint8_t cur) {
    if (cur >= count) cur = 0;
    cfg.kernal_sel = (uint8_t)((count == 7 ? KERNAL_SEL_MARK7 : KERNAL_SEL_MARK) | ((cur & 7) << 2) | (list & 3));
}

void settings_set_kernal(uint8_t list, uint8_t cur) { set_sel(settings_kernal_count(), list, cur); }

void settings_set_kernal_count(uint8_t count) {
    set_sel(count == 7 ? 7 : 8, settings_kernal_list(), settings_kernal_cur());
}

const char *settings_kernal_name(uint8_t list, uint8_t k) {
    if (list < 1 || list > 3 || k > 7) return "";
    return knames[list - 1][k];
}

void settings_set_kernal_name(uint8_t list, uint8_t k, const char *name) {
    if (list < 1 || list > 3 || k > 7) return;
    snprintf(knames[list - 1][k], KERNAL_NAME_LEN + 1, "%s", name);
}

void settings_save_kernal_names(uint8_t list) {
    if (list < 1 || list > 3) return;
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (tlv) tlv->store_tag(ctx, TLV_KNAMES + (uint32_t)(list - 1), (const uint8_t *)knames[list - 1], sizeof(knames[0]));
    printf("kernal names (list %u) saved\n", list);
}

void settings_save(void) {
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (tlv) tlv->store_tag(ctx, TLV_TAG, (const uint8_t *)&cfg, sizeof(cfg));
    prof_save_cur();
    printf("settings saved%s\n", prof_cur >= 0 ? " (with the profile)" : "");
}

// ---- profiles: own TLV tags 'C6P0'..'C6P4'
#define TLV_PROF   0x43365030u              // 'C6P0' (+ profile)
#define PROF_MAGIC 0xB1
typedef struct {
    uint8_t magic, btn_func, led_strip, led_mode, led_bright, kernal_sel;
    char name[PROFILE_NAME_LEN + 1];
} prof_t;
static prof_t prof[PROFILES];
static int prof_cur = -1;
static void prof_from_cfg(prof_t *p);
static void prof_store(int i);
static void prof_save_cur(void) { if (prof_cur >= 0) { prof_from_cfg(&prof[prof_cur]); prof_store(prof_cur); } }

static void prof_from_cfg(prof_t *p) {
    p->magic = PROF_MAGIC;
    p->btn_func = cfg.btn_func; p->led_strip = cfg.led_strip; p->led_mode = cfg.led_mode;
    p->led_bright = cfg.led_bright; p->kernal_sel = cfg.kernal_sel;
}

static void prof_store(int i) {
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (tlv) tlv->store_tag(ctx, TLV_PROF + (uint32_t)i, (const uint8_t *)&prof[i], sizeof(prof[i]));
}

static void load_profiles(void) {
    memset(prof, 0, sizeof(prof));
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (!tlv) return;
    for (int i = 0; i < PROFILES; i++) {
        prof_t p;
        if (tlv->get_tag(ctx, TLV_PROF + (uint32_t)i, (uint8_t *)&p, sizeof(p)) != (int)sizeof(p)) continue;
        if (p.magic != PROF_MAGIC || p.btn_func >= BTN_COUNT || p.led_strip >= ONOFF_COUNT || p.led_mode < 1 ||
            p.led_mode > LED_MODES || p.led_bright > 4) continue;
        p.name[PROFILE_NAME_LEN] = 0;
        prof[i] = p;
    }
}

int settings_profile_cur(void) { return prof_cur; }
bool settings_profile_known(int p) { return p >= 0 && p < PROFILES && prof[p].magic == PROF_MAGIC; }
const char *settings_profile_name(int p) { return (p >= 0 && p < PROFILES) ? prof[p].name : ""; }

bool settings_profile_select(int p) {
    if (p < 0 || p >= PROFILES || p == prof_cur) return false;
    if (prof_cur >= 0) {                              // keep the one we leave (only if it changed)
        prof_t old = prof[prof_cur];
        prof_from_cfg(&prof[prof_cur]);
        if (memcmp(&old, &prof[prof_cur], sizeof(old)) != 0) prof_store(prof_cur);
    }
    if (settings_profile_known(p)) {
        cfg.btn_func = prof[p].btn_func; cfg.led_strip = prof[p].led_strip; cfg.led_mode = prof[p].led_mode;
        cfg.led_bright = prof[p].led_bright; cfg.kernal_sel = prof[p].kernal_sel;
        printf("profile %d: its settings\n", p + 1);
    } else {                                          // new: starts with the settings in use now
        prof_from_cfg(&prof[p]);
        prof_store(p);
        printf("profile %d: new, current settings taken over\n", p + 1);
    }
    prof_cur = p;
    return true;
}

void settings_set_profile_name(int p, const char *name) {
    if (p < 0 || p >= PROFILES) return;
    if (!settings_profile_known(p)) prof_from_cfg(&prof[p]);
    snprintf(prof[p].name, sizeof(prof[p].name), "%s", name);
}

void settings_save_profile_name(int p) {
    if (p < 0 || p >= PROFILES) return;
    if (p == prof_cur) prof_from_cfg(&prof[p]);
    prof_store(p);
    printf("profile %d name: %s\n", p + 1, prof[p].name);
}

void settings_profile_forget(int p) {
    if (p < 0 || p >= PROFILES) return;
    memset(&prof[p], 0, sizeof(prof[p]));
    const btstack_tlv_t *tlv; void *ctx;
    btstack_tlv_get_instance(&tlv, &ctx);
    if (tlv) tlv->delete_tag(ctx, TLV_PROF + (uint32_t)p);
    if (p == prof_cur) prof_cur = -1;
}

uint8_t settings_bright(void) { return (uint8_t)(8u << cfg.led_bright); }

uint32_t settings_dim_ms(void) {
    static const uint32_t ms[DIM_COUNT] = { 10000, 30000, 45000, 60000, 90000, 120000, 180000, 300000, 0 };
    return ms[cfg.oled_dim];
}

uint32_t settings_sleep_min(void) {
    static const uint8_t min[SLEEP_COUNT] = { 5, 10, 20, 30, 0 };
    return cfg.sleep_sel ? min[cfg.sleep_sel - 1] : 10;
}
