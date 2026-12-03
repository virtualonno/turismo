#include <stdio.h>
#include "race_menu_root.h"
#include "quick_menu.h"
#include "gtmain_internal.h"
#include "menu.h"
#include "gt_screen_descriptor.h"
/* The quick menu run before and after a race: sets up its state, runs the screen stack and returns the choice. */

asm("\t.extern\tg_gtmain_quick_menu_state, 20\n");
extern char g_gtmain_menu_root_screen_desc[];

void race_menu_set_initial_screen();
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west(void);
#else
void xa_init_stream_sector(void);
#endif
void xa_stop(int);
#ifdef VERSION_EU
int race_menu_run_loop_eu(void);
#else
int race_menu_run_loop(void);
#endif

int quick_menu_run(struct GTScreenDescriptor *screen, int can_replay, struct ScrollMenu *menu, char *actions, int kind)
{
    g_gtmain_quick_menu_state.menu = menu;
    g_gtmain_quick_menu_state.actions = actions;
    g_gtmain_quick_menu_state.can_replay = can_replay;
    g_gtmain_quick_menu_state.car_yaw = 0xe00;
    g_gtmain_quick_menu_state.show_car = 0;
    g_gtmain_quick_menu_state.kind = kind;
    g_gtmain_quick_menu_state.course = g_gtmain_course_ranking_idx;
    race_menu_set_initial_screen(screen);
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, (struct GTScreenDescriptor *)g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
    printf("---- quick end ( ret = %d ) -----\n", g_gtmain_quick_menu_state.result);
    return g_gtmain_quick_menu_state.result;
}

/* The GT HiFi quick menu. */
extern struct GTScreenDescriptor g_gtmain_qm_gt_hifi_screen;

int quick_menu_gt_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_gt_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 9);
}

/* The Arcade HiFi quick menu. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_arcade_hifi_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_arcade_hifi_screen;
#endif

int quick_menu_arcade_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_arcade_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 8);
}

extern char k_gtmain_qm_single_race_actions[];
extern struct GTScreenDescriptor g_gtmain_qm_single_race_screen;

int quick_menu_single_race(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_single_race_screen, can_replay, (int)&g_gtmain_qm_single_race_menu, (int)k_gtmain_qm_single_race_actions, 3);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_attack_screen;

int quick_menu_time_attack(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_time_attack_screen, can_replay, (int)&g_gtmain_qm_time_attack_menu, (int)k_gtmain_qm_time_attack_actions, 4);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_time_attack_start_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_time_attack_start_screen;
#endif

int quick_menu_time_attack_start(void)
{
    return quick_menu_run((int)&g_gtmain_qm_time_attack_start_screen, 0, (int)&g_gtmain_qm_start_menu, (int)k_gtmain_qm_start_actions, 4);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_trial_screen;

int quick_menu_time_trial(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_time_trial_screen, can_replay, (int)&g_gtmain_qm_time_attack_menu, (int)k_gtmain_qm_time_attack_actions, 7);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_time_trial_start_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_time_trial_start_screen;
#endif

int quick_menu_time_trial_start(void)
{
    return quick_menu_run((int)&g_gtmain_qm_time_trial_start_screen, 0, (int)&g_gtmain_qm_start_menu, (int)k_gtmain_qm_start_actions, 7);
}

extern char k_gtmain_qm_2p_battle_actions[];
extern struct GTScreenDescriptor g_gtmain_qm_2p_vs_screen;

int quick_menu_2p_battle(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_2p_vs_screen, can_replay, (int)&g_gtmain_qm_2p_vs_menu, (int)k_gtmain_qm_2p_battle_actions, 5);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_championship_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_championship_screen;
#endif

int quick_menu_championship(int can_replay, int has_next_session)
{
    *(char *)&g_gtmain_quick_menu_next_session_flag = has_next_session;
    return quick_menu_run((int)&g_gtmain_qm_championship_screen, can_replay, (int)&g_gtmain_qm_championship_menu, 0, 6);
}

extern char k_gtmain_qm_challenge_actions[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_challenge_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_challenge_screen;
#endif
extern int g_gtmain_qm_challenge_title_ptr;
extern int g_gtmain_challenge_records_title_ptr;

int quick_menu_challenge(int can_replay, int kind, int title, int records_title)
{
    g_gtmain_qm_challenge_title_ptr = title;
    g_gtmain_challenge_records_title_ptr = records_title;
    return quick_menu_run((int)&g_gtmain_qm_challenge_screen, can_replay, (int)&g_gtmain_qm_challenge_menu, (int)k_gtmain_qm_challenge_actions, kind);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_0_400m_challenge[];
extern char k_gtmain_str_0_400m_records[];
#endif

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_us_str_challenge_400m, (int)(g_gtmain_us_str_challenge_400m + 66));
}
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_eu_str_challenge_400m, (int)(g_gtmain_eu_str_challenge_400m + 66));
}
#else
int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)k_gtmain_str_0_400m_challenge, (int)k_gtmain_str_0_400m_records);
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_0_1000m_challenge[];
extern char k_gtmain_str_0_1000m_records[];
#endif

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_us_str_challenge_1000m, (int)(g_gtmain_us_str_challenge_1000m + 68));
}
#else
#ifdef VERSION_EU
extern char g_gtmain_eu_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_eu_str_challenge_1000m, (int)(g_gtmain_eu_str_challenge_1000m + 68));
}
#else
int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)k_gtmain_str_0_1000m_challenge, (int)k_gtmain_str_0_1000m_records);
}
#endif
#endif


#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
extern char g_gtmain_str_challenge_max_speed_or_eu_rpm[];
#else
extern char g_gtmain_eu_str_challenge_max_speed[];
#endif
#else
extern char g_gtmain_max_speed_challenge_str[];
extern char k_gtmain_str_max_speed_records[];
#endif

int max_speed_menu(int can_replay)
{
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_str_challenge_max_speed_or_eu_rpm, (int)(g_gtmain_str_challenge_max_speed_or_eu_rpm + 70));
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_eu_str_challenge_max_speed, (int)(g_gtmain_eu_str_challenge_max_speed + 70));
#endif
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_max_speed_challenge_str, (int)k_gtmain_str_max_speed_records);
#endif
}
