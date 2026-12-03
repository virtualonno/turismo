#include <sys/types.h>
#include <stdio.h>
#include "keyboard_input.h"
#include "result_menu.h"
#include "gtmain_internal.h"
#include "race_menu_root.h"
#include "scroll_menu.h"
#include "gt_screen_descriptor.h"
#include "record_entry.h"
/* Name-entry screen setup: an 11-character keyboard holding the last name
   entered for modes 3, 4, 5, 7 and 8, else a 3-character one. */
extern KbState name_entry_keyboard;

enum {
    NAME_ENTRY_MODE_3 = 3,
    NAME_ENTRY_MODE_4 = 4,
    NAME_ENTRY_MODE_5 = 5,
    NAME_ENTRY_MODE_7 = 7,
    NAME_ENTRY_MODE_8 = 8
};

int name_entry_init(void)
{
    struct ResultMenu *menu = &RESULT_MENU;

    switch (menu->mode) {
    case NAME_ENTRY_MODE_3:
    case NAME_ENTRY_MODE_4:
    case NAME_ENTRY_MODE_5:
    case NAME_ENTRY_MODE_7:
    case NAME_ENTRY_MODE_8:
        gtmain_keyboard_state_init(&name_entry_keyboard, 0xb, 0x80, menu->name);
        keyboard_set_text(&name_entry_keyboard, g_gtmain_player_name_entry_buf);
        break;
    default:
        gtmain_keyboard_state_init(&name_entry_keyboard, 3, 0, menu->name);
        break;
    }
    return 0;
}

extern struct GTScreenDescriptor result_screen;
extern struct GTScreenDescriptor name_entry_screen;
extern char g_gtmain_menu_work_area[];
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;
asm("\t.extern\tresult_screen, 28\n");
asm("\t.extern\tname_entry_screen, 28\n");

int race_menu_run_loop_eu(void);
int race_menu_run_loop(void);
void xa_init_stream_sector(void);
void xa_stop(int wait);

int arc_result_menu(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int mode, int theme_color, int give_machine)
{
    struct ResultMenu *p = (struct ResultMenu *)g_gtmain_menu_work_area;
    int i;
    int k;

    printf("arc result menu\n");
    p->new_record = new_record;
    p->rank = rank;
    p->lap_records = (char *)lap_records;
    p->total_records = (char *)total_records;
    p->color_cycle = 0;
    p->total = total;
    p->laps = (unsigned int *)laps;
    p->lap_count = lap_count;
    p->give_machine = give_machine;
    k = 8;
    for (i = 99; i >= 0; i--) {
        p->items[i].flags = k;
    }
    p->scroll.items = p->items;
    p->scroll.item_height = 13;
    p->scroll.align_flags = 0;
    p->scroll.item_gap = 2;
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
    p->car_yaw = 0xe00;
    p->laps_shown = 0;
    p->lap_slide = -1;
    p->total_slide = -1;
    p->rank_slide = -1;
    p->timer = 0;
    p->mode = mode;
    name_entry_screen.banner_palette = theme_color;
    result_screen.banner_palette = theme_color;
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector();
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
    return 0;
}

/* The race result screens' descriptors and the routines that open them: each makes its
   screen the menu's first and hands the run's records to arc_result_menu. */

int show_hifi_time_attack_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 6, 0x18, 0);
}

void show_arcade_race_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int give_machine)
{
    race_menu_set_initial_screen((int)&result_screen);
    arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 0, 0xc, give_machine);
}

int show_time_attack_result(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, rank, lap_records, total_records, laps, lap_count, total, 1, 0xd, 0);
}

int show_time_trial_result(int new_record, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, 0, lap_records, total_records, laps, lap_count, total, 7, 4, 0);
}

int show_hifi_time_trial_result(int new_record, int lap_records, int total_records, int laps, int lap_count, int total)
{
    race_menu_set_initial_screen((int)&result_screen);
    return arc_result_menu(new_record, 0, lap_records, total_records, laps, lap_count, total, 8, 0x18, 0);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_results_title[];
#else
extern char k_gtmain_str_result[];
#endif

int result_update(void);
int result_screen_draw(int ot, int origin_x, int origin_y, int menu_state, int fade);
int result_screen_init(void);
int menu_screen_noop(void);

struct GTScreenDescriptor result_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title,
#else
    k_gtmain_str_result,
#endif
    result_update,
    result_screen_draw,
    result_screen_init,
    menu_screen_noop,
    12,
};

int vs_result_update(void);
int vs_result_draw(int ot, int x, int y, int state, int brightness);
int vs_result_init(void);
struct GTScreenDescriptor vs_result_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title,
#else
    k_gtmain_str_result,
#endif
    vs_result_update, vs_result_draw, vs_result_init, menu_screen_noop, 14,
};

void show_vs_battle_result(int winner, int record, int time)
{
    race_menu_set_initial_screen((int)&vs_result_screen);
    arc_result_menu(winner, 0, record, record, (int)&time, 1, time, 2, 0xe, 0);
}

/* record is the event's best lap, qualify and final entries in that order. */
void show_championship_race_result(int new_record, int rank, int unused, int final, RecordEntry *record, int laps, int lap_count, int total, int give_machine)
{
    RecordEntry *race;

    if (final != 0) {
        printf("final\n");
        race = record + 2;
    } else {
        printf("qualify\n");
        race = record + 1;
    }
    race_menu_set_initial_screen((int)&result_screen);
    arc_result_menu(new_record, rank, (int)record, (int)race, laps, lap_count, total, 5, 0x17, give_machine);
}

int speed_test_result_update(void);
int speed_test_result_draw(int ot, int x, int y, int fb_y, int fade);
int speed_test_result_init(void);
struct GTScreenDescriptor speed_test_results_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title,
#else
    k_gtmain_str_result,
#endif
    speed_test_result_update, speed_test_result_draw, speed_test_result_init, menu_screen_noop, 22,
};
/* kept: speed_test_result_init stores the title through this scalar alias; through the field,
   GCC holds the field's address in a register across both stores. */
asm("\t.globl g_gtmain_speed_test_result_title_ptr\ng_gtmain_speed_test_result_title_ptr = speed_test_results_screen + 4\n");

int name_entry_update(void);
int name_entry_draw(int, int, int, int, int);
struct GTScreenDescriptor name_entry_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_results_title + 0x22,
#else
    k_gtmain_str_enter_your_name,
#endif
    name_entry_update,
    name_entry_draw,
    name_entry_init, menu_screen_noop, 12,
};
