/* Arcade menu and course tables, car specifications, and track-length strings. */

#include "menu_list.h"
#include "scroll_menu.h"
#include "texture_sprite.h"
#include "carcade.h"
#define GTOS_DEFINE_CAR_SPEC_TABLE
#include "car_spec.h"
#include "gtos_internal.h"

extern TextureSprite g_gtos_arcade_mode_banner_sprs[];
extern char k_gtos_str_single_race_jp[12];
extern char k_gtos_str_time_attack_jp[12];
extern char k_gtos_jp_arcade_goodies_label[8];
extern char k_gtos_jp_course_grand_valley[16];
extern char k_gtos_jp_course_grand_valley_east[48];
extern char k_gtos_jp_course_autumn_ring[12];
extern char k_gtos_jp_course_ss_route_11[24];
extern char k_gtos_jp_course_ss_route_5[24];
extern char k_gtos_jp_course_clubman_route_5[64];
extern char k_gtos_jp_course_high_speed_ring[16];
extern char k_gtos_jp_course_deep_forest[12];
extern char k_gtos_jp_course_trial_mountain[16];

static const char k_gtos_arcade_track_len_grand_valley[8] = "4.960km";
static const char k_gtos_arcade_track_len_ss_route_5[8] = "3.776km";
static const char k_gtos_arcade_track_len_deep_forest[8] = "3.580km";
static const char k_gtos_arcade_track_len_autumn_ring[8] = "2.950km";
static const char k_gtos_arcade_track_len_clubman_route_5[8] = "2.466km";
static const char k_gtos_arcade_track_len_grand_valley_east[8] = "3.025km";
static const char k_gtos_arcade_track_len_trial_mountain[8] = "3.979km";
static const char k_gtos_arcade_track_len_high_speed_ring[8] = "3.100km";
static const char k_gtos_arcade_track_len_ss_route_11[8] = "4.894km";

int g_gtos_carcade_stream_busy = 0;

signed char k_gtos_arcade_car_slot_map[10][4] = {
    { 0, 3, 1, 2 }, { 2, 0, 1, 3 }, { 2, 3, 0, 1 }, { 2, 3, 1, 0 },
    { 0, 1, 3, 2 }, { 1, 2, 0, 3 }, { 0, 1, 0, 0 }, { 0, 1, 2, 0 },
    { 0, 1, 2, 0 }, { 0, 1, 2, 0 },
};

signed char k_gtos_carcade_maker_base_entries[12] = {
    0x38, 0x40, 0x30, 0x18, 0x00, 0x28, 0x20, 0x08, 0x10, 0x48, 0x00, 0x00,
};

static TextureSprite s_arcade_preview_tpage_sprites[2] = {
    { 0x16, 0x7ff80000u, 255, 255, (255 << 16) | 255 },
    { 0x18, 0x7ff80000u, 255, 255, (255 << 16) | 255 },
};

TextureSprite g_gtos_arcade_maker_logo_sprites[21] = {
    { 0x1f, 0x7c3c0000u, 168, 24, (24 << 16) | 168 },
    { 0x1f, 0x7c3d1800u, 136, 24, (24 << 16) | 136 },
    { 0x1f, 0x7c3e1888u, 120, 24, (24 << 16) | 120 },
    { 0x1f, 0x7c3f3000u, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0x7c7c4800u, 112, 24, (24 << 16) | 112 },
    { 0x1f, 0x7c7d6000u, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0x7c7e7800u, 232, 24, (24 << 16) | 232 },
    { 0x1f, 0x7c7f9000u, 216, 24, (24 << 16) | 216 },
    { 0x1f, 0x7cbc4870u, 144, 24, (24 << 16) | 144 },
    { 0x1f, 0x7cbd30a0u, 92, 24, (24 << 16) | 92 },
    { 0x1f, 0x7cbe60a0u, 96, 24, (24 << 16) | 96 },
    { 0x1f, 0x7cbfa800u, 96, 24, (24 << 16) | 96 },
    { 0x1f, 0x7cfca860u, 144, 24, (24 << 16) | 144 },
    { 0x1f, 0x7cfd00a8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7cfe00b8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7cff00c8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7d3c00d8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7d3d00e8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7d3e78e8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7d3f88e8u, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0x7d7c90d8u, 16, 16, (16 << 16) | 16 },
};

TextureSprite g_gtos_arcade_car_badge_sprites[3] = {
    { 0x1f, 0x7d7dc000u, 88, 16, (16 << 16) | 88 },
    { 0x1f, 0x7d7ec058u, 40, 24, (24 << 16) | 40 },
    { 0x1f, 0x7d7fc080u, 40, 24, (24 << 16) | 40 },
};

TextureSprite g_gtos_arcade_drivetrain_sprites[4] = {
    { 0x1f, 0x7dbcc0a8u, 48, 16, (16 << 16) | 48 },
    { 0x1f, 0x7dbdd000u, 48, 16, (16 << 16) | 48 },
    { 0x1f, 0x7dbed0a8u, 48, 16, (16 << 16) | 48 },
    { 0x1f, 0x7dbfd830u, 48, 16, (16 << 16) | 48 },
};

unsigned char k_gtos_arcade_maker_car_counts[12] = {
    4, 4, 4, 4, 4, 4, 2, 3, 3, 3, 0, 0,
};

ArcadeCarSpec g_gtos_arcade_car_spec_table[10][4] = {
    {
        {  0, 0x32, { 0x9b, 0xff, 0xff }, 18, 280 },
        {  0, 0x32, { 0x9b, 0x9b, 0xcd }, 16, 280 },
        {  0, 0x32, { 0x9b, 0xff, 0xff }, 19, 280 },
        {  0, 0x32, { 0x9b, 0x9b, 0xff }, 17, 280 },
    },
    {
        {  1, 0x12, { 0xcd, 0xcd, 0xff }, 22, 280 },
        {  1, 0x30, { 0x9b, 0xcd, 0xcd }, 20, 255 },
        {  1, 0x20, { 0xcd, 0xcd, 0xff }, 21, 245 },
        {  1, 0x90, { 0x69, 0x37, 0x9b }, 23, 130 },
    },
    {
        {  2, 0x30, { 0xcd, 0xff, 0xff }, 15, 280 },
        {  2, 0x50, { 0x9b, 0x9b, 0x9b }, 14, 205 },
        {  2, 0x50, { 0x9b, 0x9b, 0x9b }, 12, 205 },
        {  2, 0x80, { 0x69, 0x37, 0x9b }, 13, 150 },
    },
    {
        {  3, 0x20, { 0xcd, 0xff, 0xff },  6, 280 },
        {  3, 0x40, { 0x9b, 0x9b, 0x9b },  7, 200 },
        {  3, 0x40, { 0x9b, 0x69, 0xff },  5, 200 },
        {  3, 0x80, { 0x69, 0x69, 0x9b },  4, 170 },
    },
    {
        {  4, 0x12, { 0xcd, 0xff, 0xff },  0, 265 },
        {  4, 0x50, { 0x69, 0x9b, 0xcd },  1, 215 },
        {  4, 0x90, { 0x37, 0x37, 0xcd },  3, 130 },
        {  4, 0x80, { 0x69, 0x69, 0xff },  2, 170 },
    },
    {
        {  5, 0x32, { 0xcd, 0xff, 0xcd },  9, 280 },
        {  5, 0x30, { 0x9b, 0xff, 0xff }, 10, 280 },
        {  5, 0x40, { 0x9b, 0x9b, 0xff },  8, 200 },
        {  5, 0x80, { 0x69, 0x69, 0xcd }, 11, 175 },
    },
    {
        {  6, 0x10, { 0xcd, 0xff, 0x69 }, 24, 340 },
        {  6, 0x10, { 0xcd, 0xff, 0x69 }, 25, 340 },
        {  6, 0x10, { 0xff, 0xff, 0xff }, 24, 280 },
        {  6, 0x10, { 0xff, 0xff, 0xff }, 24, 280 },
    },
    {
        {  7, 0x10, { 0xcd, 0xcd, 0x69 }, 31, 289 },
        {  7, 0x10, { 0xff, 0xff, 0x9b }, 30, 335 },
        {  7, 0x10, { 0xff, 0xff, 0x9b }, 29, 335 },
        {  7, 0x10, { 0xff, 0xff, 0xff }, 29, 280 },
    },
    {
        {  9, 0x10, { 0xff, 0xff, 0xcd }, 28, 223 },
        {  9, 0x10, { 0xff, 0xff, 0xcd }, 27, 456 },
        {  9, 0x10, { 0xff, 0xff, 0xcd }, 26, 400 },
        {  9, 0x10, { 0xff, 0xff, 0xff }, 27, 455 },
    },
    {
        { 11, 0x10, { 0xff, 0xff, 0x9b }, 32, 355 },
        { 11, 0x10, { 0xff, 0xff, 0xcd }, 33, 345 },
        { 11, 0x10, { 0xff, 0xff, 0xcd }, 34, 340 },
        { 11, 0x10, { 0xff, 0xff, 0xff }, 34, 280 },
    },
};

static struct ArcadeSimpleMenuItem g_gtos_quick_arcade_menu_items_jp[6] = {
    { 0, k_gtos_str_single_race_jp },
    { 0, k_gtos_str_time_attack_jp },
    { 0, k_gtos_str_2p_battle_jp },
    { 0, k_gtos_jp_arcade_goodies_label },
    { 0, k_gtmain_mc_load_game_label },
    { 0, k_gtmain_mc_save_game_label },
};

struct MenuHdr g_gtos_quick_arcade_menu = {
    0x04060006u, g_gtos_quick_arcade_menu_items_jp, 0x01041600u, 0,
};

static struct ArcadeSimpleMenuItem g_gtos_maker_scroll_menu_items_jp[10] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[0] },
    { 2, &g_gtos_arcade_maker_logo_sprites[1] },
    { 2, &g_gtos_arcade_maker_logo_sprites[2] },
    { 2, &g_gtos_arcade_maker_logo_sprites[3] },
    { 2, &g_gtos_arcade_maker_logo_sprites[4] },
    { 2, &g_gtos_arcade_maker_logo_sprites[5] },
    { 2, &g_gtos_arcade_maker_logo_sprites[6] },
    { 2, &g_gtos_arcade_maker_logo_sprites[7] },
    { 2, &g_gtos_arcade_maker_logo_sprites[8] },
    { 2, &g_gtos_arcade_maker_logo_sprites[11] },
};

struct MenuHdr g_gtos_maker_scroll_menu_jp = {
    0x7f06000au, g_gtos_maker_scroll_menu_items_jp, 0x00021600u, 0,
};

static struct ArcadeSimpleMenuItem g_gtos_arcade_difficulty_menu_items_jp[3] = {
    { 2, &g_gtos_arcade_mode_banner_sprs[0] },
    { 2, &g_gtos_arcade_mode_banner_sprs[1] },
    { 2, &g_gtos_arcade_mode_banner_sprs[2] },
};

struct MenuHdr g_gtos_arcade_difficulty_menu = {
    0x08030003u, g_gtos_arcade_difficulty_menu_items_jp, 0x00081900u, 0,
};

unsigned char g_gtos_course_movie_ids_normal_west[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

const char *g_gtos_course_title_ptrs_normal[8] = {
    k_gtos_arcade_track_len_high_speed_ring,
    k_gtos_arcade_track_len_trial_mountain,
    k_gtos_arcade_track_len_grand_valley_east,
    k_gtos_arcade_track_len_clubman_route_5,
    k_gtos_arcade_track_len_autumn_ring,
    k_gtos_arcade_track_len_deep_forest,
    k_gtos_arcade_track_len_ss_route_5,
    k_gtos_arcade_track_len_grand_valley,
};

static struct ArcadeDualMenuItem g_gtos_course_list_normal_items_jp[8] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], k_gtos_jp_course_high_speed_ring },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], k_gtos_jp_course_trial_mountain },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], k_gtos_jp_course_grand_valley_east },
    { 2, &g_gtos_arcade_maker_logo_sprites[16], k_gtos_jp_course_clubman_route_5 },
    { 2, &g_gtos_arcade_maker_logo_sprites[17], k_gtos_jp_course_autumn_ring },
    { 2, &g_gtos_arcade_maker_logo_sprites[18], k_gtos_jp_course_deep_forest },
    { 2, &g_gtos_arcade_maker_logo_sprites[19], k_gtos_jp_course_ss_route_5 },
    { 2, &g_gtos_arcade_maker_logo_sprites[20], k_gtos_jp_course_grand_valley },
};

struct MenuList g_gtos_course_list_normal_west = {
    8, 0, 256, 16, { 0, 0 }, (char *)g_gtos_course_list_normal_items_jp, 0, 0, 0, 0,
};

unsigned char g_gtos_course_movie_ids_hifi_west[4] = { 3, 6, 8, 0 };

const char *g_gtos_course_title_ptrs_hifi[3] = {
    k_gtos_arcade_track_len_clubman_route_5,
    k_gtos_arcade_track_len_ss_route_5,
    k_gtos_arcade_track_len_ss_route_11,
};

static struct ArcadeDualMenuItem g_gtos_course_list_hifi_items_jp[3] = {
    { 2, &g_gtos_arcade_maker_logo_sprites[13], k_gtos_jp_course_clubman_route_5 },
    { 2, &g_gtos_arcade_maker_logo_sprites[14], k_gtos_jp_course_ss_route_5 },
    { 2, &g_gtos_arcade_maker_logo_sprites[15], k_gtos_jp_course_ss_route_11 },
};

struct MenuList g_gtos_course_list_hifi_west = {
    3, 0, 256, 16, { 0, 0 }, (char *)g_gtos_course_list_hifi_items_jp, 0, 0, 0, 0,
};

static struct ScrollMenuItem g_gtos_2p_maker_menu_items_jp[10] = {
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[0] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[1] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[2] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[3] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[4] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[5] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[6] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[7] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[8] },
    { 3, 0x60, &g_gtos_arcade_maker_logo_sprites[11] },
};

struct ScrollMenu g_gtos_2p_maker_menu_p1 = {
    10, 0, 3, 127, g_gtos_2p_maker_menu_items_jp, 0, 18, 1, 0, 0, 0, 0,
};

struct ScrollMenu g_gtos_2p_maker_menu_p2 = {
    10, 0, 3, 127, g_gtos_2p_maker_menu_items_jp, 0, 18, 1, 0, 0, 0, 0,
};

unsigned short g_gtos_course_movie_vram_xy_jp[4] = { 0x01c0, 0x0000, 0x01c0, 0x0080 };

asm("\t.globl\tg_gtos_arcade_maker_logo_sprite_1\n"
    "g_gtos_arcade_maker_logo_sprite_1 = g_gtos_arcade_maker_logo_sprites + 16\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_2\n"
    "g_gtos_arcade_maker_logo_sprite_2 = g_gtos_arcade_maker_logo_sprites + 32\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_3\n"
    "g_gtos_arcade_maker_logo_sprite_3 = g_gtos_arcade_maker_logo_sprites + 48\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_4\n"
    "g_gtos_arcade_maker_logo_sprite_4 = g_gtos_arcade_maker_logo_sprites + 64\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_5\n"
    "g_gtos_arcade_maker_logo_sprite_5 = g_gtos_arcade_maker_logo_sprites + 80\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_6\n"
    "g_gtos_arcade_maker_logo_sprite_6 = g_gtos_arcade_maker_logo_sprites + 96\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_7\n"
    "g_gtos_arcade_maker_logo_sprite_7 = g_gtos_arcade_maker_logo_sprites + 112\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_8\n"
    "g_gtos_arcade_maker_logo_sprite_8 = g_gtos_arcade_maker_logo_sprites + 128\n"
    "\t.globl\tg_gtos_arcade_maker_logo_sprite_9\n"
    "g_gtos_arcade_maker_logo_sprite_9 = g_gtos_arcade_maker_logo_sprites + 176\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_1\n"
    "g_gtos_arcade_course_num_sprite_1 = g_gtos_arcade_maker_logo_sprites + 208\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_2\n"
    "g_gtos_arcade_course_num_sprite_2 = g_gtos_arcade_maker_logo_sprites + 224\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_3\n"
    "g_gtos_arcade_course_num_sprite_3 = g_gtos_arcade_maker_logo_sprites + 240\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_4\n"
    "g_gtos_arcade_course_num_sprite_4 = g_gtos_arcade_maker_logo_sprites + 256\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_5\n"
    "g_gtos_arcade_course_num_sprite_5 = g_gtos_arcade_maker_logo_sprites + 272\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_6\n"
    "g_gtos_arcade_course_num_sprite_6 = g_gtos_arcade_maker_logo_sprites + 288\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_7\n"
    "g_gtos_arcade_course_num_sprite_7 = g_gtos_arcade_maker_logo_sprites + 304\n"
    "\t.globl\tg_gtos_arcade_course_num_sprite_8\n"
    "g_gtos_arcade_course_num_sprite_8 = g_gtos_arcade_maker_logo_sprites + 320\n"
    "\t.globl\tk_gtos_arcade_car_badge_base\n"
    "k_gtos_arcade_car_badge_base = k_gtos_arcade_maker_car_counts + 4\n"
    "\t.globl\tg_gtos_arcade_car_spec_stats_base\n"
    "g_gtos_arcade_car_spec_stats_base = g_gtos_arcade_car_spec_table + 4\n"
    "\t.globl\tg_gtos_course_unlock_flags_west\n"
    "g_gtos_course_unlock_flags_west = g_gtos_course_list_normal_items_jp + 48\n");
