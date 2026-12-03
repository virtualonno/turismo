/* Race HUD of the current game mode: replay label, transmission choice, the mode's own display. */
#include "game_mode.h"

extern signed char g_gtmain_prestart_gear_select;
extern unsigned char g_gtmain_active_event_kind;
int time_attack_draw(void);
void draw_license_overlay(void);
void draw_race_gap_banner(void);
void draw_transmission_choice_boxes(void);
void championship_draw(void);
void speed_test_draw(void);
int arcade_draw(void);
#if defined(VERSION_US) || defined(VERSION_EU)
extern void *g_gtmain_ot_cur_prio2_hud;
void draw_start_countdown(int ot, int y);
#endif
void draw_replay_label(void);

void draw_mode_race_hud(void)
{
    int choosing;
    unsigned char mode;

#ifdef VERSION_US
    draw_replay_label();
#elif defined(VERSION_EU)
    draw_replay_label();
#else
    draw_replay_label();
#endif
    choosing = g_gtmain_prestart_gear_select;
    if (choosing != 0) {
        draw_transmission_choice_boxes();
    }
    mode = g_gtmain_active_event_kind;
    switch (mode) {
    case GAME_MODE_ARCADE:
        arcade_draw();
        break;
    case GAME_MODE_TIME_TRIAL:
        time_attack_draw();
        break;
    case GAME_MODE_CHAMPIONSHIP:
        championship_draw();
        break;
    case GAME_MODE_LICENSE:
        draw_license_overlay();
        break;
    case GAME_MODE_SPECIAL_EVENT:
        speed_test_draw();
        break;
    case GAME_MODE_2P_BATTLE:
        draw_race_gap_banner();
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_start_countdown((int)g_gtmain_ot_cur_prio2_hud, 0x6e);
#endif
        break;
    }
}
