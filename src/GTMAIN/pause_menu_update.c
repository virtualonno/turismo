#include "pause_menu.h"
#include "player_pad.h"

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
