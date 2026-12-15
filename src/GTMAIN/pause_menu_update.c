#include "gt_config.h"
#include "gtmain_internal.h"
#include "pause_menu.h"
#include "player_pad.h"
#include "race_font.h"

extern void *g_gtmain_pause_active_list_ptr;

#if GT_LOCALE_WEST
int pause_check_pads(void);
#endif
enum {
    PAUSE_PAD_UP = 0x10,
    PAUSE_PAD_DOWN = 0x40
};

enum {
    PAUSE_ITEM_CONTINUE = 1,
    PAUSE_ITEM_RESTART = 2,
    PAUSE_ITEM_EXIT = 3,
    PAUSE_ITEM_QUIT_RACE = 4,
    PAUSE_ITEM_RETIRE = 5,
    PAUSE_ITEM_REPLAY_EXIT = 6
};

enum {
    PAUSE_JP_ITEM_EXIT = 0x3c,
    PAUSE_JP_ITEM_QUIT = 0x3e,
    PAUSE_JP_ITEM_RESTART = 0x50,
    PAUSE_JP_ITEM_REPLAY_EXIT = 0x53
};

/* Polls P1 (and P2 in 2P battle) start/D-pad/confirm inputs to toggle pause, cycle menu entries, flip ghost visibility, or set session exit codes. */
void update_pause_menu(void)
{
#if GT_LOCALE_WEST
    unsigned short trig;
    int sfx_id;
    int pause_active;
    unsigned int p1_trig;
    int selected_idx;
    int item_count;
    int dpad_dir;
    unsigned short x;
    int item_id;
    unsigned short primaryMask, secondaryMask;

    PlayerPad *pad;
    PlayerPad *secondary_controller;

    pause_check_pads();
    pad = (PlayerPad *)g_gtmain_p1_pad_state;
    secondary_controller = (PlayerPad *)g_gtmain_p2_pad_state;
    p1_trig = ((PlayerPad *)g_gtmain_p1_pad_state)->raw.trig;
    x = ((PlayerPad *)g_gtmain_p2_pad_state)->raw.trig;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        x = 0;
    }
    trig = p1_trig | x;
    if ((trig & 1) != 0) {
        g_gtmain_ghost_visibility_flag = g_gtmain_ghost_visibility_flag == 0;
    }
    if ((trig & 8) != 0) {
        if (replay_mode == 1) {
            *(char *)&g_gtmain_session_exit_code = 4;
        }
        g_gtmain_pause_active = g_gtmain_pause_active == 0;
        play_race_sfx(2);
        return;
    }
    pause_active = g_gtmain_pause_active;
    if (pause_active == 0) {
        return;
    }
    primaryMask = pad->raw.trig | pad->raw.rep;
    secondaryMask = secondary_controller->raw.trig | secondary_controller->raw.rep;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        secondaryMask = 0;
    }
    x = primaryMask | secondaryMask;
    dpad_dir = x & 0x50;
    selected_idx = g_gtmain_pause_selected_idx;
    item_count = g_gtmain_pause_item_count;
    sfx_id = -1;
    switch (dpad_dir) {
    case PAUSE_PAD_UP:
        selected_idx -= 0x1;
        sfx_id = 0;
        if (selected_idx == -1) {
            selected_idx = item_count - 0x1;
        }
        break;
    case PAUSE_PAD_DOWN:
        ++selected_idx;
        sfx_id = 0;
        if ((unsigned char)(selected_idx < item_count) == 0) {
            selected_idx = 0;
        }
        break;
    }
    g_gtmain_pause_selected_idx = selected_idx;
    item_id = ((unsigned char *)g_gtmain_pause_active_list_ptr)[selected_idx];
    if (sfx_id >= 0) {
        play_race_sfx(sfx_id);
        return;
    }
    if ((trig & 0x6000) != 0) {
        sfx_id = 4;
        switch (item_id) {
        case PAUSE_ITEM_CONTINUE:
            g_gtmain_pause_active = 0;
            sfx_id = 2;
            break;
        case PAUSE_ITEM_EXIT:
            *(char *)&g_gtmain_session_exit_code = 4;
            break;
        case PAUSE_ITEM_QUIT_RACE:
        case PAUSE_ITEM_RETIRE:
            *(char *)&g_gtmain_session_exit_code = 1;
            break;
        case PAUSE_ITEM_RESTART:
            *(char *)&g_gtmain_session_exit_code = 5;
            break;
        case PAUSE_ITEM_REPLAY_EXIT:
            *(char *)&g_gtmain_session_exit_code = 7;
            break;
        case PAUSE_ITEM_GHOST:
            g_gtmain_ghost_visibility_flag = g_gtmain_ghost_visibility_flag == 0;
            sfx_id = 4;
            break;
        }
    }
    if (sfx_id < 0) {
        return;
    }
    play_race_sfx(sfx_id);
#else
    unsigned int trig;
    int sfx_id;
    int pause_active;
    unsigned short pad_trig;
    unsigned short pad_rep;
    int selected_idx;
    int item_count;
    int dpad_dir;
    int item_code;

    PlayerPad *pad = (PlayerPad *)g_gtmain_p1_pad_state;

    trig = ((PlayerPad *)g_gtmain_p1_pad_state)->raw.trig;
    if ((trig & 8) != 0) {
        if (replay_mode == 1) {
            *(char *)&g_gtmain_session_exit_code = 4;
        }
        g_gtmain_pause_active = g_gtmain_pause_active == 0;
        play_race_sfx(2);
        return;
    }
    pause_active = g_gtmain_pause_active;
    if (pause_active == 0) {
        return;
    }
    pad_trig = pad->raw.trig;
    pad_rep = pad->raw.rep;
    selected_idx = g_gtmain_pause_selected_idx;
    item_count = g_gtmain_pause_item_count;
    dpad_dir = (pad_trig | pad_rep) & 0x50;
    sfx_id = -1;
    switch (dpad_dir) {
    case PAUSE_PAD_UP:
        selected_idx -= 0x1;
        sfx_id = 0;
        if (selected_idx == -1) {
            selected_idx = item_count - 0x1;
        }
        break;
    case PAUSE_PAD_DOWN:
        ++selected_idx;
        sfx_id = 0;
        if ((unsigned char)(selected_idx < item_count) == 0) {
            selected_idx = 0;
        }
        break;
    }
    g_gtmain_pause_selected_idx = selected_idx;
    if (sfx_id >= 0) {
        play_race_sfx(sfx_id);
        return;
    }
    if ((trig & 0x6000) != 0) {
        item_code = *((char **)g_gtmain_pause_active_list_ptr)[selected_idx];
        sfx_id = 4;
        switch (item_code) {
        case PAUSE_JP_ITEM_EXIT:
            *(char *)&g_gtmain_session_exit_code = 4;
            break;
        case PAUSE_JP_ITEM_QUIT:
            *(char *)&g_gtmain_session_exit_code = 1;
            break;
        case PAUSE_JP_ITEM_RESTART:
            *(char *)&g_gtmain_session_exit_code = 5;
            break;
        case PAUSE_JP_ITEM_REPLAY_EXIT:
            *(char *)&g_gtmain_session_exit_code = 7;
            break;
        default:
            g_gtmain_pause_active = 0;
            sfx_id = 2;
            break;
        }
    }
    if (sfx_id < 0) {
        return;
    }
    play_race_sfx(sfx_id);
#endif
}

/* Pause menu and Ghost setting. */

extern RECT g_gtmain_pause_menu_box;
extern char g_gtmain_pause_blink_frame;
#if GT_LOCALE_WEST
extern char *g_gtmain_us_pause_label_table[8];
int crt_sprintf_gtos_alias(char *, const char *, ...);
#endif
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);
void *add_tpage_prim(void *ot, unsigned short tpage);

void draw_pause_menu(void)
{
    short bounds[4];
#if GT_LOCALE_WEST
    char buf[256];
#endif
    int x;
    int y;
    int w;
    int h;
    int prim;
    int i;
    int count;
    int selected;
    char *str;
#if GT_LOCALE_WEST
    char *setting_text;
    int item;
#endif
    int text_width;
    int color;
    int blink_frame;
#if GT_LOCALE_WEST
    int blink;
    char *out;
#endif

    if (g_gtmain_pause_active == 0) {
        return;
    }
    if (g_gtmain_finish_phase != 0) {
        return;
    }
    x = g_gtmain_pause_menu_box.x;
    y = g_gtmain_pause_menu_box.y;
    bounds[0] = x;
    bounds[1] = y;
    w = g_gtmain_pause_menu_box.w;
    h = g_gtmain_pause_menu_box.h;
    bounds[2] = x + w;
    bounds[3] = y + h;
    prim = g_gtmain_ot_cur_prio1_overlay;
    prim = add_tpage_prim(prim, 64);
    prim = draw_rect_poly(prim, bounds, 0x2606060);
    font_set_face(RACE_FONT_8);
    y += 3;
    blink_frame = g_gtmain_pause_blink_frame++;
    count = g_gtmain_pause_item_count;
    selected = g_gtmain_pause_selected_idx;
    for (i = 0; i < count; i++) {
#if GT_LOCALE_WEST
        blink = blink_frame & 1;
        item = ((unsigned char *)g_gtmain_pause_active_list_ptr)[i];
        str = g_gtmain_us_pause_label_table[item];
        color = 0x808080;
        /* preserves buf base pointer reload inside the pause item loop */
        out = buf;
        if (blink && i == selected) {
            color = 0x80;
        }
        font_set_tint(color);
        if (item == PAUSE_ITEM_GHOST) {
            setting_text = g_gtmain_locale_text_bank_off_on + 5;
            if (g_gtmain_ghost_visibility_flag) {
                setting_text = g_gtmain_locale_text_bank_off_on;
            }
            crt_sprintf_gtos_alias(out, "%s %s", str, setting_text);
            str = buf;
            font_string_width(RACE_FONT_8, str);
        }
        text_width = font_string_width(RACE_FONT_8, str);
#else
        str = ((char **)g_gtmain_pause_active_list_ptr)[i] + 1;
        text_width = font_string_width(RACE_FONT_8, str);
        color = 0x808080;
        if ((blink_frame & 1) && i == selected) {
            color = 0x80;
        }
        font_set_tint(color);
#endif
        font_print_string(prim, x + ((w - text_width) >> 1), y, str);
        y += 10;
    }
}
