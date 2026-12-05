#include "texture_sprite.h"
#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite g_gtos_arcade_maker_logo_sprites[21] = {
    { 0x1f, 0, 0x7c3e1888, 120, 24, (24 << 16) | 120 },
    { 0x1f, 0, 0x7c3f3000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7c7c4800, 112, 24, (24 << 16) | 112 },
    { 0x1f, 0, 0x7c7d6000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7c7e7800, 232, 24, (24 << 16) | 232 },
    { 0x1f, 0, 0x7c7f9000, 216, 24, (24 << 16) | 216 },
    { 0x1f, 0, 0x7c3d1800, 136, 24, (24 << 16) | 136 },
    { 0x1f, 0, 0x7c3c0000, 168, 24, (24 << 16) | 168 },
    { 0x1f, 0, 0x7cbc4870, 144, 24, (24 << 16) | 144 },
    { 0x1f, 0, 0x7cbe30a0, 96, 24, (24 << 16) | 96 },
    { 0x1f, 0, 0x7cbda800, 152, 24, (24 << 16) | 152 },
    { 0x1f, 0, 0x7cbfc000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7cfcd800, 120, 24, (24 << 16) | 120 },
    { 0x1f, 0, 0x7e3d60f0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e3e70f0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e3f80e8, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7cd0a0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7dd0b0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7ed0c0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7fd0d0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7ebcd0e0, 16, 16, (16 << 16) | 16 },
};
TextureSprite g_gtos_arcade_car_badge_sprites[3] = {
    { 0x1f, 0, 0x7dbe00a8, 88, 16, (16 << 16) | 88 },
    { 0x1f, 0, 0x7dbf60a0, 40, 24, (24 << 16) | 40 },
    { 0x1f, 0, 0x7dfc60c8, 40, 24, (24 << 16) | 40 },
};
asm(
    "\t.globl\tg_gtos_arcade_maker_sprites_us\ng_gtos_arcade_maker_sprites_us = g_gtos_arcade_maker_logo_sprites + 16\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_arcade_maker_sprites_eu\ng_gtos_arcade_maker_sprites_eu = g_gtos_arcade_maker_logo_sprites + 16\n"
#endif
);
#else
extern TextureSprite g_gtos_arcade_car_badge_sprites[];
#endif
void draw_sprite(TextureSprite *, unsigned int *, int, int, int);

enum {
    CAR_BADGE_NONE = 0,
    CAR_BADGE_PRIMARY = 1,
    CAR_BADGE_ALT_A = 2,
    CAR_BADGE_ALT_B = 3,
    CAR_BADGE_ALT_A_AND_PRIMARY = 4
};

void draw_car_badge(int badge_type, int ot, int right_x, int y, int shade)
{
    switch (badge_type) {
    case CAR_BADGE_NONE:
        break;
    case CAR_BADGE_PRIMARY:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[0], (unsigned int *)ot, right_x - g_gtos_arcade_car_badge_sprites[0].w, y, shade);
        break;
    case CAR_BADGE_ALT_A:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[1], (unsigned int *)ot, right_x - g_gtos_arcade_car_badge_sprites[1].w, y, shade);
        break;
    case CAR_BADGE_ALT_B:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[2], (unsigned int *)ot, right_x - g_gtos_arcade_car_badge_sprites[2].w, y, shade);
        break;
    case CAR_BADGE_ALT_A_AND_PRIMARY:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[1], (unsigned int *)ot, right_x - g_gtos_arcade_car_badge_sprites[1].w - g_gtos_arcade_car_badge_sprites[0].w, y, shade);
        draw_sprite(&g_gtos_arcade_car_badge_sprites[0], (unsigned int *)ot, right_x - g_gtos_arcade_car_badge_sprites[0].w, y, shade);
        break;
    }
}

/* Arcade car-select spec panel: a car's power, drivetrain icon and class letter. */
#define GTOS_DEFINE_CAR_SPEC_TABLE
#include "car_spec.h"

extern TextureSprite g_gtos_arcade_drivetrain_sprites[];
int menu_gray_color(int gray);
void draw_text_spaced(int ot, int x, int y, char *text, int pitch, int font);
void format_power(char *text, int value, char *suffix);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int str);

extern const char k_gtos_str_ps_unit_jp[];
extern const char k_gtos_jp_car_class_label[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern ArcadeCarSpec g_gtos_arcade_car_spec_table[10][4];
#else
extern ArcadeCarSpec g_gtos_arcade_car_spec_table[];
#endif

void draw_car_specs(int ot, int maker, int car, int x, int y, int label_x, int label_y, int shade, int small)
{
    int label_font;
    int class_font;
    CarSpec *spec;
    unsigned char flags;
    int color;
    int power;
    char text[16];
    TextureSprite *sprite;
    char *sprites;
    const char *label;
    int label_width;

    if (small == 0) {
        label_font = 2;
        class_font = 3;
    } else {
        label_font = 1;
        class_font = 2;
    }
    spec = (CarSpec *)(car * 10 + maker * 40 + (int)g_gtos_arcade_car_spec_table);
    flags = spec->flags;
    color = menu_gray_color(shade);
    font_set_tint(color);
    font_set_face(2);
    font_set_mode(0);
    power = spec->power;
    format_power(text, power, k_gtos_str_ps_unit_jp);
    draw_text_spaced(ot, x, y, text, 10, 2);
    sprites = (char *)g_gtos_arcade_drivetrain_sprites;
    sprite = (TextureSprite *)(sprites + (flags & 0x30));
    draw_sprite(sprite, ot, x - sprite->w, y, shade);
    text[0] = (flags >> 6) + 'A';
    text[1] = 0;
    color = menu_gray_color(shade >> 1);
    font_set_tint(color);
    font_set_face(label_font);
    label = k_gtos_jp_car_class_label;
    draw_spaced_text(ot, label_x, label_y, label, 0);
    label_width = font_text_width_spaced(label_font, label, 0);
    font_set_face(class_font);
    color = menu_gray_color(shade);
    font_set_tint(color);
    font_print_string(ot, label_x + label_width + 2, label_y - 7, text);
}

#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite g_gtos_arcade_drivetrain_sprites[4] = {
    { 31, 0, 0x7dfda898u, 48, 16, 0x00100030u },
    { 31, 0, 0x7dfeb0c8u, 48, 16, 0x00100030u },
    { 31, 0, 0x7dffc0a0u, 48, 16, 0x00100030u },
    { 31, 0, 0x7e3cc0d0u, 48, 16, 0x00100030u },
};

unsigned char k_gtos_arcade_maker_car_counts[12] = { 4, 4, 4, 4, 2, 4, 4, 4, 3, 3, 0, 0 };

ArcadeCarSpec g_gtos_arcade_car_spec_table[10][4] = {
    {
        {  0, 0x30, { 0xcd, 0xff, 0xff }, 0, 15, 280 },
        {  0, 0x10, { 0xcd, 0xcd, 0x9b }, 0, 14, 280 },
        {  0, 0x50, { 0x9b, 0x9b, 0x9b }, 0, 12, 205 },
        {  0, 0x80, { 0x69, 0x37, 0x9b }, 0, 13, 150 },
    },
    {
        {  1, 0x20, { 0xcd, 0xff, 0xff }, 0,  6, 280 },
        {  1, 0x40, { 0x9b, 0x9b, 0x9b }, 0,  7, 200 },
        {  1, 0x40, { 0x9b, 0x69, 0xff }, 0,  5, 200 },
        {  1, 0x80, { 0x69, 0x69, 0x9b }, 0,  4, 170 },
    },
    {
        {  2, 0x12, { 0xcd, 0xff, 0xff }, 0,  0, 265 },
        {  2, 0x50, { 0x69, 0x9b, 0xcd }, 0,  1, 215 },
        {  2, 0x90, { 0x37, 0x37, 0xcd }, 0,  2, 130 },
        {  2, 0x90, { 0x69, 0x69, 0xcd }, 0,  3, 130 },
    },
    {
        {  3, 0x32, { 0xcd, 0xff, 0xcd }, 0,  9, 280 },
        {  3, 0x40, { 0x9b, 0xff, 0xff }, 0, 10, 230 },
        {  3, 0x40, { 0x9b, 0x9b, 0xff }, 0,  8, 200 },
        {  3, 0x80, { 0x69, 0x69, 0xcd }, 0, 11, 175 },
    },
    {
        {  4, 0x10, { 0xcd, 0xff, 0x69 }, 0, 24, 340 },
        {  4, 0x10, { 0xcd, 0xff, 0x69 }, 0, 25, 340 },
        {  4, 0x10, { 0xff, 0xff, 0xff }, 0, 24, 280 },
        {  4, 0x10, { 0xff, 0xff, 0xff }, 0, 24, 280 },
    },
    {
        {  5, 0x10, { 0xcd, 0xcd, 0x69 }, 0, 31, 289 },
        {  5, 0x10, { 0xff, 0xff, 0x9b }, 0, 30, 335 },
        {  5, 0x10, { 0xff, 0xff, 0x9b }, 0, 29, 335 },
        {  5, 0x10, { 0xff, 0xff, 0x37 }, 0, 32, 441 },
    },
    {
        {  6, 0x12, { 0xcd, 0xcd, 0xff }, 0, 22, 280 },
        {  6, 0x30, { 0x9b, 0xcd, 0xcd }, 0, 20, 255 },
        {  6, 0x20, { 0xcd, 0xcd, 0xff }, 0, 21, 245 },
        {  6, 0x50, { 0x69, 0x9b, 0x9b }, 0, 23, 240 },
    },
    {
        {  7, 0x32, { 0x9b, 0xff, 0xff }, 0, 18, 280 },
        {  7, 0x32, { 0x9b, 0x9b, 0xcd }, 0, 16, 280 },
        {  7, 0x32, { 0x9b, 0xff, 0xff }, 0, 19, 280 },
        {  7, 0x32, { 0x9b, 0x9b, 0xff }, 0, 17, 280 },
    },
    {
        { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 28, 223 },
        { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 27, 456 },
        { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 26, 400 },
        { 10, 0x10, { 0xff, 0xff, 0xff }, 0, 27, 455 },
    },
    {
        {  9, 0x10, { 0xff, 0xff, 0x9b }, 0, 33, 355 },
        {  9, 0x10, { 0xff, 0xff, 0xcd }, 0, 34, 345 },
        {  9, 0x10, { 0xff, 0xff, 0xcd }, 0, 35, 340 },
        {  9, 0x10, { 0xff, 0xff, 0xff }, 0, 35, 280 },
    },
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_arcade_car_spec_stats_base\ng_gtos_arcade_car_spec_stats_base = g_gtos_arcade_car_spec_table + 4\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_04\ng_gtos_car_spec_sprite_idx_04 = g_gtos_arcade_car_spec_table + 40\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_06\ng_gtos_car_spec_sprite_idx_06 = g_gtos_arcade_car_spec_table + 60\n"
);
#endif

#include "menu_list.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
typedef struct {
    char pad[9];
    unsigned char badge_flags;
} ArcadeCarBadgeEntry;
extern ArcadeCarBadgeEntry k_gtos_arcade_car_badge_base[][4];
#endif
extern signed char g_gtos_menu_cmd_maker_p1[];
extern signed char g_gtos_car_sel_step_p1[];
void draw_car_badge(int, int, int, int, int);
void draw_car_specs(int, int, int, int, int, int, int, int, int);
void draw_car_stat_bars(int ot, int stats_buf, int x, int y, int brightness, int index);

void draw_machine_card_overlay(int ot, struct Info *info, int stats_buf, int player, int show_badge, int badge_x, int badge_y, int spec_x, int spec_y, int small, int label_x, int label_y, int bars_x, int bars_y)
{
    int v;

    v = info->prev_alpha >> 1;
    if (info->previous >= 0) {
        if (show_badge != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_car_badge(g_gtos_arcade_car_spec_table[g_gtos_menu_cmd_maker_p1[player]][info->previous].flags & 0xf, ot, info->prev_x + badge_x, badge_y, v);
#else
            draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[player]][info->previous].badge_flags & 0xf, ot, info->prev_x + badge_x, badge_y, v);
#endif
        }
        if (g_gtos_car_sel_step_p1[player] == 1) {
            draw_car_specs(ot, g_gtos_menu_cmd_maker_p1[player], info->previous, info->prev_x + spec_x, spec_y, info->prev_x + label_x, label_y, v, small);
            draw_car_stat_bars(ot, stats_buf, info->prev_x + bars_x, bars_y, info->prev_alpha, info->previous);
        }
    }
    v = info->alpha >> 1;
    if (show_badge != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_car_badge(g_gtos_arcade_car_spec_table[g_gtos_menu_cmd_maker_p1[player]][info->current].flags & 0xf, ot, info->x + badge_x, badge_y, v);
#else
        draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[player]][info->current].badge_flags & 0xf, ot, info->x + badge_x, badge_y, v);
#endif
    }
    if (g_gtos_car_sel_step_p1[player] == 1) {
        draw_car_specs(ot, g_gtos_menu_cmd_maker_p1[player], info->current, info->x + spec_x, spec_y, info->x + label_x, label_y, v, small);
        draw_car_stat_bars(ot, stats_buf, info->x + bars_x, bars_y, info->alpha, info->current);
    }
}

#include "gtos_internal.h"

int machine_default_color(int color_count, int color_idx, int from_start)
{
    int t = color_idx;
    if (from_start != 0) {
        if (color_idx >= color_count) {
            color_idx = color_count - 1;
        }
    } else {
        color_idx = color_count;
        t++;
        color_idx -= t;
        if (color_idx < 0) {
            color_idx = 0;
        }
    }
    return color_idx;
}

/* Course preview picture: unpacks a TIM from the arcade archive into one of two VRAM slots. */
#include "gtos_internal.h"

#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif

void course_load_preview_tim(int entry)
{
    int tim;
    int arc;
    int slot;

#if defined(VERSION_US)
    tim = (int)g_gtos_us_shared_scratch_buf;
#elif defined(VERSION_EU)
    tim = (int)g_gtos_eu_shared_scratch_buf;
#else
    tim = (int)g_gtos_jp_shared_scratch_buf;
#endif
    arc = g_gtos_arcade_file_archive;
    slot = entry & 1;
    arc_unpack_entry(arc, entry, tim, 0);
    load_tim(tim, slot * 16 + 0x380 | 0x1f70000, -1, (slot * 80 + 0x100) << 16 | 0x280, -1, 1);
}

#include "gtos_internal.h"

void carcade_queue_player_load(int bank)
{
    int maker;

    maker = *(char *)((int)g_gtos_menu_cmd_maker_p1 + bank);
    *(char *)((int)&g_gtos_carcade_bank_status + bank) = 1;
    carcade_prepare_maker_slots(maker, bank);
}

extern int g_gtos_carcade_stream_owner;
extern char g_gtos_carcade_bank_status[];
extern signed char g_gtos_menu_cmd_maker_p1[];
int carcade_begin_read(void);
int carcade_read_maker_step(int maker, int player);

int carcade_poll_player_load(int player)
{
    char *p = &g_gtos_carcade_bank_status[player];

    if (*p == 1) {
        char *q = (char *)&g_gtos_carcade_stream_owner;
        if (*q == player + 1) {
            if (carcade_read_maker_step(g_gtos_menu_cmd_maker_p1[player], player) == 1) {
                *q = 0;
                *p = 2;
                return 1;
            }
        } else if (*q == 0) {
            *q = player + 1;
            carcade_begin_read();
        }
    }
    return 0;
}

void carcade_abort_read(void);

void carcade_cancel_player_load(int player)
{
    int owner_ptr;
    int v2;

    owner_ptr = (int)(char *)&g_gtos_carcade_stream_owner;
    v2 = *(char *)owner_ptr;
    if (v2 == player + 1) {
        carcade_abort_read();
        *(char *)owner_ptr = 0;
    }
    *(char *)((int)&g_gtos_carcade_bank_status + player) = 0;
}

void carcade_cancel_all_loads(void)
{
    carcade_abort_read();
    *(char *)&g_gtos_carcade_stream_owner = 0;
}

#include <sys/types.h>
#include <stdio.h>
#include "gt_screen_descriptor.h"
#include "texture_sprite.h"
#include "menu_list.h"
#include "carcade.h"
#include "screen_rect.h"
#include "gtos_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
extern TextureSprite g_gtos_arcade_maker_logo_sprites[];
extern TextureSprite g_gtos_arcade_mode_banner_sprs[];
int arcade_top_update(void);
int arcade_top_draw(int ot, int x, int y, int state, int brightness);
int arcade_top_enter(void);
int arcade_top_return(void);
int arcade_level_update(void);
int arcade_level_draw(int ot, int x, int y, int state, int brightness);
int arcade_level_enter(void);
int arcade_level_return(void);
int maker_select_update(void);
int maker_select_draw(int ot, int x, int y, int state, int brightness);
#define FN_ARC_MFR_DRAW maker_select_draw
int battle_2p_enter(void);
int maker_select_enter(void);
int menu_screen_noop(void);
int machine_select_update(void);
int machine_select_draw(int ot, int x, int y, int unused, int alpha);
int machine_select_enter(void);
int machine_select_return(void);
int course_select_update(void);
int course_select_draw(int ot, int x, int y, int fb_y, int fade);
int course_select_enter(void);
int battle_2p_update(void);
int battle_2p_select_draw(int ot, int x, int y, int fb_y, int fade);
int battle_2p_return(void);

static struct ArcadeSimpleMenuItem s_quick_arcade_menu_items[6] = {
    { 0, g_gtos_loc_strings_buf + 0x0667 },
    { 0, g_gtos_loc_strings_buf + 0x0678 },
    { 0, g_gtos_loc_strings_buf + 0x0689 },
    { 0, g_gtos_loc_strings_buf + 0x1bc5 },
    { 0, g_gtos_loc_strings_buf + 0x115c },
    { 0, g_gtos_loc_strings_buf + 0x1149 },
};
static struct MenuHdr s_quick_arcade_menu_hdr = { 0x04060006, s_quick_arcade_menu_items, 0x01041600, 0 };
static struct ArcadeSimpleMenuItem s_maker_scroll_menu_items[10] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[0] },
    { 2, &g_gtos_arcade_maker_logo_sprites[1] },
    { 2, &g_gtos_arcade_maker_logo_sprites[2] },
    { 2, &g_gtos_arcade_maker_logo_sprites[3] },
    { 2, &g_gtos_arcade_maker_logo_sprites[4] },
    { 2, &g_gtos_arcade_maker_logo_sprites[5] },
    { 2, &g_gtos_arcade_maker_logo_sprites[6] },
    { 2, &g_gtos_arcade_maker_logo_sprites[7] },
    { 2, &g_gtos_arcade_maker_logo_sprites[10] },
    { 2, &g_gtos_arcade_maker_logo_sprites[9] },
};
static struct MenuHdr s_maker_scroll_menu_hdr = { 0x7f06000a, s_maker_scroll_menu_items, 0x00021600, 0 };
static struct ArcadeSimpleMenuItem s_arcade_difficulty_menu_items[3] = {
    { 2, &g_gtos_arcade_mode_banner_sprs[0] },
    { 2, &g_gtos_arcade_mode_banner_sprs[1] },
    { 2, &g_gtos_arcade_mode_banner_sprs[2] },
};
static struct MenuHdr s_arcade_difficulty_menu_hdr = { 0x08030003, s_arcade_difficulty_menu_items, 0x00081900, 0 };
unsigned char g_gtos_course_movie_ids_normal_west[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
char *g_gtos_course_title_ptrs_normal[8] = {
    g_gtos_loc_strings_buf + 0x19c0, g_gtos_loc_strings_buf + 0x19c9, g_gtos_loc_strings_buf + 0x19d2, g_gtos_loc_strings_buf + 0x19db,
    g_gtos_loc_strings_buf + 0x19e4, g_gtos_loc_strings_buf + 0x19ed, g_gtos_loc_strings_buf + 0x19f6, g_gtos_loc_strings_buf + 0x19ff,
};
static struct ArcadeDualMenuItem s_course_list_normal_items[8] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], g_gtos_loc_strings_buf + 0x1d0f },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], g_gtos_loc_strings_buf + 0x1d2b },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], g_gtos_loc_strings_buf + 0x1c6e },
    { 2, &g_gtos_arcade_maker_logo_sprites[16], g_gtos_loc_strings_buf + 0x1cd7 },
    { 2, &g_gtos_arcade_maker_logo_sprites[17], g_gtos_loc_strings_buf + 0x1c9e },
    { 2, &g_gtos_arcade_maker_logo_sprites[18], g_gtos_loc_strings_buf + 0x1d1f },
    { 2, &g_gtos_arcade_maker_logo_sprites[19], g_gtos_loc_strings_buf + 0x1cc1 },
    { 2, &g_gtos_arcade_maker_logo_sprites[20], g_gtos_loc_strings_buf + 0x1c61 },
};
static struct ListHdr s_course_list_normal_hdr = { 0x01000008, 0x00000010, s_course_list_normal_items, 0 };
unsigned char g_gtos_course_movie_ids_hifi_west[4] = { 3, 6, 8, 0 };
char *g_gtos_course_title_ptrs_hifi[3] = {
    g_gtos_loc_strings_buf + 0x1a08, g_gtos_loc_strings_buf + 0x1a11, g_gtos_loc_strings_buf + 0x1a1a,
};
static struct ArcadeDualMenuItem s_course_list_hifi_items[3] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], g_gtos_loc_strings_buf + 0x1cd7 },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], g_gtos_loc_strings_buf + 0x1cc1 },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], g_gtos_loc_strings_buf + 0x1caa },
};
static struct ListHdr s_course_list_hifi_hdr = { 0x01000003, 0x00000010, s_course_list_hifi_items, 0 };
static struct ArcadeSimpleMenuItem s_two_player_maker_items[10] = {
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[0] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[1] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[2] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[3] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[4] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[5] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[6] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[7] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[10] },
    { 0x00006003, &g_gtos_arcade_maker_logo_sprites[9] },
};
static struct MenuHdr s_two_player_maker_menu_p1 = { 0x7f03000a, s_two_player_maker_items, 0x00011200, 0 };
static struct MenuHdr s_two_player_maker_menu_p2 = { 0x7f03000a, s_two_player_maker_items, 0x00011200, 0 };
int g_gtos_carcade_stream_busy = 0;
signed char k_gtos_arcade_car_slot_map[10][4] = {
    { 2, 3, 0, 1 }, { 2, 3, 1, 0 }, { 0, 1, 2, 3 }, { 2, 0, 1, 3 }, { 0, 1, 0, 0 },
    { 1, 2, 3, 0 }, { 3, 0, 1, 2 }, { 0, 3, 1, 2 }, { 0, 1, 2, 0 }, { 0, 1, 2, 0 },
};
signed char k_gtos_carcade_maker_base_entries[12] = {
    0x30, 0x18, 0x00, 0x28, 0x20, 0x08, 0x40, 0x38, 0x10, 0x48, 0x00, 0x00,
};
static TextureSprite s_arcade_preview_tpage_sprites[2] = {
    { 0x16, 0, 0x7ff80000, 255, 255, (255 << 16) | 255 },
    { 0x18, 0, 0x7ff80000, 255, 255, (255 << 16) | 255 },
};
unsigned short g_gtos_course_movie_vram_xy_west[4] = { 0x01c0, 0x0000, 0x01c0, 0x0080 };
int g_gtos_carcade_stream_owner = 0;
unsigned char k_gtos_arcade_mode_palette_ids[8] = { 12, 13, 14, 15, 16, 17, 24, 0 };
static void *s_quick_arcade_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b40, (void *)arcade_top_update, (void *)arcade_top_draw,
    (void *)arcade_top_enter, (void *)arcade_top_return, (void *)8,
};
static void *s_arcade_difficulty_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b40, (void *)arcade_level_update, (void *)arcade_level_draw,
    (void *)arcade_level_enter, (void *)arcade_level_return, (void *)12,
};
static void *s_maker_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b50, (void *)maker_select_update, (void *)FN_ARC_MFR_DRAW,
    (void *)maker_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_machine_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b60, (void *)machine_select_update, (void *)machine_select_draw,
    (void *)machine_select_enter, (void *)machine_select_return, (void *)0,
};
static void *s_course_select_screen_desc[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1b72, (void *)course_select_update, (void *)course_select_draw,
    (void *)course_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_two_player_machine_screen_desc[7] = {
    (void *)0x300, g_gtos_loc_strings_buf + 0x1b60, (void *)battle_2p_update, (void *)battle_2p_select_draw,
    (void *)battle_2p_enter, (void *)battle_2p_return, (void *)0,
};
asm("\t.globl\tg_gtos_quick_arcade_menu\n"
    "g_gtos_quick_arcade_menu = s_quick_arcade_menu_hdr\n"
    "\t.globl\tg_gtos_maker_menu_item_01_us\n"
    "g_gtos_maker_menu_item_01_us = s_maker_scroll_menu_items + 8\n"
    "\t.globl\tg_gtos_maker_scroll_menu_us\n"
    "g_gtos_maker_scroll_menu_us = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_maker_scroll_menu_jp\n"
    "g_gtos_maker_scroll_menu_jp = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_arcade_difficulty_menu\n"
    "g_gtos_arcade_difficulty_menu = s_arcade_difficulty_menu_hdr\n"
    "\t.globl\tg_gtos_course_movie_ids_normal_west\n"
    "g_gtos_course_movie_ids_normal_west = g_gtos_course_movie_ids_normal_west\n"
    "\t.globl\tg_gtos_course_unlock_flags_west\n"
    "g_gtos_course_unlock_flags_west = s_course_list_normal_items + 48\n"
    "\t.globl\tg_gtos_course_list_normal_west\n"
    "g_gtos_course_list_normal_west = s_course_list_normal_hdr\n"
    "\t.globl\tg_gtos_course_list_normal_west\n"
    "g_gtos_course_list_normal_west = s_course_list_normal_hdr\n"
    "\t.globl\tg_gtos_course_movie_ids_hifi_west\n"
    "g_gtos_course_movie_ids_hifi_west = g_gtos_course_movie_ids_hifi_west\n"
    "\t.globl\tg_gtos_course_list_hifi_west\n"
    "g_gtos_course_list_hifi_west = s_course_list_hifi_hdr\n"
    "\t.globl\tg_gtos_course_list_hifi_west\n"
    "g_gtos_course_list_hifi_west = s_course_list_hifi_hdr\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1_us\n"
    "g_gtos_2p_maker_menu_p1_us = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1\n"
    "g_gtos_2p_maker_menu_p1 = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2_us\n"
    "g_gtos_2p_maker_menu_p2_us = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2\n"
    "g_gtos_2p_maker_menu_p2 = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_quick_arcade_screen\n"
    "g_gtos_quick_arcade_screen = s_quick_arcade_screen_desc\n"
    "\t.globl\tg_gtos_arcade_difficulty_screen\n"
    "g_gtos_arcade_difficulty_screen = s_arcade_difficulty_screen_desc\n"
    "\t.globl\tg_gtos_maker_select_screen\n"
    "g_gtos_maker_select_screen = s_maker_select_screen_desc\n"
    "\t.globl\tg_gtos_machine_select_screen\n"
    "g_gtos_machine_select_screen = s_machine_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_screen\n"
    "g_gtos_course_select_screen = s_course_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_theme_color\n"
    "g_gtos_course_select_theme_color = s_course_select_screen_desc + 24\n"
    "\t.globl\tg_gtos_2p_machine_select_screen\n"
    "g_gtos_2p_machine_select_screen = s_two_player_machine_screen_desc\n"
    "\t.globl\tg_gtos_maker_scroll_menu_eu\n"
    "g_gtos_maker_scroll_menu_eu = s_maker_scroll_menu_hdr\n"
    "\t.globl\tg_gtos_2p_maker_menu_p1_us\n"
    "g_gtos_2p_maker_menu_p1_us = s_two_player_maker_menu_p1\n"
    "\t.globl\tg_gtos_2p_maker_menu_p2_us\n"
    "g_gtos_2p_maker_menu_p2_us = s_two_player_maker_menu_p2\n"
    "\t.globl\tg_gtos_course_movie_vram_xy_jp\n"
    "g_gtos_course_movie_vram_xy_jp = g_gtos_course_movie_vram_xy_west\n");
#else
extern char g_gtos_strings_jp[];
int arcade_top_update(void);
int arcade_top_draw(int ot, int x, int y, int state, int brightness);
int arcade_top_enter(void);
int arcade_top_return(void);
int arcade_level_update(void);
int arcade_level_draw(int ot, int x, int y, int state, int brightness);
int arcade_level_enter(void);
int arcade_level_return(void);
int maker_select_update(void);
int maker_select_draw(int ot, int x, int y, int state, int brightness);
int maker_select_enter(void);
int menu_screen_noop(void);
int machine_select_update(void);
int machine_select_draw(int ot, int x, int y, int unused, int alpha);
int machine_select_enter(void);
int machine_select_return(void);
int course_select_update(void);
int course_select_draw(int ot, int x, int y, int fb_y, int fade);
int course_select_enter(void);
int battle_2p_update(void);
int battle_2p_draw(int ot, int x, int y, int state, int fade);
int battle_2p_enter(void);
int battle_2p_return(void);

int g_gtos_carcade_stream_owner = 0;
unsigned char k_gtos_arcade_mode_palette_ids[8] = { 12, 13, 14, 15, 16, 17, 24, 0 };
static void *s_quick_arcade_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1380, (void *)arcade_top_update, (void *)arcade_top_draw,
    (void *)arcade_top_enter, (void *)arcade_top_return, (void *)8,
};
static void *s_arcade_difficulty_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1380, (void *)arcade_level_update, (void *)arcade_level_draw,
    (void *)arcade_level_enter, (void *)arcade_level_return, (void *)12,
};
static void *s_maker_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1390, (void *)maker_select_update, (void *)maker_select_draw,
    (void *)maker_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_machine_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x13a0, (void *)machine_select_update, (void *)machine_select_draw,
    (void *)machine_select_enter, (void *)machine_select_return, (void *)0,
};
static void *s_course_select_screen_desc[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x13b4, (void *)course_select_update, (void *)course_select_draw,
    (void *)course_select_enter, (void *)menu_screen_noop, (void *)0,
};
static void *s_two_player_machine_screen_desc[7] = {
    (void *)0x300, g_gtos_strings_jp + 0x13a0, (void *)battle_2p_update, (void *)battle_2p_draw,
    (void *)battle_2p_enter, (void *)battle_2p_return, (void *)0,
};
asm(
    "\t.globl\tg_gtos_quick_arcade_screen\ng_gtos_quick_arcade_screen = s_quick_arcade_screen_desc\n"
    "\t.globl\tg_gtos_arcade_difficulty_screen\ng_gtos_arcade_difficulty_screen = s_arcade_difficulty_screen_desc\n"
    "\t.globl\tg_gtos_maker_select_screen\ng_gtos_maker_select_screen = s_maker_select_screen_desc\n"
    "\t.globl\tg_gtos_machine_select_screen\ng_gtos_machine_select_screen = s_machine_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_screen\ng_gtos_course_select_screen = s_course_select_screen_desc\n"
    "\t.globl\tg_gtos_course_select_theme_color\ng_gtos_course_select_theme_color = s_course_select_screen_desc + 24\n"
    "\t.globl\tg_gtos_2p_machine_select_screen\ng_gtos_2p_machine_select_screen = s_two_player_machine_screen_desc\n"
);
#endif

/* Writes the mode's banner palette index (one byte at GTScreenDescriptor.banner_palette,
 * offset +24) into the maker, machine, and course select screen descriptors. */
void arcade_set_screen_colors(int idx)
{
    unsigned char palette_id;

    palette_id = k_gtos_arcade_mode_palette_ids[idx];
    ((struct GTScreenDescriptor *)s_maker_select_screen_desc)->banner_palette = palette_id;
    ((struct GTScreenDescriptor *)s_machine_select_screen_desc)->banner_palette = palette_id;
    ((struct GTScreenDescriptor *)s_course_select_screen_desc)->banner_palette = palette_id;
}

int menu_palette_color(int index, int level);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_color_swatch(int ot, int x, int y, int palette_idx, int shade)
{
    PackedScreenRect r;
    PackedScreenRect *rp = &r;
    r = packed_screen_rect_make(x + 1, y + 1, x + 12, y + 12);
    draw_rect_poly(ot, rp, menu_palette_color(palette_idx, shade));
    r = packed_screen_rect_make(x, y, x + 13, y + 13);
    draw_rect_poly(ot, rp, 0);
}

#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"

void arcade_xa_start(void)
{
    int track;

    *(char *)&g_gtos_arcade_xa_active = 1;
    track = music_track_from_id(0x17);
    xa_set_track(track, 1);
    printf((int)"set xa\n");
}

void arcade_xa_stop(void)
{
    *(char *)&g_gtos_arcade_xa_active = 0;
    cd_pause(0);
    printf((int)"stop xa\n");
}

void arcade_xa_poll(void)
{
    int active;

    active = *(char *)&g_gtos_arcade_xa_active;
    if (active == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
            printf((int)"restart xa\n");
        }
    }
}
