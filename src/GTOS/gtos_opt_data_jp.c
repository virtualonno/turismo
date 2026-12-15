/* Options menu tables, screen descriptors, and lap count strings. */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_screen_descriptor.h"
#include "texture_sprite.h"
#include "options.h"

extern int menu_screen_noop(void);
extern int root_screen_update(void);
extern int exit_screen_update(void);
extern int root_screen_draw(void);
extern int root_screen_enter(void);
extern int root_screen_return(void);
extern int exit_screen_draw(void);
extern int exit_screen_enter(void);
extern char k_gtos_jp_opt_tire_damage_label[12];
extern char k_gtos_jp_opt_laps_label[8];
extern char k_gtos_jp_opt_handicap_label[12];
extern char k_gtos_jp_opt_music_label[8];
extern char k_gtos_jp_opt_effect_label[8];
extern char k_gtos_jp_opt_vibration_label[28];
extern char k_gtos_jp_opt_none_label[8];
extern char k_gtos_jp_opt_slow_label[8];
extern char k_gtos_jp_opt_fast_label[8];
extern char k_gtos_jp_opt_off_label[4];
extern char k_gtos_jp_opt_on_label[4];
extern char k_gtos_jp_opt_low_label[4];
extern char k_gtos_jp_opt_high_label[28];

static const char k_gtos_jp_opt_laps_free[8] = "FREE";
static const char k_gtos_jp_opt_laps_30[8] = "30 LAPS";
static const char k_gtos_jp_opt_laps_20[8] = "20 LAPS";
static const char k_gtos_jp_opt_laps_15[8] = "15 LAPS";
static const char k_gtos_jp_opt_laps_10[8] = "10 LAPS";
static const char k_gtos_jp_opt_laps_7[8] = "7 LAPS";
static const char k_gtos_jp_opt_laps_5[8] = "5 LAPS";
static const char k_gtos_jp_opt_laps_3[8] = "3 LAPS";
static const char k_gtos_jp_opt_laps_2[8] = "2 LAPS";
static const char k_gtos_jp_opt_laps_1[8] = "1 LAP";

TextureSprite g_gtos_car_banner_sprites[4] = {
    { 0x1e, 0x7ff80000u, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0x7ff93000u, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0x7ffa6000u, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0x7ffb9000u, 256, 48, (48 << 16) | 256 },
};

struct GTScreenDescriptor g_gtos_root_screen = {
    0x200,
    0,
    root_screen_update,
    root_screen_draw,
    root_screen_enter,
    root_screen_return,
    0,
};

struct GTScreenDescriptor g_gtos_exit_screen = {
    0x200,
    0,
    exit_screen_update,
    exit_screen_draw,
    exit_screen_enter,
    menu_screen_noop,
    0,
};

short car_display_pitch = -96;
short car_display_wheel_bank = 0;
RECT car_display_bg_rect = { 0, 0, 320, 240 };

char *g_gtos_opt_on_off_labels[2] = {
    k_gtos_jp_opt_on_label,
    k_gtos_jp_opt_off_label,
};

char *g_gtos_opt_tire_damage_labels[3] = {
    k_gtos_jp_opt_none_label,
    k_gtos_jp_opt_slow_label,
    k_gtos_jp_opt_fast_label,
};

char *g_gtos_opt_handicap_labels[3] = {
    k_gtos_jp_opt_none_label,
    k_gtos_jp_opt_low_label,
    k_gtos_jp_opt_high_label,
};

const char *g_gtos_opt_2p_laps_labels[10] = {
    k_gtos_jp_opt_laps_1,
    k_gtos_jp_opt_laps_2,
    k_gtos_jp_opt_laps_3,
    k_gtos_jp_opt_laps_5,
    k_gtos_jp_opt_laps_7,
    k_gtos_jp_opt_laps_10,
    k_gtos_jp_opt_laps_15,
    k_gtos_jp_opt_laps_20,
    k_gtos_jp_opt_laps_30,
    k_gtos_jp_opt_laps_free,
};

unsigned char g_gtos_opt_cfg1_value_limits[8] = { 10, 3, 3, 2, 2, 2, 0, 0 };

OptionLabel g_gtos_opt_cfg1_items[6] = {
    { 1, k_gtos_jp_opt_laps_label },
    { 1, k_gtos_jp_opt_tire_damage_label },
    { 1, k_gtos_jp_opt_handicap_label },
    { 5, k_gtos_jp_opt_music_label },
    { 1, k_gtos_jp_opt_effect_label },
    { 5, k_gtos_jp_opt_vibration_label },
};
