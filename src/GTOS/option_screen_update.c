/* Option screen menus, page-carousel update, view-status editor, and choice row drawing. */
#include <menu_context.h>
#include <menu_input.h>
#include <scroll_menu.h>
#include "menu_list.h"
#include "options.h"
#include "gtos_state.h"
#include "bgm_menu_item.h"

int menu_gray_color(int gray);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

typedef struct {
    unsigned char raw[41];
} PadProfileSlot;

struct OptionItem {
    int type;
    void *ptr;
};

extern struct OptCfg1Item g_gtos_opt_cfg1_items[];
extern unsigned char g_boot_ot_buf;
extern short g_gtos_opt_view_vol_fov_values[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned short g_gtos_opt_view_status_limits[];
#else
extern unsigned char g_gtos_opt_view_status_limits[];
#endif
extern signed char g_gtos_opt_view_status_cursor;
extern unsigned char g_gtos_opt_view_status_flags;
extern struct ScrollMenu g_gtos_opt_analog_1p_menu;
#if defined(VERSION_US)
extern struct ScrollMenu g_gtos_opt_analog_2p_menu_us;
extern unsigned char g_gtos_opt_page_carousel_flags_us;
#define OPT_ANALOG_2P_MENU g_gtos_opt_analog_2p_menu_us
#define OPT_FLAGS g_gtos_opt_page_carousel_flags_us
#elif defined(VERSION_EU)
extern BgmMenuItem g_gtos_opt_bgm_items_eu[];
extern struct ScrollMenu g_gtos_opt_analog_2p_menu_eu;
extern unsigned char g_gtos_opt_page_carousel_flags_eu;
#define OPT_ANALOG_2P_MENU g_gtos_opt_analog_2p_menu_eu
#define OPT_FLAGS g_gtos_opt_page_carousel_flags_eu
#else
extern struct ScrollMenu g_gtos_opt_analog_2p_menu_jp;
extern unsigned char g_gtos_opt_flags_or_replay_entries;
#define OPT_ANALOG_2P_MENU g_gtos_opt_analog_2p_menu_jp
#define OPT_FLAGS g_gtos_opt_flags_or_replay_entries
#endif
extern struct ScrollMenu *g_gtos_opt_page_menus[];
extern struct MenuList s_opt_page_carousel_hdr;
extern signed char g_gtos_opt_page_carousel_anim;
extern signed char g_gtos_option_subpage_active;
extern struct MenuContext *g_gtos_active_menu_ctx;
extern char g_gtos_options_ptr[];
extern PadProfileSlot g_gtos_pad_cfg_profiles[];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
#ifdef VERSION_US
extern char *g_gtos_cup_event_names_us[];
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_us - 4)
#else
extern char *g_gtos_cup_event_names_eu[];
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_eu - 4)
#endif
int option_screen_update(void);
int option_screen_draw_west(int screen, int x, int y, int state, int brightness);
#ifdef VERSION_EU
int option_screen_enter(void);
#define OPT_INIT_FN option_screen_enter
#else
int options_enter_us(void);
#define OPT_INIT_FN options_enter_us
#endif
int menu_screen_noop(void);

struct ScrollMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, (struct ScrollMenuItem *)g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, 0, 0 };
char *g_gtos_opt_view_pos_labels_west[3] = { g_gtos_loc_strings_buf + 0x1f56, g_gtos_loc_strings_buf + 0x1f0f, g_gtos_loc_strings_buf + 0x1f1d };
char *g_gtos_opt_chase_view_labels_west[3] = { g_gtos_loc_strings_buf + 0x1ef4, g_gtos_loc_strings_buf + 0x1f06, g_gtos_loc_strings_buf + 0x1efc };
struct OptViewVolCfgWest g_gtos_opt_view_vol_cfg_west = {
    { g_gtos_loc_strings_buf + 0x1ee4, g_gtos_loc_strings_buf + 0x1eec, g_gtos_loc_strings_buf + 0x1edd },
    { 0x00f4, 0x00d6, 0x009a, 0x0000 },
    { 0x0003, 0x0003, 0x0002, 0x0003 },
};
struct OptionItem s_opt_view_status_items[4] = {
    { 1, g_gtos_loc_strings_buf + 0x1e9a },
    { 1, g_gtos_loc_strings_buf + 0x1eab },
    { 1, g_gtos_loc_strings_buf + 0x1ebe },
    { 1, g_gtos_loc_strings_buf + 0x1ecd },
};
struct ScrollMenu g_gtos_opt_view_status_menu = { 4, 0, 4, 16, (struct ScrollMenuItem *)s_opt_view_status_items, 1, 12, 4, 1, 0, 0, 0 };
struct OptionItem s_opt_pad_cfg_items[11] = {
    { 8, g_gtos_loc_strings_buf + 0x0835 },
    { 8, g_gtos_loc_strings_buf + 0x1fa1 },
    { 1, g_gtos_loc_strings_buf + 0x2002 },
    { 5, g_gtos_loc_strings_buf + 0x1be9 },
    { 1, g_gtos_loc_strings_buf + 0x0e49 },
    { 1, g_gtos_loc_strings_buf + 0x201d },
    { 1, g_gtos_loc_strings_buf + 0x202c },
    { 1, g_gtos_loc_strings_buf + 0x203f },
    { 1, g_gtos_loc_strings_buf + 0x204e },
    { 1, g_gtos_loc_strings_buf + 0x200c },
    { 1, g_gtos_loc_strings_buf + 0x1f60 },
};
struct ScrollMenu g_gtos_opt_ctrl_cfg_1p_menu = { 11, 0, 11, 3, (struct ScrollMenuItem *)s_opt_pad_cfg_items, 32, 12, 4, 1, 0, 0, 0 };
struct ScrollMenu g_gtos_opt_ctrl_cfg_2p_menu = { 11, 0, 11, 16, (struct ScrollMenuItem *)s_opt_pad_cfg_items, 32, 12, 4, 1, 0, 0, 0 };
static struct OptionItem s_opt_analog_items_west[8] = {
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 8, EMPTY_REC_PTR },
    { 0, 0 },
};
static struct ScrollMenu s_opt_analog_1p_menu = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_west, 0, 12, 4, 1, 0, 0, 0 };
static struct ScrollMenu s_opt_analog_2p_menu_west = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_west, 0, 12, 4, 1, 0, 0, 0 };
#ifdef VERSION_EU
extern const char g_eu_bgm_s_0[], g_eu_bgm_s_1[], g_eu_bgm_s_2[], g_eu_bgm_s_3[], g_eu_bgm_s_4[], g_eu_bgm_s_5[], g_eu_bgm_s_6[], g_eu_bgm_s_7[], g_eu_bgm_s_8[], g_eu_bgm_s_9[], g_eu_bgm_s_10[], g_eu_bgm_s_11[], g_eu_bgm_s_12[], g_eu_bgm_s_13[], g_eu_bgm_s_14[], g_eu_bgm_s_15[], g_eu_bgm_s_16[], g_eu_bgm_s_17[], g_eu_bgm_s_18[], g_eu_bgm_s_19[], g_eu_bgm_s_20[], g_eu_bgm_s_21[], g_eu_bgm_s_22[], g_eu_bgm_s_23[], g_eu_bgm_s_24[], g_eu_bgm_s_25[];
BgmMenuItem g_gtos_opt_bgm_items_eu[26] = {
    { 1, (char *)g_eu_bgm_s_0 },
    { 1, (char *)g_eu_bgm_s_1 },
    { 1, (char *)g_eu_bgm_s_2 },
    { 1, (char *)g_eu_bgm_s_3 },
    { 1, (char *)g_eu_bgm_s_4 },
    { 1, (char *)g_eu_bgm_s_5 },
    { 1, (char *)g_eu_bgm_s_6 },
    { 1, (char *)g_eu_bgm_s_7 },
    { 1, (char *)g_eu_bgm_s_8 },
    { 1, (char *)g_eu_bgm_s_9 },
    { 1, (char *)g_eu_bgm_s_10 },
    { 1, (char *)g_eu_bgm_s_11 },
    { 1, (char *)g_eu_bgm_s_12 },
    { 1, (char *)g_eu_bgm_s_13 },
    { 1, (char *)g_eu_bgm_s_14 },
    { 1, (char *)g_eu_bgm_s_15 },
    { 1, (char *)g_eu_bgm_s_16 },
    { 1, (char *)g_eu_bgm_s_17 },
    { 1, (char *)g_eu_bgm_s_18 },
    { 1, (char *)g_eu_bgm_s_19 },
    { 1, (char *)g_eu_bgm_s_20 },
    { 1, (char *)g_eu_bgm_s_21 },
    { 1, (char *)g_eu_bgm_s_22 },
    { 1, (char *)g_eu_bgm_s_23 },
    { 1, (char *)g_eu_bgm_s_24 },
    { 1, (char *)g_eu_bgm_s_25 },
};
struct ScrollMenu g_gtos_opt_bgm_menu_eu = { 26, 0, 7, 16, (struct ScrollMenuItem *)g_gtos_opt_bgm_items_eu, 1, 12, 4, 1, 0, 0, 0 };
struct ScrollMenu *g_gtos_opt_page_menus[6] = { &g_gtos_opt_cfg1_menu, &g_gtos_opt_view_status_menu, &g_gtos_opt_ctrl_cfg_1p_menu, 0, 0, 0 };
char *g_gtos_opt_page_titles[6] = {
    g_gtos_loc_strings_buf + 0x1df1, g_gtos_loc_strings_buf + 0x1e78, g_gtos_loc_strings_buf + 0x205d,
    g_gtos_loc_strings_buf + 0x206f, g_gtos_loc_strings_buf + 0x2086, g_gtos_loc_strings_buf + 0x1e4d,
};
static int s_opt_page_carousel_items_west[18] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
struct MenuList s_opt_page_carousel_hdr = { 6, 0, 0xf0, 0x30, 0, (char *)s_opt_page_carousel_items_west, 0, 0, 0, 0 };
void cd_pause(int wait);
int music_track_from_id(int track_id);
int xa_set_track(int track, int loop);
#else
struct ScrollMenu *g_gtos_opt_page_menus[5] = { &g_gtos_opt_cfg1_menu, &g_gtos_opt_view_status_menu, &g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_loc_strings_buf + 0x1df1, g_gtos_loc_strings_buf + 0x1e78, g_gtos_loc_strings_buf + 0x205d,
    g_gtos_loc_strings_buf + 0x206f, g_gtos_loc_strings_buf + 0x2086,
};
static int s_opt_page_carousel_items_west[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
struct MenuList s_opt_page_carousel_hdr = { 5, 0, 0xf0, 0x30, 0, (char *)s_opt_page_carousel_items_west, 0, 0, 0, 0 };
#endif
void *g_gtos_options_screen[7] = {
    (void *)0x200, g_gtos_loc_strings_buf + 0x1bbc, (void *)option_screen_update, (void *)option_screen_draw_west,
    (void *)OPT_INIT_FN, (void *)menu_screen_noop, (void *)0x10,
};
asm("\t.globl\tg_gtos_opt_view_vol_fov_values\n"
    "g_gtos_opt_view_vol_fov_values = g_gtos_opt_view_vol_cfg_west + 12\n"
    "\t.globl\tg_gtos_opt_view_status_limits\n"
    "g_gtos_opt_view_status_limits = g_gtos_opt_view_vol_cfg_west + 20\n"
    "\t.globl\tg_gtos_opt_analog_1p_menu\n"
    "g_gtos_opt_analog_1p_menu = s_opt_analog_1p_menu\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_us\n"
    "g_gtos_opt_analog_1p_cursor_us = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_us\n"
    "g_gtos_opt_analog_2p_menu_us = s_opt_analog_2p_menu_west\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_us\n"
    "g_gtos_opt_analog_2p_cursor_us = s_opt_analog_2p_menu_west + 1\n"
    "\t.globl\tg_gtos_opt_page_carousel_flags_us\n"
    "g_gtos_opt_page_carousel_flags_us = s_opt_page_carousel_hdr + 12\n"
    "\t.globl\tg_gtos_opt_page_carousel_anim\n"
    "g_gtos_opt_page_carousel_anim = s_opt_page_carousel_hdr + 14\n"
    "\t.globl\tg_gtos_opt_ctrl_2p_cursor_eu\n"
    "g_gtos_opt_ctrl_2p_cursor_eu = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_eu\n"
    "g_gtos_opt_analog_1p_cursor_eu = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_eu\n"
    "g_gtos_opt_analog_2p_menu_eu = s_opt_analog_2p_menu_west\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_eu\n"
    "g_gtos_opt_analog_2p_cursor_eu = s_opt_analog_2p_menu_west + 1\n"
    "\t.globl\tg_gtos_opt_page_carousel_flags_eu\n"
    "g_gtos_opt_page_carousel_flags_eu = s_opt_page_carousel_hdr + 12\n");
#else
extern char g_gtos_strings_jp[];

struct ScrollMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, (struct ScrollMenuItem *)g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, 0, 0 };
char *g_gtos_opt_view_pos_labels_jp[2] = { g_gtos_strings_jp + 0x1740, g_gtos_strings_jp + 0x170c };
char *g_gtos_opt_chase_view_labels_jp[3] = { g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x1704, g_gtos_strings_jp + 0x16fc };
struct OptViewVolCfgJp g_gtos_opt_view_vol_cfg_jp = {
    { g_gtos_strings_jp + 0x16ec, g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x16e4 },
    { 0x00f4, 0x00d6, 0x009a, 0x0000 },
    { 2, 3, 2, 3 },
};
static struct OptionItem s_opt_view_status_items[4] = {
    { 1, g_gtos_strings_jp + 0x16b0 },
    { 1, g_gtos_strings_jp + 0x16c0 },
    { 1, g_gtos_strings_jp + 0x16cc },
    { 1, g_gtos_strings_jp + 0x16d8 },
};
struct ScrollMenu g_gtos_opt_view_status_menu = { 4, 0, 4, 16, (struct ScrollMenuItem *)s_opt_view_status_items, 1, 12, 4, 1, 0, 0, 0 };
static struct OptionItem s_opt_pad_cfg_items[11] = {
    { 8, g_gtos_strings_jp + 0x0764 },
    { 8, g_gtos_strings_jp + 0x177c },
    { 1, g_gtos_strings_jp + 0x17c0 },
    { 5, g_gtos_strings_jp + 0x142c },
    { 1, g_gtos_strings_jp + 0x0c10 },
    { 1, g_gtos_strings_jp + 0x17d4 },
    { 1, g_gtos_strings_jp + 0x17dc },
    { 1, g_gtos_strings_jp + 0x17e8 },
    { 1, g_gtos_strings_jp + 0x17f4 },
    { 1, g_gtos_strings_jp + 0x17c8 },
    { 1, g_gtos_strings_jp + 0x1748 },
};
struct ScrollMenu g_gtos_opt_ctrl_cfg_1p_menu = { 11, 0, 11, 3, (struct ScrollMenuItem *)s_opt_pad_cfg_items, 32, 12, 4, 1, 0, 0, 0 };
struct ScrollMenu g_gtos_opt_ctrl_cfg_2p_menu = { 11, 0, 11, 16, (struct ScrollMenuItem *)s_opt_pad_cfg_items, 32, 12, 4, 1, 0, 0, 0 };
static struct OptionItem s_opt_analog_items_jp[8] = {
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 8, g_gtos_strings_jp + 0x0bc0 },
    { 0, 0 },
};
static struct ScrollMenu s_opt_analog_1p_menu = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_jp, 0, 12, 4, 1, 0, 0, 0 };
static struct ScrollMenu s_opt_analog_2p_menu_jp = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_jp, 0, 12, 4, 1, 0, 0, 0 };
struct ScrollMenu *g_gtos_opt_page_menus[5] = { &g_gtos_opt_cfg1_menu, &g_gtos_opt_view_status_menu, &g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_strings_jp + 0x161c, g_gtos_strings_jp + 0x1694, g_gtos_strings_jp + 0x1800,
    g_gtos_strings_jp + 0x1814, g_gtos_strings_jp + 0x1828,
};
static int s_opt_page_carousel_items_jp[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
struct MenuList s_opt_page_carousel_hdr = { 5, 0, 0xd0, 0x30, 0, (char *)s_opt_page_carousel_items_jp, 0, 0, 0, 0 };
asm("\t.globl\tg_gtos_opt_cfg1_cursor\n"
    "g_gtos_opt_cfg1_cursor = g_gtos_opt_cfg1_menu + 1\n"
    "\t.globl\tg_boot_ot_buf\n"
    "g_boot_ot_buf = g_gtos_opt_cfg1_menu + 8\n"
    "\t.globl\tg_gtos_opt_view_vol_fov_values\n"
    "g_gtos_opt_view_vol_fov_values = g_gtos_opt_view_vol_cfg_jp + 12\n"
    "\t.globl\tg_gtos_opt_view_status_limits\n"
    "g_gtos_opt_view_status_limits = g_gtos_opt_view_vol_cfg_jp + 20\n"
    "\t.globl\tg_gtos_opt_view_status_cursor\n"
    "g_gtos_opt_view_status_cursor = g_gtos_opt_view_status_menu + 1\n"
    "\t.globl\tg_gtos_opt_view_status_flags\n"
    "g_gtos_opt_view_status_flags = g_gtos_opt_view_status_menu + 8\n"
    "\t.globl\tg_gtos_opt_ctrl_cfg_2p_cursor_jp\n"
    "g_gtos_opt_ctrl_cfg_2p_cursor_jp = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_1p_menu\n"
    "g_gtos_opt_analog_1p_menu = s_opt_analog_1p_menu\n"
    "\t.globl\tg_gtos_opt_analog_1p_cursor_jp\n"
    "g_gtos_opt_analog_1p_cursor_jp = s_opt_analog_1p_menu + 1\n"
    "\t.globl\tg_gtos_opt_analog_2p_menu_jp\n"
    "g_gtos_opt_analog_2p_menu_jp = s_opt_analog_2p_menu_jp\n"
    "\t.globl\tg_gtos_opt_analog_2p_cursor_jp\n"
    "g_gtos_opt_analog_2p_cursor_jp = s_opt_analog_2p_menu_jp + 1\n"
    "\t.globl\tg_gtos_opt_flags_or_replay_entries\n"
    "g_gtos_opt_flags_or_replay_entries = s_opt_page_carousel_hdr + 12\n"
    "\t.globl\tg_gtos_opt_page_carousel_anim\n"
    "g_gtos_opt_page_carousel_anim = s_opt_page_carousel_hdr + 14\n");
#endif

void menu_play_sfx(int index);
void kanji_enable(void);
void shell_xa_poll(void);
int option_clamp_value(int value, int lo, int end);
struct MenuInput;
void option_edit_general(struct MenuInput *input);
int option_view_volume_index(int volume);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
int menu_list_update(struct MenuList *list, struct MenuInput *input);
void pad_config_apply_input(int action, PadState *pad, int port, char *bindings);
void pad_detect_kind(unsigned char *raw_buf, int port);
int negcon_calib_enter(int port, unsigned char *pad);
int negcon_calib_move_cursor(int sel, PadState *pad, int slot, unsigned char *profile);
struct PadConfig;
int negcon_calib_update(int sel, PadState *primary_input, PadState *secondary_input, int slot, struct PadConfig *profile);

static void option_edit_view_status(PadState *pad)
{
    int cursor_row;
    int pad_mask;
    int step_delta;
    int max_value;

    pad_mask = pad->trig | pad->rep;
    cursor_row = g_gtos_opt_view_status_cursor;
    step_delta = 0;
    if ((pad_mask & 0x80) != 0) {
        menu_play_sfx(0);
        step_delta = -1;
    }
    if ((pad_mask & 0x20) != 0) {
        menu_play_sfx(0);
        ++step_delta;
    }
    max_value = g_gtos_opt_view_status_limits[cursor_row];
    switch (cursor_row) {
    case 0: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        (*options)->view_position = option_clamp_value((*options)->view_position + step_delta, 0, max_value);
        break;
    }
    case 1: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        (*options)->chase_view = option_clamp_value((*options)->chase_view + step_delta, 0, max_value);
        break;
    }
    case 2: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        (*options)->course_map = option_clamp_value((*options)->course_map + step_delta, 0, max_value);
        break;
    }
    case 3: {
        struct Options **options = (struct Options **)g_gtos_options_ptr;
        int current_fov = (*options)->view_volume;
        int next_fov = g_gtos_opt_view_vol_fov_values[option_clamp_value(option_view_volume_index(current_fov) + step_delta, 0, max_value)];
        (*options)->view_volume = next_fov;
        break;
    }
    }
}

int option_screen_update(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    int ret;
    unsigned short btn;

    shell_xa_poll();
    pad_detect_kind(menu->pad_raw[0], 0);
    pad_detect_kind(menu->pad_raw[1], 1);
    ret = 0;
    if (menu->active[0] != 0) {
        kanji_enable();
        if (g_gtos_option_subpage_active == 0) {
            int res;

#ifdef VERSION_EU
            {
                struct ScrollMenu *m = &g_gtos_opt_bgm_menu_eu;
                m->selected = -1;
                scroll_menu_sync_previous_gtos(m);
            }
#endif
            g_boot_ot_buf |= 0x20;
            g_gtos_opt_view_status_flags |= 0x20;
            res = menu_list_update(&s_opt_page_carousel_hdr, &menu->pad[0]);
            if ((g_gtos_opt_page_carousel_anim == 0) & (res == MENU_LIST_RESULT_NONE)) {
                btn = menu->pad[1].trig;
                if ((btn & 0x6000) != 0) {
                    int idx = s_opt_page_carousel_hdr.selected;
                    if (idx < 5) {
                        if (idx >= 2) {
                            res = MENU_LIST_RESULT_CONFIRM;
                        }
                    }
                }
            }
            switch (res) {
            case MENU_LIST_RESULT_CANCEL:
                menu_play_sfx(2);
                ret = 1;
                break;
            case MENU_LIST_RESULT_MOVED:
            case MENU_LIST_RESULT_NONE:
                break;
            default:
                switch (s_opt_page_carousel_hdr.selected) {
                case 3:
                    if (negcon_calib_enter(0, &g_gtos_pad_cfg_profiles[0]) != 0) {
                        OPT_FLAGS |= 0x20;
                        menu_play_sfx(5);
                        scroll_menu_reset_gtos(&g_gtos_opt_analog_1p_menu);
                        g_gtos_opt_analog_1p_menu.selected = 7;
                        scroll_menu_sync_previous_gtos(&g_gtos_opt_analog_1p_menu);
                        g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(6);
                    }
                    break;
                case 4:
                    if (negcon_calib_enter(1, &g_gtos_pad_cfg_profiles[1]) != 0) {
                        OPT_FLAGS |= 0x20;
                        menu_play_sfx(5);
                        scroll_menu_reset_gtos(&OPT_ANALOG_2P_MENU);
                        OPT_ANALOG_2P_MENU.selected = 7;
                        scroll_menu_sync_previous_gtos(&OPT_ANALOG_2P_MENU);
                        g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(6);
                    }
                    break;
                default:
                    scroll_menu_reset_gtos(&g_gtos_opt_cfg1_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_view_status_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_1p_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_2p_menu);
#ifdef VERSION_EU
                    scroll_menu_reset_gtos(&g_gtos_opt_bgm_menu_eu);
#endif
                    OPT_FLAGS |= 0x20;
                    menu_play_sfx(5);
                    g_gtos_option_subpage_active = 1;
                    break;
                }
                break;
            }
        } else {
            int idx;
            int r;

            g_boot_ot_buf &= 0x1f;
            g_gtos_opt_view_status_flags &= 0x1f;
            idx = s_opt_page_carousel_hdr.selected;
            switch (idx) {
#ifdef VERSION_EU
            case 5:
                r = scroll_menu_input(&g_gtos_opt_bgm_menu_eu, &menu->pad[0]);
                if (r == SCROLL_MENU_CANCEL) {
                    g_gtos_opt_bgm_menu_eu.selected = -1;
                    menu_play_sfx(3);
                    g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    cd_pause(0);
                    xa_set_track(music_track_from_id(7), 1);
                } else if (r != SCROLL_MENU_NONE) {
                    cd_pause(0);
                    xa_set_track(music_track_from_id(r), 1);
                }
                break;
#endif
            case 2:
                {
                    PadState *p = &menu->pad[0];
                    btn = p->held;
                    if ((btn & 8) == 0) {
                        scroll_menu_input(&g_gtos_opt_ctrl_cfg_1p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_1p_menu.selected == 0) {
                    btn = menu->pad[0].trig;
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(5);
                        g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(3);
                        g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                }
                {
                    PadState *p = &menu->pad[1];
                    btn = p->held;
                    if ((btn & 8) == 0) {
                        scroll_menu_input(&g_gtos_opt_ctrl_cfg_2p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_2p_menu.selected == 0) {
                    btn = menu->pad[1].trig;
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(5);
                        g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(3);
                        g_gtos_option_subpage_active = 0;
                        OPT_FLAGS &= 0x1f;
                        break;
                    }
                }
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_1p_menu.selected, &menu->pad[0], 0, &g_gtos_pad_cfg_profiles[0]);
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_2p_menu.selected, &menu->pad[1], 1, &g_gtos_pad_cfg_profiles[1]);
                break;
            case 0:
            case 1:
                r = scroll_menu_input(g_gtos_opt_page_menus[idx], &menu->pad[0]);
                switch (r) {
                case SCROLL_MENU_CANCEL:
                    menu_play_sfx(3);
                    g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    break;
                case SCROLL_MENU_NONE:
                    if (idx == 0) {
                        option_edit_general(&menu->pad[0]);
                    } else {
                        option_edit_view_status(&menu->pad[0]);
                    }
                    break;
                default:
                    menu_play_sfx(5);
                    g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                    break;
                }
                break;
            case 3:
                g_gtos_opt_analog_1p_menu.selected = negcon_calib_move_cursor(g_gtos_opt_analog_1p_menu.selected, &menu->pad[0], 0, &g_gtos_pad_cfg_profiles[0]);
                g_gtos_opt_analog_1p_menu.selected = negcon_calib_move_cursor(g_gtos_opt_analog_1p_menu.selected, &menu->pad[1], 0, &g_gtos_pad_cfg_profiles[0]);
                scroll_menu_sync_previous_gtos(&g_gtos_opt_analog_1p_menu);
                if (negcon_calib_update(g_gtos_opt_analog_1p_menu.selected, &menu->pad[0], &menu->pad[1], 0, &g_gtos_pad_cfg_profiles[0]) < 0) {
                    g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                }
                break;
            case 4:
                OPT_ANALOG_2P_MENU.selected = negcon_calib_move_cursor(OPT_ANALOG_2P_MENU.selected, &menu->pad[0], 1, &g_gtos_pad_cfg_profiles[1]);
                OPT_ANALOG_2P_MENU.selected = negcon_calib_move_cursor(OPT_ANALOG_2P_MENU.selected, &menu->pad[1], 1, &g_gtos_pad_cfg_profiles[1]);
                scroll_menu_sync_previous_gtos(&OPT_ANALOG_2P_MENU);
                if (negcon_calib_update(OPT_ANALOG_2P_MENU.selected, &menu->pad[1], &menu->pad[0], 1, &g_gtos_pad_cfg_profiles[1]) < 0) {
                    g_gtos_option_subpage_active = 0;
                    OPT_FLAGS &= 0x1f;
                }
                break;
            }
        }
    }
    return ret;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness, int selected)
#else
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness)
#endif
{
#if !defined(VERSION_US) && !defined(VERSION_EU)
    int i;
#endif

    font_set_face(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_set_tint(menu_gray_color(brightness >> 1));
    return draw_spaced_text(screen, x + 40, y, labels[option], 0);
#else
    for (i = 0; i < count; i++) {
        int level;
        if (option == i)
            level = brightness;
        else
            level = brightness >> 1;
        font_set_tint(menu_gray_color(level >> 1));
        draw_spaced_text(screen, x, y, labels[i], 0);
        x += 52;
    }
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tg_gtos_opt_cfg1_cursor\ng_gtos_opt_cfg1_cursor = g_gtos_opt_cfg1_menu + 1\n"
    "\t.globl\tg_boot_ot_buf\ng_boot_ot_buf = g_gtos_opt_cfg1_menu + 8\n"
    "\t.globl\tg_gtos_opt_view_status_cursor\ng_gtos_opt_view_status_cursor = g_gtos_opt_view_status_menu + 1\n"
    "\t.globl\tg_gtos_opt_view_status_flags\ng_gtos_opt_view_status_flags = g_gtos_opt_view_status_menu + 8\n"
    "\t.globl\tg_gtos_opt_ctrl_2p_cursor_us\ng_gtos_opt_ctrl_2p_cursor_us = g_gtos_opt_ctrl_cfg_2p_menu + 1\n"
);
#endif

#ifdef VERSION_WEST
#if defined(VERSION_US) || defined(VERSION_EU)
typedef union {
    struct {
        short x0, y0, x1, y1;
    } point;
    unsigned int words[2];
} BarRect;

int menu_gray_color(int);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);

void options_meter_bar_draw(unsigned int *ot, int x, int y, int brightness, int value)
{
    BarRect rect;
    int i;
    int filled = (value + 8) >> 4;
    int bright = menu_gray_color(brightness);
    int dim = menu_gray_color(brightness >> 2);

    for (i = 0; i < 16; i++, x += 5) {
        BarRect bounds = { { x, y + 2, x + 3, y + 13 } };
        rect = bounds;
        {
            int color = dim;
            if (i < filled)
                color = bright;
            draw_rect_poly(ot, rect.words, color);
        }
    }
}
#endif
#endif

/* Option screen: the first page, 2 Player Battle (laps, tire damage, handicap), Sound and Analog Controller. */
#include "options.h"
#include "gtos_internal.h"
extern char *g_gtos_opt_tire_damage_labels[];
extern char *g_gtos_opt_handicap_labels[];
extern char *g_gtos_opt_2p_laps_labels[];
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
#if defined(VERSION_US) || defined(VERSION_EU)
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness, int selected);
#else
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness);
#endif
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

extern char k_gtos_jp_opt_sound_label[];
extern char k_gtos_jp_opt_analog_ctrl_label[];
#if defined(VERSION_US) || defined(VERSION_EU)
void options_meter_bar_draw(unsigned int *ot, int x, int y, int brightness, int value);
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected)
{
    int half;
    int headingX;
    int valueX;
    int option;
    char *heading;

    font_set_face(2);
    half = brightness >> 1;
    font_set_tint(menu_palette_color(14, half));
    headingX = x - 141;
    draw_spaced_text(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    valueX = x + 40;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(screen, valueX, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness, selected == 1);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness, selected == 2);
    font_set_face(2);
    font_set_tint(menu_palette_color(4, half));
    heading = k_gtos_jp_opt_sound_label;
    draw_spaced_text(screen, headingX, layout[52] - 16, heading, 0);
    options_meter_bar_draw(screen, valueX, layout[52], brightness, (*(struct Options **)g_gtos_options_ptr)->music);
    options_meter_bar_draw(screen, valueX, layout[53], brightness, (*(struct Options **)g_gtos_options_ptr)->effect);
    font_set_face(2);
    font_set_tint(menu_palette_color(5, half));
    draw_spaced_text(screen, headingX, layout[54] - 16, heading + 44, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness, selected == 5);
}
#else
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout)
{
    int half;
    int headingX;
    int option;

    font_set_face(2);
    half = brightness >> 1;
    font_set_tint(menu_palette_color(14, half));
    headingX = x - 141;
    draw_spaced_text(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(screen, x, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness);
    font_set_face(2);
    font_set_tint(menu_palette_color(4, half));
    draw_spaced_text(screen, headingX, layout[52] - 16, k_gtos_jp_opt_sound_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->music;
    option_draw_choice_row(screen, x, layout[52], g_gtos_opt_on_off_labels, option, 2, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->effect;
    option_draw_choice_row(screen, x, layout[53], g_gtos_opt_on_off_labels, option, 2, brightness);
    font_set_face(2);
    font_set_tint(menu_palette_color(5, half));
    draw_spaced_text(screen, headingX, layout[54] - 16, k_gtos_jp_opt_analog_ctrl_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness);
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
/* Option screen: the screen's table and its View Status page (view position, chase view, course map, view volume). */
#include "options.h"
#include "gtos_internal.h"
extern char *g_gtos_opt_view_pos_labels_jp[];
extern char *g_gtos_opt_chase_view_labels_jp[];
extern char k_gtos_jp_opt_view_status_label[];
int option_screen_update(void);
int option_screen_enter(void);
int menu_screen_noop(void);
void *g_gtos_options_screen[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1408, (void *)option_screen_update, (void *)option_screen_draw,
    (void *)option_screen_enter, (void *)menu_screen_noop, (void *)0x10,
};

int menu_palette_color(int index, int level);
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

int option_draw_view_page(int screen, int x, int unused, int brightness, short *layout)
{
    struct Options **options = (struct Options **)g_gtos_options_ptr;

    font_set_face(2);
    font_set_tint(menu_palette_color(2, brightness >> 1));
    draw_spaced_text(screen, x - 141, layout[49] - 16, k_gtos_jp_opt_view_status_label, 0);
    option_draw_choice_row(screen, x, layout[49], g_gtos_opt_view_pos_labels_jp, (*options)->view_position, 2, brightness);
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_chase_view_labels_jp, (*options)->chase_view, 3, brightness);
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_on_off_labels, (*options)->course_map, 2, brightness);
    return option_draw_choice_row(screen, x, layout[52], (int *)g_gtos_opt_view_vol_cfg_jp.labels, option_view_volume_index((*options)->view_volume), 3, brightness);
}
#else
/* Option screen, Western builds: the View Status page (view position, chase view, course map, view volume). */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "options.h"

extern char *g_gtos_opt_view_pos_labels_west[];
extern char *g_gtos_opt_chase_view_labels_west[];
extern struct OptViewVolCfgWest g_gtos_opt_view_vol_cfg_west;
extern char g_gtos_view_status_heading_str[];
extern char g_gtos_active_options_ptr[];
int menu_palette_color(int index, int level);
int option_view_volume_index(int volume);
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness, int selected);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

int option_draw_view_page_west(int screen, int x, int unused, int brightness, short *layout, int selected)
{
    struct Options **options = (struct Options **)g_gtos_active_options_ptr;

    font_set_face(2);
    font_set_tint(menu_palette_color(2, brightness >> 1));
    draw_spaced_text(screen, x - 141, layout[49] - 16, g_gtos_view_status_heading_str, 0);
    option_draw_choice_row(screen, x, layout[49], g_gtos_opt_view_pos_labels_west, (*options)->view_position, 3, brightness, selected == 0);
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_chase_view_labels_west, (*options)->chase_view, 3, brightness, selected == 1);
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_on_off_labels, (*options)->course_map, 2, brightness, selected == 2);
    return option_draw_choice_row(screen, x, layout[52], (int *)&g_gtos_opt_view_vol_cfg_west, option_view_volume_index((*options)->view_volume), 3, brightness, selected == 3);
}
#endif
#endif

#include "gtos_internal.h"

extern char *g_gtos_opt_page_titles[];
extern signed char g_gtos_option_subpage_active;
int menu_gray_color(int gray);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

void draw_pad_config_title(int mode, int screen, int x, int y, int brightness)
{
    int color;
    char *title;

    font_set_face(3);
    switch (mode) {
    case 0:
    case 1:
    case 3:
    case 4:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_color(brightness >> 1);
            else
                result = menu_gray_color(brightness >> 2);
            color = result;
        }
        break;
    default:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_color(brightness >> 1);
            else
                result = menu_gray_color(brightness >> 3);
            color = result;
        }
        break;
    }
    font_set_tint(color);
    title = g_gtos_opt_page_titles[mode];
    draw_spaced_text(screen + 4, x - (font_text_width_spaced(3, title, 0) >> 1), y + 0x30, title, 0);
}

#include "scroll_menu.h"
#include "gtos_internal.h"

typedef struct PadProfile PadProfile;
int menu_palette_color(int index, int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void pad_config_draw_column(int ot, int col_x, int screen_y, int brightness, short *row_y, PadProfile *profile, int slot, int selected_row, int unused_edge_x, int edit_focus);
void negcon_calib_draw(int screen, int x, int y, int brightness, int choice, PadProfile *profile, int slot, int mode);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

#if defined(VERSION_US)
extern int g_gtos_opt_subpage_edit_mode_us;
extern struct ScrollMenu *g_gtos_opt_page_menus[];
extern char g_gtos_opt_analog_1p_cursor_us, g_gtos_opt_analog_2p_cursor_us, g_gtos_opt_ctrl_2p_cursor_us;
extern unsigned char g_gtos_us_ctrl_profiles_buf[];
extern char g_gtos_us_dpad_assign_hint[];
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected);
int option_draw_view_page_west(int screen, int x, int unused, int brightness, short *layout, int selected);
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page_west
#define mode_flag (*(char *)&g_gtos_opt_subpage_edit_mode_us)
#define choices g_gtos_opt_page_menus
#define first_choice g_gtos_opt_analog_1p_cursor_us
#define second_choice g_gtos_opt_analog_2p_cursor_us
#define default_choice g_gtos_opt_ctrl_2p_cursor_us
#define descriptions g_gtos_us_ctrl_profiles_buf
#define player_labels (g_gtos_us_dpad_assign_hint + 65)
#elif defined(VERSION_EU)
extern char g_gtos_opt_subpage_edit_mode_eu;
extern struct ScrollMenu *g_gtos_opt_page_menus[];
extern char g_gtos_opt_analog_1p_cursor_eu, g_gtos_opt_analog_2p_cursor_eu, g_gtos_opt_ctrl_2p_cursor_eu;
extern unsigned char g_gtos_eu_ctrl_profiles_buf[];
extern char g_gtos_eu_dpad_assign_hint[];
struct LanguageOption {
    int id;
    char *label;
};
extern struct ScrollMenu g_gtos_opt_bgm_menu_eu;
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
enum {
    OPTION_PAGE_PULSE_LANGUAGE = 3
};
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page_west
#define mode_flag g_gtos_opt_subpage_edit_mode_eu
#define choices g_gtos_opt_page_menus
#define first_choice g_gtos_opt_analog_1p_cursor_eu
#define second_choice g_gtos_opt_analog_2p_cursor_eu
#define default_choice g_gtos_opt_ctrl_2p_cursor_eu
#define descriptions g_gtos_eu_ctrl_profiles_buf
#define player_labels (g_gtos_eu_dpad_assign_hint + 65)
#else
extern signed char g_gtos_option_subpage_active;
extern struct ScrollMenu *g_gtos_opt_page_menus[];
extern char g_gtos_opt_analog_1p_cursor_jp, g_gtos_opt_analog_2p_cursor_jp, g_gtos_opt_ctrl_cfg_2p_cursor_jp;
extern PadProfileSlot g_gtos_pad_cfg_profiles[];
extern char k_gtos_jp_opt_dpad_assign_hint[], k_gtos_jp_opt_player1_label[], k_gtos_jp_opt_player2_label[];
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout);
int option_draw_view_page(int screen, int x, int unused, int brightness, short *layout);
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page
#define mode_flag (*(char *)&g_gtos_option_subpage_active)
#define choices g_gtos_opt_page_menus
#define first_choice g_gtos_opt_analog_1p_cursor_jp
#define second_choice g_gtos_opt_analog_2p_cursor_jp
#define default_choice g_gtos_opt_ctrl_cfg_2p_cursor_jp
#define descriptions ((unsigned char *)g_gtos_pad_cfg_profiles)
#endif

void option_draw_page(int mode, int screen, int x, int y, int state, int brightness)
{
    char *choice;
    short layout[76];

    switch (mode) {
#ifdef VERSION_EU
    case 5:
        {
            int i, width;

            draw_pad_config_title(mode, screen, x, y, brightness);
            font_set_face(1);
            width = 0;
            for (i = 0; i < 10; i++) {
                i = font_text_width_spaced(1, ((struct LanguageOption *)g_gtos_opt_bgm_menu_eu.items)[i].label, 0);
                if (width < i)
                    width = i;
            }
            {
                int half_b;
                signed char *sel;
                int half_w;

                i = 0;
                half_b = brightness >> 1;
                sel = &g_gtos_opt_bgm_menu_eu.selected;
                half_w = width >> 1;
                for (; i < 10; i++) {
                    font_set_tint(menu_gray_color(half_b));
                    if (i == *sel)
                        font_set_tint(menu_gray_color(menu_pulse_channel(OPTION_PAGE_PULSE_LANGUAGE, half_b)));
                    draw_spaced_text(screen, x - half_w, y + 94 + i * 12, ((struct LanguageOption *)((struct ScrollMenu *)(sel - offsetof(struct ScrollMenu, selected)))->items)[i].label, 0);
                }
            }
        }
        break;
#endif
    case 3:
        draw_pad_config_title(mode, screen, x, y, brightness);
        negcon_calib_draw(screen, x, y + 64, brightness, first_choice, descriptions, 0, mode_flag);
        break;
    case 4:
        draw_pad_config_title(mode, screen, x, y, brightness);
        negcon_calib_draw(screen, x, y + 64, brightness, second_choice, descriptions + 41, 1, mode_flag);
        break;
    case 0:
    case 1:
    case 2:
        choice = (char *)choices[mode];
        draw_pad_config_title(mode, screen, x, y, brightness);
        switch (mode) {
        case 0:
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x - 130, y + 94, state, brightness, 1, (ScrollMenuLayout *)layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_first(screen, x, y, brightness, layout, choice[1]);
#else
            draw_first(screen, x, y, brightness, layout);
#endif
            break;
        case 1:
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x - 130, y + 94, state, brightness, mode, (ScrollMenuLayout *)layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_second(screen, x, y, brightness, layout, choice[1]);
#else
            draw_second(screen, x, y, brightness, layout);
#endif
            break;
        case 2:
        default:
            font_set_face(2);
            font_set_tint(menu_palette_color(7, brightness >> 1));
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_spaced_text(screen, x - 140, y + 208, player_labels, 0);
            {
                int offset = font_text_width_spaced(2, player_labels + 5, 0) - 140;
                draw_spaced_text(screen, x - offset, y + 208, player_labels + 5, 0);
            }
#else
            draw_spaced_text(screen, x - 140, y + 208, k_gtos_jp_opt_player1_label, 0);
            {
                int offset = font_text_width_spaced(2, k_gtos_jp_opt_player2_label, 0) - 140;
                draw_spaced_text(screen, x - offset, y + 208, k_gtos_jp_opt_player2_label, 0);
            }
#endif
            font_set_face(1);
            if (mode_flag == 1) {
                font_set_tint(menu_palette_color(2, brightness >> 1));
#if defined(VERSION_US) || defined(VERSION_EU)
                draw_spaced_text(screen, x - (font_text_width_spaced(1, player_labels - 65, 0) >> 1), y + 44, player_labels - 65, 0);
#else
                draw_spaced_text(screen, x - (font_text_width_spaced(1, k_gtos_jp_opt_dpad_assign_hint, 0) >> 1), y + 44, k_gtos_jp_opt_dpad_assign_hint, 0);
#endif
            }
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x, y + 45, state, brightness, 1, (ScrollMenuLayout *)layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            pad_config_draw_column(screen, x - 102, y, brightness, layout, descriptions, 0, choice[1], x - 128, mode_flag);
            pad_config_draw_column(screen, x + 86, y, brightness, layout, descriptions + 41, 1, default_choice, x + 128, mode_flag);
#else
            pad_config_draw_column(screen, x - 94, y, brightness, layout, descriptions, 0, choice[1], x - 128, mode_flag);
            pad_config_draw_column(screen, x + 78, y, brightness, layout, descriptions + 41, 1, default_choice, x + 128, mode_flag);
#endif
            break;
        }
        break;
    }
}

#include "menu_list.h"
#include "scroll_menu.h"
#include "gtos_internal.h"
/* Option screen: draw handler; lays out the option menu, draws the shown pages and the window. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern struct MenuList s_opt_page_carousel_hdr;
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void option_draw_page(int mode, int screen, int x, int y, int state, int brightness);
void font_set_mode(int code);

int option_screen_draw(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;

    font_set_mode(0);
    menu_list_draw(&shown, screen + 8, &s_opt_page_carousel_hdr, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, brightness, brightness, brightness);
    return 0;
}
#else
/* Keep int g/b here: unsigned char parameters add an andi 0xff at the call site. */
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void font_set_mode(int code);
extern struct MenuList s_opt_page_carousel_hdr;
void option_draw_page(int mode, int screen, int x, int y, int state, int brightness);

int option_screen_draw_west(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;
    int color;

    font_set_mode(0);
    menu_list_draw(&shown, screen + 8, &s_opt_page_carousel_hdr, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, color, color, color);
    return 0;
}
#endif

/* Entering the option screen: points the options at their place in the save data, resets the page carousel and starts its music. */

#ifndef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include "options.h"
extern signed char g_gtos_option_subpage_active;
#ifdef VERSION_EU
extern BgmMenuItem g_gtos_opt_bgm_items_eu[];
extern struct ScrollMenu g_gtos_opt_bgm_menu_eu;
int music_track_count(void);
int music_track_title_eu(int);
#endif
void shell_xa_play(int track_id);
void menu_list_reset(struct MenuList *list);

/* Save RAM begins at elapsed_seconds, after the SPU handoff header. */
#define SAVE_OPTIONS_OFFSET (offsetof(GtosSpuState, view_volume) - offsetof(GtosSpuState, elapsed_seconds))

int option_screen_enter(void)
{
#ifdef VERSION_EU
    int count;
    int i;
    BgmMenuItem *items;

    count = music_track_count();
    g_gtos_opt_bgm_menu_eu.count = 10;
    if (count > 26) {
        count = 26;
    }
    items = g_gtos_opt_bgm_items_eu;
    for (i = 0; i < count; i++) {
        items[i].label = (char *)music_track_title_eu(i);
    }
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = (struct Options *)(g_gtos_save_game_ram + SAVE_OPTIONS_OFFSET);
    menu_list_reset(&s_opt_page_carousel_hdr);
    shell_xa_play(7);
    return 0;
#else
    short base;
    int view_volume;
    struct Options *options;

    /* preserves g_gtos_save_game_ram base address materialization before printf */
    base = (int)g_gtos_save_game_ram;
    view_volume = ((struct Options *)(g_gtos_save_game_ram + SAVE_OPTIONS_OFFSET))->view_volume;
    options = (struct Options *)(g_gtos_save_game_ram + SAVE_OPTIONS_OFFSET);
    printf("view volume %d\n", view_volume);
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = options;
    menu_list_reset(&s_opt_page_carousel_hdr);
    shell_xa_play(7);
    return 0;
#endif
}
#endif

#ifdef VERSION_US
#ifdef VERSION_US
struct MenuList;
extern struct MenuList s_opt_page_carousel_hdr;
extern int g_gtos_opt_subpage_edit_mode_us;
extern char g_gtos_active_options_ptr[];
extern char g_gtos_us_options_struct_buf[];
struct MenuList;
void shell_xa_play(int track_id);
void menu_list_reset(struct MenuList *list);

int options_enter_us(void)
{
    *(char *)&g_gtos_opt_subpage_edit_mode_us = 0;
    *(int *)&g_gtos_active_options_ptr = (int)g_gtos_us_options_struct_buf;
    menu_list_reset(&s_opt_page_carousel_hdr);
    shell_xa_play(7);
    return 0;
}
#endif
#endif
