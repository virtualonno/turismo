/* Option screen menus, page-carousel update, view-status editor, and choice row drawing. */
#include "font/font_glyph.h"
#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "../gtos_internal.h"
#include "audio/menu_sfx.h"
#include <ui/menu_context.h>
#include <input/menu_input.h>
#include <ui/scroll_menu.h>
#include "../menu_list.h"
#include "options.h"
#include "system/gtos_state.h"
#include "race/race_decls.h"
#include "input/input_decls.h"
#include "input/pad_mgr.h"
#include "ui/scroll_menu.h"
#include "ui/gt_screen_descriptor.h"
#include <sys/types.h>
#include <stdio.h>
#include "../gtos_data_externs.h"



extern PlayerPadBindings g_gtos_pad_cfg_profiles[];

struct OptionItem {
    int type;
    char *ptr;
};

extern OptionLabel g_gtos_opt_cfg1_items[6];
#if GT_LOCALE_EU
extern OptionLabel g_gtos_opt_bgm_items_eu[];
#endif
static signed char g_gtos_option_subpage_active;

#if GT_LOCALE_WEST
#if GT_LOCALE_US
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_us - 4)
#else
#define EMPTY_REC_PTR ((char *)g_gtos_cup_event_names_eu - 4)
#endif
#if GT_LOCALE_EU
#define OPT_INIT_FN option_screen_enter
#else
int options_enter_us(void);
#define OPT_INIT_FN options_enter_us
#endif

struct ScrollMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, (struct ScrollMenuItem *)g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, 0, 0 };
char *g_gtos_opt_view_pos_labels_west[3] = { g_gtos_loc_strings_buf + 0x1f56, g_gtos_loc_strings_buf + 0x1f0f, g_gtos_loc_strings_buf + 0x1f1d };
char *g_gtos_opt_chase_view_labels_west[3] = { g_gtos_loc_strings_buf + 0x1ef4, g_gtos_loc_strings_buf + 0x1f06, g_gtos_loc_strings_buf + 0x1efc };
static char *s_opt_view_vol_labels[3] = { g_gtos_loc_strings_buf + 0x1ee4, g_gtos_loc_strings_buf + 0x1eec, g_gtos_loc_strings_buf + 0x1edd };
static short s_opt_view_vol_fov_values[4] = { 0x00f4, 0x00d6, 0x009a, 0x0000 };
static unsigned short s_opt_view_status_limits[4] = { 0x0003, 0x0003, 0x0002, 0x0003 };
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
static struct ScrollMenu s_opt_analog_2p_menu = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_west, 0, 12, 4, 1, 0, 0, 0 };
#if GT_LOCALE_EU
OptionLabel g_gtos_opt_bgm_items_eu[26] = {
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
struct MenuList s_opt_page_carousel_hdr = { 6, 0, 0xf0, 0x30, { 0, 0 }, (char *)s_opt_page_carousel_items_west, 0, 0, 0, 0 };
#else
struct ScrollMenu *g_gtos_opt_page_menus[5] = { &g_gtos_opt_cfg1_menu, &g_gtos_opt_view_status_menu, &g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_loc_strings_buf + 0x1df1, g_gtos_loc_strings_buf + 0x1e78, g_gtos_loc_strings_buf + 0x205d,
    g_gtos_loc_strings_buf + 0x206f, g_gtos_loc_strings_buf + 0x2086,
};
static int s_opt_page_carousel_items_west[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
struct MenuList s_opt_page_carousel_hdr = { 5, 0, 0xf0, 0x30, { 0, 0 }, (char *)s_opt_page_carousel_items_west, 0, 0, 0, 0 };
#endif
struct GTScreenDescriptor g_gtos_options_screen = {
    0x200, g_gtos_loc_strings_buf + 0x1bbc, (int (*)(void))option_screen_update, (void (*)(int))option_screen_draw,
    (void (*)(void))OPT_INIT_FN, (void (*)(void))menu_screen_noop, 0x10,
};
#else

struct ScrollMenu g_gtos_opt_cfg1_menu = { 6, 0, 6, 16, (struct ScrollMenuItem *)g_gtos_opt_cfg1_items, 1, 12, 4, 1, 0, 0, 0 };
char *g_gtos_opt_view_pos_labels_jp[2] = { g_gtos_strings_jp + 0x1740, g_gtos_strings_jp + 0x170c };
char *g_gtos_opt_chase_view_labels_jp[3] = { g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x1704, g_gtos_strings_jp + 0x16fc };
static char *s_opt_view_vol_labels[3] = { g_gtos_strings_jp + 0x16ec, g_gtos_strings_jp + 0x16f4, g_gtos_strings_jp + 0x16e4 };
static short s_opt_view_vol_fov_values[4] = { 0x00f4, 0x00d6, 0x009a, 0x0000 };
static unsigned char s_opt_view_status_limits[4] = { 2, 3, 2, 3 };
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
static struct ScrollMenu s_opt_analog_2p_menu = { 8, 0, 8, 3, (struct ScrollMenuItem *)s_opt_analog_items_jp, 0, 12, 4, 1, 0, 0, 0 };
struct ScrollMenu *g_gtos_opt_page_menus[5] = { &g_gtos_opt_cfg1_menu, &g_gtos_opt_view_status_menu, &g_gtos_opt_ctrl_cfg_1p_menu, 0, 0 };
char *g_gtos_opt_page_titles[5] = {
    g_gtos_strings_jp + 0x161c, g_gtos_strings_jp + 0x1694, g_gtos_strings_jp + 0x1800,
    g_gtos_strings_jp + 0x1814, g_gtos_strings_jp + 0x1828,
};
static int s_opt_page_carousel_items_jp[15] = { 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0, 3, 0, 0 };
struct MenuList s_opt_page_carousel_hdr = { 5, 0, 0xd0, 0x30, { 0, 0 }, (char *)s_opt_page_carousel_items_jp, 0, 0, 0, 0 };
#endif

struct MenuInput;
struct PadConfig;

static __inline__ void scroll_menu_or_flags(struct ScrollMenu *menu, unsigned char mask)
{
    menu->align_flags |= mask;
}

static __inline__ void scroll_menu_and_flags(struct ScrollMenu *menu, unsigned char mask)
{
    menu->align_flags &= mask;
}

static __inline__ void menu_list_or_flags(struct MenuList *list, unsigned char mask)
{
    list->flags |= mask;
}

static __inline__ void menu_list_and_flags(struct MenuList *list, unsigned char mask)
{
    list->flags &= mask;
}

static __inline__ signed char menu_list_direction(const struct MenuList *list)
{
    return list->direction;
}

static void option_edit_view_status(PadState *pad)
{
    int cursor_row;
    int pad_mask;
    int step_delta;
    int max_value;

    pad_mask = pad->trig | pad->rep;
    cursor_row = g_gtos_opt_view_status_menu.selected;
    step_delta = 0;
    if ((pad_mask & 0x80) != 0) {
        menu_play_sfx(MENU_SFX_CURSOR);
        step_delta = -1;
    }
    if ((pad_mask & 0x20) != 0) {
        menu_play_sfx(MENU_SFX_CURSOR);
        ++step_delta;
    }
    max_value = s_opt_view_status_limits[cursor_row];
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
        int next_fov = s_opt_view_vol_fov_values[option_clamp_value(option_view_volume_index(current_fov) + step_delta, 0, max_value)];
        (*options)->view_volume = next_fov;
        break;
    }
    }
}

/* Polls controller detection and carousel input for the options menu, dispatching audio/display, controller config, and neGcon calibration subpages. */
#if GT_LOCALE_EU
#define OPT_EU_DESELECT_BGM_MENU(res_ref) \
    { \
        struct ScrollMenu *m = &g_gtos_opt_bgm_menu_eu; \
        m->selected = SCROLL_MENU_NO_SELECTION; \
        scroll_menu_sync_previous_gtos(m); \
    }
#define OPT_EU_RESET_BGM_MENU(menu_ref) scroll_menu_reset_gtos(&g_gtos_opt_bgm_menu_eu)
#else
#define OPT_EU_DESELECT_BGM_MENU(res_ref) ((void)(res_ref))
#define OPT_EU_RESET_BGM_MENU(menu_ref)   ((void)(menu_ref))
#endif

/* Polls option-carousel navigation and dispatches active subpage input for general, view, controller, neGcon calibration, and EU BGM settings. */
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

            OPT_EU_DESELECT_BGM_MENU(res);
            scroll_menu_or_flags(&g_gtos_opt_cfg1_menu, 0x20);
            scroll_menu_or_flags(&g_gtos_opt_view_status_menu, 0x20);
            res = menu_list_update(&s_opt_page_carousel_hdr, &menu->controllers[0]);
            if ((menu_list_direction(&s_opt_page_carousel_hdr) == 0) & (res == MENU_LIST_RESULT_NONE)) {
                btn = menu->controllers[1].trig;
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
                menu_play_sfx(MENU_SFX_BACK);
                ret = 1;
                break;
            case MENU_LIST_RESULT_MOVED:
            case MENU_LIST_RESULT_NONE:
                break;
            default:
                switch (s_opt_page_carousel_hdr.selected) {
                case 3:
                    if (negcon_calib_enter(0, &g_gtos_pad_cfg_profiles[0]) != 0) {
                        menu_list_or_flags(&s_opt_page_carousel_hdr, 0x20);
                        menu_play_sfx(MENU_SFX_CONFIRM);
                        scroll_menu_reset_gtos(&s_opt_analog_1p_menu);
                        s_opt_analog_1p_menu.selected = SCROLL_MENU_OPTION_7;
                        scroll_menu_sync_previous_gtos(&s_opt_analog_1p_menu);
                        g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(MENU_SFX_ERROR);
                    }
                    break;
                case 4:
                    if (negcon_calib_enter(1, &g_gtos_pad_cfg_profiles[1]) != 0) {
                        menu_list_or_flags(&s_opt_page_carousel_hdr, 0x20);
                        menu_play_sfx(MENU_SFX_CONFIRM);
                        scroll_menu_reset_gtos(&s_opt_analog_2p_menu);
                        s_opt_analog_2p_menu.selected = SCROLL_MENU_OPTION_7;
                        scroll_menu_sync_previous_gtos(&s_opt_analog_2p_menu);
                        g_gtos_option_subpage_active = 1;
                    } else {
                        menu_play_sfx(MENU_SFX_ERROR);
                    }
                    break;
                default:
                    scroll_menu_reset_gtos(&g_gtos_opt_cfg1_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_view_status_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_1p_menu);
                    scroll_menu_reset_gtos(&g_gtos_opt_ctrl_cfg_2p_menu);
                    OPT_EU_RESET_BGM_MENU(menu);
                    menu_list_or_flags(&s_opt_page_carousel_hdr, 0x20);
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    g_gtos_option_subpage_active = 1;
                    break;
                }
                break;
            }
        } else {
            int idx;
            int r;

            scroll_menu_and_flags(&g_gtos_opt_cfg1_menu, 0x1f);
            scroll_menu_and_flags(&g_gtos_opt_view_status_menu, 0x1f);
            idx = s_opt_page_carousel_hdr.selected;
            switch (idx) {
#if GT_LOCALE_EU
            case 5:
                r = scroll_menu_input(&g_gtos_opt_bgm_menu_eu, &menu->controllers[0]);
                if (r == SCROLL_MENU_CANCEL) {
                    g_gtos_opt_bgm_menu_eu.selected = SCROLL_MENU_NO_SELECTION;
                    menu_play_sfx(MENU_SFX_CANCEL);
                    g_gtos_option_subpage_active = 0;
                    menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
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
                    PadState *p = &menu->controllers[0];
                    btn = p->held;
                    if ((btn & 8) == 0) {
                        scroll_menu_input(&g_gtos_opt_ctrl_cfg_1p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_1p_menu.selected == SCROLL_MENU_FIRST) {
                    btn = menu->controllers[0].trig;
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(MENU_SFX_CONFIRM);
                        g_gtos_option_subpage_active = 0;
                        menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(MENU_SFX_CANCEL);
                        g_gtos_option_subpage_active = 0;
                        menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                        break;
                    }
                }
                {
                    PadState *p = &menu->controllers[1];
                    btn = p->held;
                    if ((btn & 8) == 0) {
                        scroll_menu_input(&g_gtos_opt_ctrl_cfg_2p_menu, p);
                    }
                }
                if (g_gtos_opt_ctrl_cfg_2p_menu.selected == SCROLL_MENU_FIRST) {
                    btn = menu->controllers[1].trig;
                    if ((btn & 0x6000) != 0) {
                        menu_play_sfx(MENU_SFX_CONFIRM);
                        g_gtos_option_subpage_active = 0;
                        menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                        break;
                    }
                    if ((btn & 0x9000) != 0) {
                        menu_play_sfx(MENU_SFX_CANCEL);
                        g_gtos_option_subpage_active = 0;
                        menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                        break;
                    }
                }
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_1p_menu.selected, &menu->controllers[0], 0, &g_gtos_pad_cfg_profiles[0]);
                pad_config_apply_input(g_gtos_opt_ctrl_cfg_2p_menu.selected, &menu->controllers[1], 1, &g_gtos_pad_cfg_profiles[1]);
                break;
            case 0:
            case 1:
                r = scroll_menu_input(g_gtos_opt_page_menus[idx], &menu->controllers[0]);
                switch (r) {
                case SCROLL_MENU_CANCEL:
                    menu_play_sfx(MENU_SFX_CANCEL);
                    g_gtos_option_subpage_active = 0;
                    menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                    break;
                case SCROLL_MENU_NONE:
                    if (idx == 0) {
                        option_edit_general(&menu->controllers[0]);
                    } else {
                        option_edit_view_status(&menu->controllers[0]);
                    }
                    break;
                default:
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    g_gtos_option_subpage_active = 0;
                    menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                    break;
                }
                break;
            case 3:
                s_opt_analog_1p_menu.selected = negcon_calib_move_cursor(s_opt_analog_1p_menu.selected, &menu->controllers[0], 0, &g_gtos_pad_cfg_profiles[0]);
                s_opt_analog_1p_menu.selected = negcon_calib_move_cursor(s_opt_analog_1p_menu.selected, &menu->controllers[1], 0, &g_gtos_pad_cfg_profiles[0]);
                scroll_menu_sync_previous_gtos(&s_opt_analog_1p_menu);
                if (negcon_calib_update(s_opt_analog_1p_menu.selected, &menu->controllers[0], &menu->controllers[1], 0, (struct PadConfig *)&g_gtos_pad_cfg_profiles[0]) < 0) {
                    g_gtos_option_subpage_active = 0;
                    menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                }
                break;
            case 4:
                s_opt_analog_2p_menu.selected = negcon_calib_move_cursor(s_opt_analog_2p_menu.selected, &menu->controllers[0], 1, &g_gtos_pad_cfg_profiles[1]);
                s_opt_analog_2p_menu.selected = negcon_calib_move_cursor(s_opt_analog_2p_menu.selected, &menu->controllers[1], 1, &g_gtos_pad_cfg_profiles[1]);
                scroll_menu_sync_previous_gtos(&s_opt_analog_2p_menu);
                if (negcon_calib_update(s_opt_analog_2p_menu.selected, &menu->controllers[1], &menu->controllers[0], 1, (struct PadConfig *)&g_gtos_pad_cfg_profiles[1]) < 0) {
                    g_gtos_option_subpage_active = 0;
                    menu_list_and_flags(&s_opt_page_carousel_hdr, 0x1f);
                }
                break;
            }
        }
    }
    return ret;
}

#if GT_LOCALE_WEST
#define OPTION_DRAW_CHOICE_ROW_PARAMS int screen, int x, int y, int *labels, int option, int count, int brightness, int selected
#else
#define OPTION_DRAW_CHOICE_ROW_PARAMS int screen, int x, int y, int *labels, int option, int count, int brightness
#endif

void option_draw_choice_row(OPTION_DRAW_CHOICE_ROW_PARAMS)
{
    font_set_face(FONT_FACE_12);
#if GT_LOCALE_WEST
    font_set_tint(menu_gray_color(brightness >> 1));
    draw_spaced_text(screen, x + 40, y, labels[option], 0);
#else
    {
        int i;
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
    }
#endif
}

#if GT_LOCALE_WEST
typedef union {
    struct {
        short x0, y0, x1, y1;
    } point;
    unsigned int words[2];
} BarRect;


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

/* Option screen: the first page, 2 Player Battle (laps, tire damage, handicap), Sound and Analog Controller. */
#if GT_LOCALE_WEST
void options_meter_bar_draw(unsigned int *ot, int x, int y, int brightness, int value);
#endif

#if GT_LOCALE_WEST
#define OPT_CHOICE_ROW(scr, x, y, lbls, val, cnt, br, sel) option_draw_choice_row(scr, x, y, lbls, val, cnt, br, sel)
#define OPT_GENERAL_DRAW_LAPS(scr, x_pos, lay, half_br, opt_val, val_x) \
    (val_x) = (x_pos) + 40; \
    font_set_tint(menu_gray_color(half_br)); \
    draw_spaced_text((scr), (val_x), (lay)[49], g_gtos_opt_2p_laps_labels[opt_val], 0)
#define OPT_GENERAL_DRAW_SOUND(scr, x_pos, hdr_x, val_x, lay, half_br, br, opt_val) \
    { \
        char *heading = k_gtos_jp_opt_sound_label; \
        draw_spaced_text((scr), (hdr_x), (lay)[52] - 16, heading, 0); \
        options_meter_bar_draw((scr), (val_x), (lay)[52], (br), (*(struct Options **)g_gtos_options_ptr)->music); \
        options_meter_bar_draw((scr), (val_x), (lay)[53], (br), (*(struct Options **)g_gtos_options_ptr)->effect); \
        font_set_face(FONT_FACE_12); \
        font_set_tint(menu_palette_color(5, (half_br))); \
        draw_spaced_text((scr), (hdr_x), (lay)[54] - 16, heading + 44, 0); \
    }
#define OPTION_DRAW_GENERAL_PAGE_PARAMS int screen, int x, int y, int brightness, short *layout, int selected
#else
#define OPT_CHOICE_ROW(scr, x, y, lbls, val, cnt, br, sel) option_draw_choice_row(scr, x, y, lbls, val, cnt, br)
#define OPT_GENERAL_DRAW_LAPS(scr, x_pos, lay, half_br, opt_val, val_x) \
    (void)(val_x); \
    font_set_tint(menu_gray_color(half_br)); \
    draw_spaced_text((scr), (x_pos), (lay)[49], g_gtos_opt_2p_laps_labels[opt_val], 0)
#define OPT_GENERAL_DRAW_SOUND(scr, x_pos, hdr_x, val_x, lay, half_br, br, opt_val) \
    draw_spaced_text((scr), (hdr_x), (lay)[52] - 16, k_gtos_jp_opt_sound_label, 0); \
    (opt_val) = (*(struct Options **)g_gtos_options_ptr)->music; \
    OPT_CHOICE_ROW((scr), (x_pos), (lay)[52], g_gtos_opt_on_off_labels, (opt_val), 2, (br), 0); \
    (opt_val) = (*(struct Options **)g_gtos_options_ptr)->effect; \
    OPT_CHOICE_ROW((scr), (x_pos), (lay)[53], g_gtos_opt_on_off_labels, (opt_val), 2, (br), 0); \
    font_set_face(FONT_FACE_12); \
    font_set_tint(menu_palette_color(5, (half_br))); \
    draw_spaced_text((scr), (hdr_x), (lay)[54] - 16, k_gtos_jp_opt_analog_ctrl_label, 0)
#define OPTION_DRAW_GENERAL_PAGE_PARAMS int screen, int x, int y, int brightness, short *layout
#endif

void option_draw_general_page(OPTION_DRAW_GENERAL_PAGE_PARAMS)
{
    int half;
    int headingX;
    int valueX;
    int option;

    font_set_face(FONT_FACE_12);
    half = brightness >> 1;
    font_set_tint(menu_palette_color(14, half));
    headingX = x - 141;
    draw_spaced_text(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    OPT_GENERAL_DRAW_LAPS(screen, x, layout, half, option, valueX);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    OPT_CHOICE_ROW(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness, selected == 1);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    OPT_CHOICE_ROW(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness, selected == 2);
    font_set_face(FONT_FACE_12);
    font_set_tint(menu_palette_color(4, half));
    OPT_GENERAL_DRAW_SOUND(screen, x, headingX, valueX, layout, half, brightness, option);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    OPT_CHOICE_ROW(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness, selected == 5);
}

#if GT_LOCALE_JP
/* Option screen: the screen's table and its View Status page (view position, chase view, course map, view volume). */
struct GTScreenDescriptor g_gtos_options_screen = {
    0x200, g_gtos_strings_jp + 0x1408, (int (*)(void))option_screen_update, (void (*)(int))option_screen_draw,
    (void (*)(void))option_screen_enter, (void (*)(void))menu_screen_noop, 0x10,
};
#define OPT_VIEW_OPTIONS_PTR   g_gtos_options_ptr
#define OPT_VIEW_HEADING       k_gtos_jp_opt_view_status_label
#define OPT_VIEW_POS_LABELS    g_gtos_opt_view_pos_labels_jp
#define OPT_VIEW_POS_COUNT     2
#define OPT_VIEW_CHASE_LABELS  g_gtos_opt_chase_view_labels_jp
#define OPT_VIEW_VOL_LABELS    ((int *)s_opt_view_vol_labels)
#define OPTION_DRAW_VIEW_PAGE_PARAMS int screen, int x, int unused, int brightness, short *layout
#else
#define OPT_VIEW_OPTIONS_PTR   g_gtos_active_options_ptr
#define OPT_VIEW_HEADING       g_gtos_view_status_heading_str
#define OPT_VIEW_POS_LABELS    g_gtos_opt_view_pos_labels_west
#define OPT_VIEW_POS_COUNT     3
#define OPT_VIEW_CHASE_LABELS  g_gtos_opt_chase_view_labels_west
#define OPT_VIEW_VOL_LABELS    ((int *)s_opt_view_vol_labels)
#define OPTION_DRAW_VIEW_PAGE_PARAMS int screen, int x, int unused, int brightness, short *layout, int selected
#endif

void option_draw_view_page(OPTION_DRAW_VIEW_PAGE_PARAMS)
{
    struct Options **options = (struct Options **)OPT_VIEW_OPTIONS_PTR;

    font_set_face(FONT_FACE_12);
    font_set_tint(menu_palette_color(2, brightness >> 1));
    draw_spaced_text(screen, x - 141, layout[49] - 16, OPT_VIEW_HEADING, 0);
    OPT_CHOICE_ROW(screen, x, layout[49], OPT_VIEW_POS_LABELS, (*options)->view_position, OPT_VIEW_POS_COUNT, brightness, selected == 0);
    OPT_CHOICE_ROW(screen, x, layout[50], OPT_VIEW_CHASE_LABELS, (*options)->chase_view, 3, brightness, selected == 1);
    OPT_CHOICE_ROW(screen, x, layout[51], g_gtos_opt_on_off_labels, (*options)->course_map, 2, brightness, selected == 2);
    OPT_CHOICE_ROW(screen, x, layout[52], OPT_VIEW_VOL_LABELS, option_view_volume_index((*options)->view_volume), 3, brightness, selected == 3);
}


void draw_pad_config_title(int mode, int screen, int x, int y, int brightness)
{
    int color;
    char *title;

    font_set_face(FONT_FACE_24);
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


typedef struct PadProfile PadProfile;
void pad_config_draw_column(int ot, int col_x, int screen_y, int brightness, short *row_y, PadProfile *profile, int slot, int selected_row, int unused_edge_x, int edit_focus);
void negcon_calib_draw(int screen, int x, int y, int brightness, int choice, PadProfile *profile, int slot, int mode);

#if GT_LOCALE_US
#define OPT_MODE_FLAG g_gtos_option_subpage_active
#define OPT_DESCRIPTIONS g_gtos_us_ctrl_profiles_buf
#define OPT_PLAYER_LABELS (g_gtos_us_dpad_assign_hint + 65)
#elif GT_LOCALE_EU
struct LanguageOption {
    int id;
    char *label;
};
enum {
    OPTION_PAGE_PULSE_LANGUAGE = 3
};
#define OPT_MODE_FLAG g_gtos_option_subpage_active
#define OPT_DESCRIPTIONS g_gtos_eu_ctrl_profiles_buf
#define OPT_PLAYER_LABELS (g_gtos_eu_dpad_assign_hint + 65)
#else
#define OPT_MODE_FLAG (*(char *)&g_gtos_option_subpage_active)
#define OPT_DESCRIPTIONS ((unsigned char *)g_gtos_pad_cfg_profiles)
#endif
#define OPT_FIRST_CHOICE s_opt_analog_1p_menu.selected
#define OPT_SECOND_CHOICE s_opt_analog_2p_menu.selected
#define OPT_DEFAULT_CHOICE g_gtos_opt_ctrl_cfg_2p_menu.selected
#if GT_LOCALE_WEST
#define OPT_CALL_DRAW_GENERAL(scr, x_pos, y_pos, br, lay, sel) option_draw_general_page((scr), (x_pos), (y_pos), (br), (lay), (sel))
#define OPT_CALL_DRAW_VIEW(scr, x_pos, y_pos, br, lay, sel)    option_draw_view_page((scr), (x_pos), (y_pos), (br), (lay), (sel))
#define OPT_P1_LABEL        OPT_PLAYER_LABELS
#define OPT_P2_LABEL        (OPT_PLAYER_LABELS + 5)
#define OPT_DPAD_HINT_LABEL (OPT_PLAYER_LABELS - 65)
#else
#define OPT_CALL_DRAW_GENERAL(scr, x_pos, y_pos, br, lay, sel) option_draw_general_page((scr), (x_pos), (y_pos), (br), (lay))
#define OPT_CALL_DRAW_VIEW(scr, x_pos, y_pos, br, lay, sel)    option_draw_view_page((scr), (x_pos), (y_pos), (br), (lay))
#define OPT_P1_LABEL        k_gtos_jp_opt_player1_label
#define OPT_P2_LABEL        k_gtos_jp_opt_player2_label
#define OPT_DPAD_HINT_LABEL k_gtos_jp_opt_dpad_assign_hint
#endif

void option_draw_page(int mode, int screen, int x, int y, int state, int brightness)
{
    char *choice;
    short layout[76];

    switch (mode) {
#if GT_LOCALE_EU
    case 5:
        {
            int i, width;

            draw_pad_config_title(mode, screen, x, y, brightness);
            font_set_face(FONT_FACE_8);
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
        negcon_calib_draw(screen, x, y + 64, brightness, OPT_FIRST_CHOICE, OPT_DESCRIPTIONS, 0, OPT_MODE_FLAG);
        break;
    case 4:
        draw_pad_config_title(mode, screen, x, y, brightness);
        negcon_calib_draw(screen, x, y + 64, brightness, OPT_SECOND_CHOICE, OPT_DESCRIPTIONS + 41, 1, OPT_MODE_FLAG);
        break;
    case 0:
    case 1:
    case 2:
        choice = (char *)g_gtos_opt_page_menus[mode];
        draw_pad_config_title(mode, screen, x, y, brightness);
        switch (mode) {
        case 0:
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x - 130, y + 94, state, brightness, 1, (ScrollMenuLayout *)layout);
            OPT_CALL_DRAW_GENERAL(screen, x, y, brightness, layout, choice[1]);
            break;
        case 1:
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x - 130, y + 94, state, brightness, mode, (ScrollMenuLayout *)layout);
            OPT_CALL_DRAW_VIEW(screen, x, y, brightness, layout, choice[1]);
            break;
        case 2:
        default:
            font_set_face(FONT_FACE_12);
            font_set_tint(menu_palette_color(7, brightness >> 1));
            draw_spaced_text(screen, x - 140, y + 208, OPT_P1_LABEL, 0);
            {
                int offset = font_text_width_spaced(2, OPT_P2_LABEL, 0) - 140;
                draw_spaced_text(screen, x - offset, y + 208, OPT_P2_LABEL, 0);
            }
            font_set_face(FONT_FACE_8);
            if (OPT_MODE_FLAG == 1) {
                font_set_tint(menu_palette_color(2, brightness >> 1));
                draw_spaced_text(screen, x - (font_text_width_spaced(1, OPT_DPAD_HINT_LABEL, 0) >> 1), y + 44, OPT_DPAD_HINT_LABEL, 0);
            }
            scroll_menu_draw(screen + 4, (struct ScrollMenu *)choice, x, y + 45, state, brightness, 1, (ScrollMenuLayout *)layout);
            pad_config_draw_column(screen, x - PAD_CONFIG_COL_LEFT_X_OFF, y, brightness, layout, OPT_DESCRIPTIONS, 0, choice[1], x - 128, OPT_MODE_FLAG);
            pad_config_draw_column(screen, x + PAD_CONFIG_COL_RIGHT_X_OFF, y, brightness, layout, OPT_DESCRIPTIONS + 41, 1, OPT_DEFAULT_CHOICE, x + 128, OPT_MODE_FLAG);
            break;
        }
        break;
    }
}
#undef OPT_MODE_FLAG
#undef OPT_FIRST_CHOICE
#undef OPT_SECOND_CHOICE
#undef OPT_DEFAULT_CHOICE
#undef OPT_DESCRIPTIONS
#if GT_LOCALE_WEST
#undef OPT_PLAYER_LABELS
#endif

/* Option screen: draw handler; lays out the option menu, draws the shown pages and the window. */
/* Keep int g/b here: unsigned char parameters add an andi 0xff at the call site. */
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void option_draw_page(int mode, int screen, int x, int y, int state, int brightness);

static __inline__ void option_draw_screen_bg(int screen, int x, int y, int brightness)
{
#if GT_LOCALE_WEST
    int color;
    draw_menu_background(screen + 0x3e80, x, y, color, color, color);
#else
    draw_menu_background(screen + 0x3e80, x, y, brightness, brightness, brightness);
#endif
}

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
    option_draw_screen_bg(screen, x, y, brightness);
    return 0;
}

/* Entering the option screen: points the options at their place in the save data, resets the page carousel and starts its music. */

#if !GT_LOCALE_US
#if GT_LOCALE_EU
int music_track_title_eu(int);
#endif

/* Save RAM begins at elapsed_seconds, after the SPU handoff header. */
#define SAVE_OPTIONS_OFFSET (offsetof(GtosSpuState, view_volume) - offsetof(GtosSpuState, elapsed_seconds))

int option_screen_enter(void)
{
#if GT_LOCALE_EU
    int count;
    int i;
    OptionLabel *items;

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

#if GT_LOCALE_US
#if GT_LOCALE_US
struct MenuList;
struct MenuList;

int options_enter_us(void)
{
    *(char *)&g_gtos_option_subpage_active = 0;
    *(int *)&g_gtos_active_options_ptr = (int)g_gtos_us_options_struct_buf;
    menu_list_reset(&s_opt_page_carousel_hdr);
    shell_xa_play(7);
    return 0;
}
#endif
#endif
