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
extern ArcadeCarSpec g_gtos_arcade_car_spec_table[40];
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

ArcadeCarSpec g_gtos_arcade_car_spec_table[40] = {
    {  0, 0x30, { 0xcd, 0xff, 0xff }, 0, 15, 280 },
    {  0, 0x10, { 0xcd, 0xcd, 0x9b }, 0, 14, 280 },
    {  0, 0x50, { 0x9b, 0x9b, 0x9b }, 0, 12, 205 },
    {  0, 0x80, { 0x69, 0x37, 0x9b }, 0, 13, 150 },
    {  1, 0x20, { 0xcd, 0xff, 0xff }, 0,  6, 280 },
    {  1, 0x40, { 0x9b, 0x9b, 0x9b }, 0,  7, 200 },
    {  1, 0x40, { 0x9b, 0x69, 0xff }, 0,  5, 200 },
    {  1, 0x80, { 0x69, 0x69, 0x9b }, 0,  4, 170 },
    {  2, 0x12, { 0xcd, 0xff, 0xff }, 0,  0, 265 },
    {  2, 0x50, { 0x69, 0x9b, 0xcd }, 0,  1, 215 },
    {  2, 0x90, { 0x37, 0x37, 0xcd }, 0,  2, 130 },
    {  2, 0x90, { 0x69, 0x69, 0xcd }, 0,  3, 130 },
    {  3, 0x32, { 0xcd, 0xff, 0xcd }, 0,  9, 280 },
    {  3, 0x40, { 0x9b, 0xff, 0xff }, 0, 10, 230 },
    {  3, 0x40, { 0x9b, 0x9b, 0xff }, 0,  8, 200 },
    {  3, 0x80, { 0x69, 0x69, 0xcd }, 0, 11, 175 },
    {  4, 0x10, { 0xcd, 0xff, 0x69 }, 0, 24, 340 },
    {  4, 0x10, { 0xcd, 0xff, 0x69 }, 0, 25, 340 },
    {  4, 0x10, { 0xff, 0xff, 0xff }, 0, 24, 280 },
    {  4, 0x10, { 0xff, 0xff, 0xff }, 0, 24, 280 },
    {  5, 0x10, { 0xcd, 0xcd, 0x69 }, 0, 31, 289 },
    {  5, 0x10, { 0xff, 0xff, 0x9b }, 0, 30, 335 },
    {  5, 0x10, { 0xff, 0xff, 0x9b }, 0, 29, 335 },
    {  5, 0x10, { 0xff, 0xff, 0x37 }, 0, 32, 441 },
    {  6, 0x12, { 0xcd, 0xcd, 0xff }, 0, 22, 280 },
    {  6, 0x30, { 0x9b, 0xcd, 0xcd }, 0, 20, 255 },
    {  6, 0x20, { 0xcd, 0xcd, 0xff }, 0, 21, 245 },
    {  6, 0x50, { 0x69, 0x9b, 0x9b }, 0, 23, 240 },
    {  7, 0x32, { 0x9b, 0xff, 0xff }, 0, 18, 280 },
    {  7, 0x32, { 0x9b, 0x9b, 0xcd }, 0, 16, 280 },
    {  7, 0x32, { 0x9b, 0xff, 0xff }, 0, 19, 280 },
    {  7, 0x32, { 0x9b, 0x9b, 0xff }, 0, 17, 280 },
    { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 28, 223 },
    { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 27, 456 },
    { 10, 0x10, { 0xff, 0xff, 0xcd }, 0, 26, 400 },
    { 10, 0x10, { 0xff, 0xff, 0xff }, 0, 27, 455 },
    {  9, 0x10, { 0xff, 0xff, 0x9b }, 0, 33, 355 },
    {  9, 0x10, { 0xff, 0xff, 0xcd }, 0, 34, 345 },
    {  9, 0x10, { 0xff, 0xff, 0xcd }, 0, 35, 340 },
    {  9, 0x10, { 0xff, 0xff, 0xff }, 0, 35, 280 },
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tk_gtos_arcade_car_badge_base\nk_gtos_arcade_car_badge_base = k_gtos_arcade_maker_car_counts + 4\n"
    "\t.globl\tg_gtos_arcade_car_spec_stats_base\ng_gtos_arcade_car_spec_stats_base = g_gtos_arcade_car_spec_table + 4\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_04\ng_gtos_car_spec_sprite_idx_04 = g_gtos_arcade_car_spec_table + 40\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_06\ng_gtos_car_spec_sprite_idx_06 = g_gtos_arcade_car_spec_table + 60\n"
);
#endif

#include "menu_list.h"
typedef struct {
    char pad[9];
    unsigned char badge_flags;
} ArcadeCarBadgeEntry;
extern ArcadeCarBadgeEntry k_gtos_arcade_car_badge_base[][4];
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
            draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[player]][info->previous].badge_flags & 0xf, ot, info->prev_x + badge_x, badge_y, v);
        }
        if (g_gtos_car_sel_step_p1[player] == 1) {
            draw_car_specs(ot, g_gtos_menu_cmd_maker_p1[player], info->previous, info->prev_x + spec_x, spec_y, info->prev_x + label_x, label_y, v, small);
            draw_car_stat_bars(ot, stats_buf, info->prev_x + bars_x, bars_y, info->prev_alpha, info->previous);
        }
    }
    v = info->alpha >> 1;
    if (show_badge != 0) {
        draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[player]][info->current].badge_flags & 0xf, ot, info->x + badge_x, badge_y, v);
    }
    if (g_gtos_car_sel_step_p1[player] == 1) {
        draw_car_specs(ot, g_gtos_menu_cmd_maker_p1[player], info->current, info->x + spec_x, spec_y, info->x + label_x, label_y, v, small);
        draw_car_stat_bars(ot, stats_buf, info->x + bars_x, bars_y, info->alpha, info->current);
    }
}
