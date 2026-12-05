/* SPDX-License-Identifier: GPL-3.0-only */
/* Lowrey FM on remotefm1.com, natively: main.c (an FM1 Studio program, fm1.h) built as one unit with this glue,
 * on FM1VST's core ABI (core-api/fm1core.h) and its common helpers (core-glue/common/README.md). The glue is fm1.h
 * itself, made from the ABI's panel - as FM1 Studio's simulator makes it from the page:
 *
 *   the screen   fm1_lcd_fill_rect / fm1_lcd_blit write the panel's LCD (big-endian RGB565) and count the writes
 *   the input    the panel's keys and buttons (fm1.h's numbers are the matrix ids: the factory wiring,
 *                fm1p_panel_default), its encoders (the same order), MASTER (0..1023)
 *   the LEDs     fm1.h's five levels per key id onto the panel (PLAY: its green LED, and its red at PLAY's place)
 *   the sound    audio() renders 256 frames of signed 24-bit (Q23): common/fifo.c serves them as the ABI's 128-frame
 *                int16 blocks (>> 8), sample for sample. loop() runs once for each block rendered, as on the FM-1
 *   the store    fm1_store_save / load: 16 slots of 4 KiB in the NOR image (common/nor.c), from 0xE0000: a save
 *                erases its sector (the device's silent blocks) and writes [length, data]
 *   MIDI         fm1_midi_take from the host's packets, fm1_midi_send to the host (rings of 256 and 64) */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>                       /* before exit.h: its prototypes must not see the macros */
#include <string.h>
#include "fm1core.h"
#include "version.h"
#include "nor.h"
#include "fifo.h"
#include "panel.h"
#include "exit.h"
#include "env.h"                          /* getenv -> NULL: no environment in a core */
#include "fm1.h"

fm1panel_t fm1core_lw_panel;
static const int8_t fm1core_lw_keymap[6][FM1P_NCOL] = FM1P_KEYMAP_INIT;
static uint32_t fm1core_lw_ms;

/* ---------------------------------------------------------------- fm1.h --- */
volatile fm1_in_t fm1_in;
static int32_t fm1core_lw_enc[FM1_NENC];
static uint32_t fm1core_lw_master = 800u;
static uint32_t fm1core_lw_btn_seen, fm1core_lw_note_seen;
static uint8_t fm1core_lw_led[FM1_NLED];
static int fm1core_lw_dim_low;
static uint32_t fm1core_lw_mi[256], fm1core_lw_mi_r, fm1core_lw_mi_w;     /* MIDI in, from the host */
static uint32_t fm1core_lw_mo[64], fm1core_lw_mo_r, fm1core_lw_mo_w;      /* MIDI out, to the host */
static int fm1core_lw_in_audio;

int fm1_lcd_fill_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint16_t rgb)
{
    if (x + w > FM1_LCD_WIDTH || y + h > FM1_LCD_HEIGHT) return -2;
    const uint16_t be = (uint16_t)((rgb >> 8) | (rgb << 8));
    for (uint32_t j = y; j < y + h; j++)
        for (uint32_t i = x; i < x + w; i++) fm1core_lw_panel.lcd[j * FM1P_LCD_W + i] = be;
    fm1core_lw_panel.lcd_writes++;
    return 0;
}
int fm1_lcd_blit(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const uint16_t *pixels, uint32_t pixel_count)
{
    if (x + w > FM1_LCD_WIDTH || y + h > FM1_LCD_HEIGHT || pixel_count < w * h) return -2;
    for (uint32_t j = 0; j < h; j++)
        for (uint32_t i = 0; i < w; i++) {
            const uint16_t c = pixels[j * w + i];
            fm1core_lw_panel.lcd[(y + j) * FM1P_LCD_W + x + i] = (uint16_t)((c >> 8) | (c << 8));
        }
    fm1core_lw_panel.lcd_writes++;
    return 0;
}
uint32_t fm1_input_edges(uint32_t *released)
{
    const uint32_t now = fm1_in.buttons, down = now & ~fm1core_lw_btn_seen, up = fm1core_lw_btn_seen & ~now;
    fm1core_lw_btn_seen = now;
    if (released) *released = up;
    return down;
}
uint32_t fm1_input_note_edges(void)
{
    const uint32_t now = fm1_in.notes, down = now & ~fm1core_lw_note_seen;
    fm1core_lw_note_seen = now;
    return down;
}
void fm1_led_key(uint32_t id, int on) { if (id < FM1_NLED) fm1core_lw_led[id] = on ? FM1_LED_ON : FM1_LED_OFF; }
void fm1_led_level(uint32_t id, int level) { if (id < FM1_NLED) fm1core_lw_led[id] = (uint8_t)level; }
void fm1_led_dim_low(int low) { fm1core_lw_dim_low = low != 0; }
int32_t fm1_enc_take(uint32_t e)
{
    if (e >= FM1_NENC) return 0;
    const int32_t d = fm1core_lw_enc[e];
    fm1core_lw_enc[e] = 0;
    return d;
}
uint32_t fm1_master(void) { return fm1core_lw_master; }
int fm1_battery(void) { return FM1_BATTERY_USB; }
int fm1_midi_take(uint32_t *packet)
{
    if (fm1core_lw_mi_r == fm1core_lw_mi_w) return 0;
    *packet = fm1core_lw_mi[fm1core_lw_mi_r];
    fm1core_lw_mi_r = (fm1core_lw_mi_r + 1u) & 255u;
    return 1;
}
int fm1_midi_send(uint32_t packet)
{
    const uint32_t n = (fm1core_lw_mo_w + 1u) & 63u;
    if (n == fm1core_lw_mo_r || ((packet >> 8) & 0x80u) == 0u) return 0;
    fm1core_lw_mo[fm1core_lw_mo_w] = packet;
    fm1core_lw_mo_w = n;
    return 1;
}
#define FM1CORE_LW_STORE 0xE0000u          /* 16 slots of one 4 KiB sector each */
int fm1_store_load(uint32_t slot, void *data, uint32_t max)
{
    if (slot >= FM1_STORE_SLOTS || !data || fm1core_lw_in_audio) return -2;
    uint32_t len = 0;
    fm1nor_read(FM1CORE_LW_STORE + slot * FM1NOR_SECTOR, &len, 4);
    if (len == 0xFFFFFFFFu || len > FM1_STORE_MAX) return -1;
    if (len > max) len = max;
    fm1nor_read(FM1CORE_LW_STORE + slot * FM1NOR_SECTOR + 4u, data, len);
    return (int)len;
}
int fm1_store_save(uint32_t slot, const void *data, uint32_t len)
{
    static uint8_t buf[4 + FM1_STORE_MAX];
    if (slot >= FM1_STORE_SLOTS || len > FM1_STORE_MAX || !data || fm1core_lw_in_audio) return -2;
    const uint32_t off = FM1CORE_LW_STORE + slot * FM1NOR_SECTOR;
    if (fm1nor_erase(off) < 0) return -1;
    if (len == 0u) return 0;
    memcpy(buf, &len, 4);
    memcpy(buf + 4, data, len);
    return fm1nor_prog_span(off, buf, 4u + len) < 0 ? -1 : 0;
}

/* ---------------------------------------------------------------- the firmware --- */
#define LOWREY_OWN_MASTER                 /* (no platform volume here: Lowrey FM follows MASTER itself) */
#include "main.c"
#include "exit_end.h"

/* ---------------------------------------------------------------- the glue --- */
static fm1fifo_t fm1core_lw_fifo;
static uint32_t fm1core_lw_blocks, fm1core_lw_looped;
static uint32_t fm1core_lw_tap_keys, fm1core_lw_tap_btns;   /* taps (down and up within a ms), until loop() saw them */

static void fm1core_lw_render(void *ctx, void *buf, uint32_t frames)
{
    (void)ctx;
    fm1core_lw_in_audio = 1;
    audio((int32_t *)buf, (int)frames);
    fm1core_lw_in_audio = 0;
    fm1core_lw_blocks++;
}

static void fm1core_lw_input(void)
{
    fm1panel_t *p = &fm1core_lw_panel;
    fm1core_lw_tap_keys |= fm1p_take_key_taps(p);
    fm1core_lw_tap_btns |= fm1p_take_button_taps(p);
    fm1_in.notes = p->keys | fm1core_lw_tap_keys;
    fm1_in.buttons = p->buttons | fm1core_lw_tap_btns;
    for (uint32_t e = 0; e < FM1_NENC; e++) fm1core_lw_enc[e] += fm1p_take_enc(p, e);
    if (p->master > 0) fm1core_lw_master = (uint32_t)(p->master > 1023 ? 1023 : p->master);
}

static uint8_t fm1core_lw_level(uint8_t lv)
{
    switch (lv) {
    case FM1_LED_GLOW: return fm1core_lw_dim_low ? FM1P_LED_FAINT : FM1P_LED_DIM;
    case FM1_LED_MID: return fm1core_lw_dim_low ? FM1P_LED_DIM : FM1P_LED_MID;
    case FM1_LED_ON: return FM1P_LED_LIT;
    case FM1_LED_BREATH: {                 /* dark to about 60 % and back in 1.1 s, all together */
        const uint32_t t = fm1core_lw_ms % 1100u;
        const uint32_t tri = t < 550u ? t : 1100u - t;
        return (uint8_t)((tri * (fm1core_lw_dim_low ? 77u : 153u)) / 550u);
    }
    default: return FM1P_LED_OFF;
    }
}
static void fm1core_lw_leds(void)
{
    fm1panel_t *p = &fm1core_lw_panel;
    for (uint32_t id = 0; id < FM1_NKEY; id++)
        if (id != FM1_BTN_PLAY) fm1p_led_id(p, &fm1core_lw_keymap[0][0], (int)id, fm1core_lw_level(fm1core_lw_led[id]));
    p->led_play_green = fm1core_lw_level(fm1core_lw_led[FM1_BTN_PLAY]);
    fm1p_led_id(p, &fm1core_lw_keymap[0][0], FM1_BTN_PLAY, fm1core_lw_level(fm1core_lw_led[FM1_LED_PLAY_RED]));
}

/* loop() once for each audio block rendered since it last ran (the FM-1's rhythm) */
static void fm1core_lw_run(void)
{
    if (fm1core_halted()) return;
    fm1core_lw_input();
    if (fm1core_lw_blocks != fm1core_lw_looped) {
        fm1core_lw_looped = fm1core_lw_blocks;
        loop();
        fm1core_lw_tap_keys = fm1core_lw_tap_btns = 0u;   /* (seen: gone) */
        fm1_in.notes = fm1core_lw_panel.keys;
        fm1_in.buttons = fm1core_lw_panel.buttons;
    }
    fm1core_lw_leds();
}

void fm1core_lw_options(const char *flash_path, int no_flash, int save_on_exit, int headless)
{
    (void)save_on_exit;
    fm1nor_options(flash_path, no_flash, headless, "build/lowrey/flash.bin");
}
int fm1core_lw_boot_options(int fail, const char *reason, int stage)
{
    (void)fail; (void)reason; (void)stage;
    return 1;
}
void fm1core_lw_init(int demo)
{
    (void)demo;
    fm1panel_t *p = &fm1core_lw_panel;
    fm1nor_open();
    fm1p_panel_default(p);
    if (p->master <= 0) p->master = (int32_t)fm1core_lw_master;
    fm1core_lw_input();
    fm1fifo_init(&fm1core_lw_fifo, FM1_AUDIO_BLOCK, 2, FM1FIFO_S32, 8, fm1core_lw_render, NULL);
    setup();
    loop();                                /* the first screen */
    fm1core_lw_leds();
}
void fm1core_lw_tick(uint32_t ms)
{
    fm1core_lw_ms = ms;
    if (!fm1core_halted()) fm1core_lw_input();
}
void fm1core_lw_frame(void) { fm1core_lw_run(); }
void fm1core_lw_idle(void) { fm1core_lw_run(); }
void fm1core_lw_audio(int16_t *stereo, uint32_t frames)
{
    for (uint32_t done = 0; done < frames; done += FM1P_BLOCK) {
        int16_t *o = stereo + 2u * done;
        if (fm1core_halted() || fm1nor_stall_take()) {   /* (a flash erase: the device's silent blocks) */
            memset(o, 0, sizeof(int16_t) * 2u * FM1P_BLOCK);
            continue;
        }
        fm1fifo_pull(&fm1core_lw_fifo, o, FM1P_BLOCK);
    }
}
int fm1core_lw_midi_in(uint32_t pkt)
{
    const uint32_t n = (fm1core_lw_mi_w + 1u) & 255u;
    if (n == fm1core_lw_mi_r) return 0;
    fm1core_lw_mi[fm1core_lw_mi_w] = pkt;
    fm1core_lw_mi_w = n;
    return 1;
}
int fm1core_lw_midi_out_take(uint32_t *pkt)
{
    if (fm1core_lw_mo_r == fm1core_lw_mo_w) return 0;
    *pkt = fm1core_lw_mo[fm1core_lw_mo_r];
    fm1core_lw_mo_r = (fm1core_lw_mo_r + 1u) & 63u;
    return 1;
}
void fm1core_lw_dump(void) {}
void fm1core_lw_stats(uint32_t *shed, uint32_t *cpu_pct)
{
    if (shed) *shed = 0;
    if (cpu_pct) *cpu_pct = 0;
}
void fm1core_lw_ui_info(char *buf, uint32_t n) { snprintf(buf, n, "bank %d view %d", g_bank, g_view); }
const int8_t *fm1core_lw_keymap_get(void) { return &fm1core_lw_keymap[0][0]; }
int fm1core_lw_halted(void) { return fm1core_halted(); }
void fm1core_lw_shutdown(void) { fm1nor_close(); }
uint8_t *fm1core_lw_flash(void) { return fm1nor_flash(); }
uint32_t fm1core_lw_flash_dirty(void) { return fm1nor_dirty(); }
int fm1core_lw_flash_stage(const uint8_t *bytes, uint32_t n) { return fm1nor_stage(bytes, n); }
int fm1core_lw_flash_sync(void) { return 1; }   /* (Lowrey FM saves on its own, a moment after a change) */
