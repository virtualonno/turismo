#include <sys/types.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "gtos_internal.h"
#include "menu_context.h"
#include "replay_file.h"
/* Draws the neGcon calibration page in the options screen. */

enum {
    PAD_DEV_NEGCON = 2
};

enum {
    PAD_ACTION_STEER = 2,
    PAD_ACTION_ACCEL = 3,
    PAD_ACTION_BRAKE = 4
};

enum {
    PAD_CODE_ANALOG_BASE = 16
};

enum {
    NEGCON_CALIB_DRAW_STEER_MIN = 0,
    NEGCON_CALIB_DRAW_STEER_MAX = 1,
    NEGCON_CALIB_DRAW_ADJUST = 2
};

enum {
    NEGCON_CALIB_PULSE_PRIMARY = 0
};

typedef struct {
    unsigned char button[9];
    unsigned char steer_center;
    unsigned char steer_dead_zone;
    unsigned char steer_max_offset;
    unsigned char accel_lo;
    unsigned char accel_hi;
    unsigned char brake_lo;
    unsigned char brake_hi;
} NegconProfile;

typedef struct {
    unsigned char status;
    unsigned char id;
    unsigned char buttons[2];
    unsigned char axis[4];
} NegconPacket;

typedef struct {
    unsigned char initialized;
    unsigned char digital[9];
    NegconProfile negcon;
    unsigned char analog[15];
} PadProfile;

extern char k_gtos_jp_ctrl_steer_max_prompt[];
extern char k_gtos_jp_ctrl_steer_opp_max_prompt[];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
char *k_gtos_analog_calib_help_table[8] = {
    g_gtos_loc_strings_buf + 0x2127, g_gtos_loc_strings_buf + 0x2178, g_gtos_loc_strings_buf + 0x214b, g_gtos_loc_strings_buf + 0x21d4,
    g_gtos_loc_strings_buf + 0x21a7, g_gtos_loc_strings_buf + 0x222b, g_gtos_loc_strings_buf + 0x2204, g_gtos_loc_strings_buf + 0x225d,
};
#else
extern char k_gtos_jp_calib_steer_center_help[];
extern char k_gtos_jp_calib_steer_lock_help[];
extern char k_gtos_jp_calib_steer_margin_help[];
extern char k_gtos_jp_calib_accel_lock_help[];
extern char k_gtos_jp_calib_accel_margin_help[];
extern char k_gtos_jp_calib_brake_lock_help[];
extern char k_gtos_jp_calib_brake_margin_help[];
extern char k_gtos_jp_calib_exit_help[];
char *k_gtos_analog_calib_help_table[8] = {
    k_gtos_jp_calib_steer_center_help, k_gtos_jp_calib_steer_lock_help, k_gtos_jp_calib_steer_margin_help, k_gtos_jp_calib_accel_lock_help,
    k_gtos_jp_calib_accel_margin_help, k_gtos_jp_calib_brake_lock_help, k_gtos_jp_calib_brake_margin_help, k_gtos_jp_calib_exit_help,
};
#endif

#if defined(VERSION_US)
extern char g_gtos_us_ctrl_accel_label[];
extern char g_gtos_us_ctrl_brakes_label[];
extern char g_gtos_us_ctrl_exit_label[];
extern char g_gtos_us_ctrl_push_r_hint[];
#define STR_ACCEL g_gtos_us_ctrl_accel_label
#define STR_BRAKE g_gtos_us_ctrl_brakes_label
#define STR_EXIT g_gtos_us_ctrl_exit_label
#define STR_HINT g_gtos_us_ctrl_push_r_hint
#elif defined(VERSION_EU)
extern char g_gtos_eu_ctrl_accel_label[];
extern char g_gtos_eu_ctrl_brakes_label[];
extern char g_gtos_eu_ctrl_exit_label[];
extern char g_gtos_eu_ctrl_push_r_hint[];
#define STR_ACCEL g_gtos_eu_ctrl_accel_label
#define STR_BRAKE g_gtos_eu_ctrl_brakes_label
#define STR_EXIT g_gtos_eu_ctrl_exit_label
#define STR_HINT g_gtos_eu_ctrl_push_r_hint
#else
extern char k_gtos_jp_car_stat_accel_label[];
extern char k_gtos_jp_ctrl_brake_label[];
extern char k_gtos_str_exit_jp[];
extern char k_gtos_jp_ctrl_push_r_hint[];
#define STR_ACCEL k_gtos_jp_car_stat_accel_label
#define STR_BRAKE k_gtos_jp_ctrl_brake_label
#define STR_EXIT k_gtos_str_exit_jp
#define STR_HINT k_gtos_jp_ctrl_push_r_hint
#endif

int menu_palette_color(int index, int level);
int pack_gray_rgb(int gray);
int menu_pulse_channel(int channel, int scale);
#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
int kanji_string_width(unsigned char *text);
#endif
int draw_text_kerned(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
int clamp_int(int val, int lo, int hi);
void negcon_draw_steer_capture_gauge(int value, int lo, int hi, int ot, int x, int y, int shade, int reference);
void negcon_draw_steer_gauge(int value, int lo, int hi, int center, int margin, int limit, int ot, int x, int y, int shade, int selection, int lower, int upper);
void negcon_draw_pedal_gauge(int value, int lo, int hi, int margin, int limit, int ot, int x, int y, int shade, int selection, char *label);
void bmp_font_select(int font);
void font_set_code(int code);
void bmp_font_set_color(unsigned int rgb);

void negcon_calib_draw(int screen, int x, int y, int brightness, int choice, PadProfile *profile, int slot, int mode)
{
    int lo = 0;
    int hi = 1;
    int lower = -1;
    int upper = -1;
    NegconProfile *cfg = &profile->negcon;
    NegconPacket *buf;
    int kind;
    int steer;
    int sel;
    int accel;
    int brake;
    int left;

    g_gtos_pad_cfg_edit_focus = mode;
    buf = g_gtos_pad_cfg_raw_bufs[slot];
    kind = g_gtos_pad_cfg_dev_kind[slot];
    switch (g_gtos_analog_calib_axis_mode) {
    case NEGCON_CALIB_DRAW_STEER_MIN: {
        char *msg;
        steer = buf->axis[0];
        negcon_draw_steer_capture_gauge(steer, 0, 255, screen, x - 128, y + 35, brightness, -1);
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        bmp_font_select(2);
        font_set_code(2);
        msg = k_gtos_jp_ctrl_steer_max_prompt;
        draw_text_kerned(screen, x - (font_text_width_spaced(2, msg, 0) >> 1), y + 140, msg, 0);
#else
        msg = k_gtos_jp_ctrl_steer_max_prompt;
        draw_kanji_string(screen, x - (kanji_string_width(msg) >> 1), y + 140, msg);
#endif
        return;
    }
    case NEGCON_CALIB_DRAW_STEER_MAX: {
        char *msg;
        steer = buf->axis[0];
        negcon_draw_steer_capture_gauge(steer, 0, 255, screen, x - 128, y + 35, brightness, g_gtos_negcon_calib_lo);
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        bmp_font_select(2);
        font_set_code(2);
        msg = k_gtos_jp_ctrl_steer_opp_max_prompt;
        draw_text_kerned(screen, x - (font_text_width_spaced(2, msg, 0) >> 1), y + 140, msg, 0);
#else
        msg = k_gtos_jp_ctrl_steer_opp_max_prompt;
        draw_kanji_string(screen, x - (kanji_string_width(msg) >> 1), y + 140, msg);
#endif
        return;
    }
    case NEGCON_CALIB_DRAW_ADJUST:
        lower = g_gtos_negcon_calib_lo;
        upper = g_gtos_negcon_calib_hi;
        break;
    }

    sel = (g_gtos_pad_cfg_edit_focus != 0) ? choice : -1;
    if (kind == PAD_DEV_NEGCON) {
        int axis;
        if (cfg->button[PAD_ACTION_STEER] >= PAD_CODE_ANALOG_BASE) {
            steer = buf->axis[0];
            lo = cfg->steer_dead_zone;
            hi = cfg->steer_max_offset;
        } else {
            steer = -1;
        }
        axis = cfg->button[PAD_ACTION_ACCEL];
        if (axis >= PAD_CODE_ANALOG_BASE) {
            accel = buf->axis[axis - PAD_CODE_ANALOG_BASE];
        } else {
            accel = -1;
        }
        axis = cfg->button[PAD_ACTION_BRAKE];
        if (axis >= PAD_CODE_ANALOG_BASE) {
            brake = buf->axis[axis - PAD_CODE_ANALOG_BASE];
        } else {
            brake = -1;
        }
    } else {
        steer = -1;
        accel = -1;
        brake = -1;
    }

    left = x - 128;
    negcon_draw_steer_gauge(steer, 0, 255, cfg->steer_center, cfg->steer_dead_zone, cfg->steer_max_offset, screen, left, y + 35, brightness, sel, lower, upper);
    negcon_draw_pedal_gauge(accel, 0, 255, cfg->accel_lo, cfg->accel_hi, screen, left, y + 78, brightness, sel - 3, STR_ACCEL);
    negcon_draw_pedal_gauge(brake, 0, 255, cfg->brake_lo, cfg->brake_hi, screen, left, y + 108, brightness, sel - 5, STR_BRAKE);

    if (g_gtos_pad_cfg_edit_focus != 0) {
        int col;
        char *exit_str;
        bmp_font_select(1);
        font_set_code(0);
        if (choice == 7) {
            col = menu_palette_color(6, menu_pulse_channel(NEGCON_CALIB_PULSE_PRIMARY, brightness >> 1));
        } else {
            col = menu_palette_color(6, brightness >> 1);
        }
        bmp_font_set_color(col);
        exit_str = STR_EXIT;
        draw_text_kerned(screen, x - (font_text_width_spaced(1, exit_str, 0) >> 1) + 64, y + 24, exit_str, 0);
    }

    if (sel >= 0) {
        char *help;
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_select(1);
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        help = k_gtos_analog_calib_help_table[sel];
        draw_text_kerned(screen, x - (font_text_width_spaced(1, help, 0) >> 1), y + 146, help, 0);
#else
        help = k_gtos_analog_calib_help_table[sel];
        draw_kanji_string(screen, x - (kanji_string_width(help) >> 1), y + 146, help);
#endif
    }

    if (g_gtos_pad_cfg_edit_focus != 0) {
        if (sel != 7) {
            char *hint;
            bmp_font_set_color(menu_palette_color(7, brightness >> 1));
            bmp_font_select(1);
            font_set_code(0);
            hint = STR_HINT;
            draw_text_kerned(screen, x - (font_text_width_spaced(1, hint, 0) >> 1), y + 8, hint, 0);
        }
        if (steer >= 0) {
            int angle = steer - cfg->steer_center;
            if (hi == lo) {
                angle = 0x800;
            } else if (angle >= 0) {
                angle = clamp_int(angle, lo, hi) - lo;
                angle = 0x800 - ((angle << 10) / (hi - lo));
            } else {
                angle = clamp_int(-angle, lo, hi) - lo;
                angle = ((angle << 10) / (hi - lo)) + 0x800;
            }
            car_preview_draw(screen, x, y + 32, 0xe00, 0, 0, 0, 0x800 - angle, 0, 0, 0, 0x8000, 0x8000, g_gtos_p1_car_model_buf, 21, 0x4018, 29, 0x7c38, 450, 64, 64);
        }
    }
}

/* Demo replay screen: picks a replay from the card's replay file, gathers its
   blocks into the save area, checks its EDC and starts it. */

#ifndef offsetof
#define offsetof(type, member) ((size_t)&((type *)0)->member)
#endif

extern ReplayDir g_gtos_demo_replay_dir;

void load_as_replay(char *data, int unused_size);
int replay_fat_nth_sector(char *, int, int);
int menu_push_screen(int);
void menu_play_sfx(int);
void kanji_cache_enable(void);
void shell_xa_poll(void);
#ifdef VERSION_US
int replay_load_list_input_us(void *input, void *unused_dir);
#define replay_load_list_input replay_load_list_input_us
#elif defined(VERSION_EU)
int replay_load_list_input_eu(void *input, void *unused_dir);
#define replay_load_list_input replay_load_list_input_eu
#else
int replay_load_list_input(void *input, void *unused_dir);
#endif
int calc_edc(char *, int);

static int demo_replay_update(void)
{
    char *menu = g_gtos_active_menu_ctx;
    ReplayDir *dir;
    int result;
    int sound;
    int slot;
    int i;
    char *dest;
    char *data;
    int size;
    int edc;

    shell_xa_poll();
    result = MENU_ACTION_STAY;
    if (menu[0] != 0) {
        kanji_cache_enable();
        dir = &g_gtos_demo_replay_dir;
        slot = replay_load_list_input(menu + 2, (char *)dir - offsetof(ReplayFileHeader, dir));
        switch (slot) {
        case -1: /* stay */
            break;
        case -2: /* cancel */
            sound = 2;
            goto notify;
        case 64: /* empty slot */
            sound = 4;
    notify:
            result = MENU_ACTION_POP;
            menu_play_sfx(sound);
            goto done;
        default:
            menu_play_sfx(5);
            i = 0;
            dest = g_gtos_mc_save_area;
            for (;;) {
                int block = replay_fat_nth_sector(g_gtos_arcade_archive_buf, slot, i);
                printf("%d ", block);
                result = block;
                if (result < 0)
                    break;
                memcpy(dest, (char *)dir - offsetof(ReplayFileHeader, dir) + sizeof(ReplayFileHeader) + result * REPLAY_SECTOR_SIZE, REPLAY_SECTOR_SIZE);
                dest += REPLAY_SECTOR_SIZE;
                ++i;
            }
            size = dir->entries[slot].blocks * REPLAY_SECTOR_SIZE;
            edc = dir->entries[slot].edc;
            data = g_gtos_mc_save_area;
            if (edc != calc_edc(data, size)) {
                printf("    edc error.\n");
                return MENU_ACTION_STAY;
            }
            load_as_replay(data, size);
            menu_push_screen((int)k_gtos_replay_launch_screen_desc);
            return MENU_ACTION_PUSH;
        }
    }
done:
    return result;
}

extern int demo_replay_draw(int, int, int, int, int);
extern int demo_replay_enter(void);
extern char g_demo_title_str[];

void *k_gtos_demo_replay_screen_desc[7] = {
    (void *)0x200,
    (void *)g_demo_title_str,
    (void *)demo_replay_update,
    (void *)demo_replay_draw,
    (void *)demo_replay_enter,
    (void *)demo_replay_enter,
    (void *)0x13,
};
