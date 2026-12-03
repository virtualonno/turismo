#include "pause_menu.h"
#include "player_pad.h"
#include "race_font.h"

extern char g_gtmain_pause_selected_idx;
extern char g_gtmain_pause_item_count;
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char *g_gtmain_pause_active_list_ptr;
#else
extern char **g_gtmain_pause_active_list_ptr;
#endif
extern int replay_mode;
extern unsigned char g_gtmain_session_exit_code;
extern char g_gtmain_pause_active;
void play_race_sfx(int sfx_id);

extern char g_gtmain_p1_pad_state[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_p2_pad_state[];
extern unsigned char g_gtmain_ghost_visibility_flag;
extern int g_gtmain_us_active_event_kind;
#ifdef VERSION_EU
int pause_check_pads_eu(void);
#else
int pause_check_pads_us(void);
#endif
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

void update_pause_menu(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned short trig;
    int v3;
    int v4;
    unsigned int v5;
    int v7;
    int v8;
    int v9;
    unsigned short x;
    int v10;
    unsigned short primaryMask, secondaryMask;

    PlayerPad *pad;
    PlayerPad *secondary_controller;

#ifdef VERSION_EU
    pause_check_pads_eu();
#else
    pause_check_pads_us();
#endif
    pad = (PlayerPad *)g_gtmain_p1_pad_state;
    secondary_controller = (PlayerPad *)g_gtmain_p2_pad_state;
    v5 = ((PlayerPad *)g_gtmain_p1_pad_state)->raw.trig;
    x = ((PlayerPad *)g_gtmain_p2_pad_state)->raw.trig;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        x = 0;
    }
    trig = v5 | x;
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
    v4 = g_gtmain_pause_active;
    if (v4 == 0) {
        return;
    }
    primaryMask = pad->raw.trig | pad->raw.rep;
    secondaryMask = secondary_controller->raw.trig | secondary_controller->raw.rep;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        secondaryMask = 0;
    }
    x = primaryMask | secondaryMask;
    v9 = x & 0x50;
    v7 = g_gtmain_pause_selected_idx;
    v8 = g_gtmain_pause_item_count;
    v3 = -1;
    switch (v9) {
    case PAUSE_PAD_UP:
        v7 -= 0x1;
        v3 = 0;
        if (v7 == -1) {
            v7 = v8 - 0x1;
        }
        break;
    case PAUSE_PAD_DOWN:
        ++v7;
        v3 = 0;
        if ((unsigned char)(v7 < v8) == 0) {
            v7 = 0;
        }
        break;
    }
    g_gtmain_pause_selected_idx = v7;
    v10 = g_gtmain_pause_active_list_ptr[v7];
    if (v3 >= 0) {
        play_race_sfx(v3);
        return;
    }
    if ((trig & 0x6000) != 0) {
        v3 = 4;
        switch (v10) {
        case PAUSE_ITEM_CONTINUE:
            g_gtmain_pause_active = 0;
            v3 = 2;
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
            v3 = 4;
            break;
        }
    }
    if (v3 < 0) {
        return;
    }
    play_race_sfx(v3);
#else
    unsigned int trig;
    int v3;
    int v4;
    unsigned short v5;
    unsigned short v6;
    int v7;
    int v8;
    int v9;
    int v10;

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
    v4 = g_gtmain_pause_active;
    if (v4 == 0) {
        return;
    }
    v5 = pad->raw.trig;
    v6 = pad->raw.rep;
    v7 = g_gtmain_pause_selected_idx;
    v8 = g_gtmain_pause_item_count;
    v9 = (v5 | v6) & 0x50;
    v3 = -1;
    switch (v9) {
    case PAUSE_PAD_UP:
        v7 -= 0x1;
        v3 = 0;
        if (v7 == -1) {
            v7 = v8 - 0x1;
        }
        break;
    case PAUSE_PAD_DOWN:
        ++v7;
        v3 = 0;
        if ((unsigned char)(v7 < v8) == 0) {
            v7 = 0;
        }
        break;
    }
    g_gtmain_pause_selected_idx = v7;
    if (v3 >= 0) {
        play_race_sfx(v3);
        return;
    }
    if ((trig & 0x6000) != 0) {
        v10 = *g_gtmain_pause_active_list_ptr[v7];
        v3 = 4;
        switch (v10) {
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
            v3 = 2;
            break;
        }
    }
    if (v3 < 0) {
        return;
    }
    play_race_sfx(v3);
#endif
}

/* Pause menu and Ghost setting. */

extern RECT g_gtmain_pause_menu_box;
extern short g_gtmain_finish_phase;
extern int g_gtmain_ot_cur_prio1_overlay;
extern char g_gtmain_pause_blink_frame;
#ifdef VERSION_WEST
extern char *g_gtmain_us_pause_label_table[8];
extern char g_gtmain_locale_text_bank_off_on[];
int crt_sprintf_gtos_alias(char *, const char *, ...);
#else
#endif
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);

void draw_pause_menu(void)
{
    RECT *box;
    short bounds[4];
#ifdef VERSION_WEST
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
#ifdef VERSION_WEST
    char *setting_text;
    int item;
#endif
    int text_width;
    int color;
    int blink_frame;
#ifdef VERSION_WEST
    int blink;
    char *out;
#endif

    if (g_gtmain_pause_active == 0) {
        return;
    }
    if (g_gtmain_finish_phase != 0) {
        return;
    }
    /* kept: holds &g_gtmain_pause_menu_box in a base register across field loads */
    __asm__("" : "=r"(box) : "0"(&g_gtmain_pause_menu_box));
    y = box->y;
    x = box->x;
    bounds[0] = x;
    bounds[1] = y;
    w = box->w;
    h = box->h;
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
#ifdef VERSION_WEST
        blink = blink_frame & 1;
        item = g_gtmain_pause_active_list_ptr[i];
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
        str = g_gtmain_pause_active_list_ptr[i] + 1;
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
