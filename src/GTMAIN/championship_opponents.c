#include "gtmain_internal.h"
#include "championship_stage.h"
#include "course_indices.h"

extern int g_gtmain_champ_event_opponents_view;

void setup_championship_opponents(void)
{
    unsigned short packed = *(unsigned short *)&g_gtmain_player_car_records;
    int low = (packed & 0xfff) - 1;
    unsigned int index = *(unsigned char *)&g_gtmain_active_series_or_license_class;

    generate_opponent_lineup(*(int *)((int)&g_gtmain_champ_event_opponents_view + index * 24), 5, low, packed >> 12);
}

extern struct S24 g_gtmain_champ_event_times_view[];

int championship_qualifying_target(void)
{
    int i = g_gtmain_active_series_or_license_class;
    int j = g_gtmain_active_round_or_license_test;
    return g_gtmain_champ_event_times_view[i].a[j];
}

int championship_has_next_course(void)
{
    int event = g_gtmain_active_series_or_license_class;
    int course = g_gtmain_active_round_or_license_test;
    return g_gtmain_champ_event_table[event].a[course + 1] != 0;
}

/* Course and race settings for each stage of a championship round. */

extern int g_gtmain_is_single_race_flag;
extern signed char g_gtmain_pit_menu_stage_flag;
extern short g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern int g_gtmain_active_stage_phase;
extern unsigned char g_gtmain_active_series_or_license_class;
extern unsigned char g_gtmain_active_round_or_license_test;

struct ChampionshipEvent {
    char **courses;
    int before_lap_limit_padding[4];
    unsigned short lap_limit;
};

extern struct S24 g_gtmain_champ_event_table[];

void reset_loaded_cars(void);
int find_course_by_name(char *name);

int setup_championship_stage(int stage)
{
    struct ChampionshipEvent *event = &((struct ChampionshipEvent *)g_gtmain_champ_event_table)[g_gtmain_active_series_or_license_class];
    int index;

    *(unsigned char *)&g_gtmain_is_single_race_flag = event->courses[1] == 0;
    if (event->courses[g_gtmain_active_round_or_license_test] == 0)
        return 1;

    index = find_course_by_name(event->courses[g_gtmain_active_round_or_license_test]);
    if (index < 0)
        index = 0;
    else
        find_arcade_course_index(index);

    g_gtmain_pit_menu_stage_flag = 0;
    current_course = index;
    *(unsigned char *)&g_gtmain_active_stage_phase = stage;
    switch (stage) {
    case CHAMP_STAGE_QUALIFY:
        g_gtmain_configured_car_count = 1;
        g_gtmain_race_lap_limit = 1;
        break;
    case CHAMP_STAGE_FINAL:
        reset_loaded_cars();
        g_gtmain_configured_car_count = 6;
        g_gtmain_race_lap_limit = event->lap_limit;
        break;
    case CHAMP_STAGE_PIT_MENU:
        g_gtmain_pit_menu_stage_flag = 1;
        g_gtmain_configured_car_count = 1;
        g_gtmain_race_lap_limit = 0;
        break;
    }
    return 0;
}
