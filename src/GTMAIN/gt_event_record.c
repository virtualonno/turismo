#include "gtmain_internal.h"

typedef struct {
    char **courses;
    int *purse;
    int *target_times;
    char **opponents;
    char **prize_cars;
    int laps;
} ChampionshipEvent;

extern int g_gtmain_sunday_cup_purse[];
extern char *g_gtmain_sunday_cup_opponent_cars[];
extern char *g_gtmain_champ_prize_car_table[];
extern char *g_gtmain_clubman_cup_courses[];
extern int g_gtmain_clubman_cup_purse[];
extern char *g_gtmain_clubman_cup_opponent_cars[];
extern char *g_gtmain_gt_cup_courses[];
extern int g_gtmain_gt_cup_purse[];
extern char *g_gtmain_gt_cup_opponent_cars[];
extern char *g_gtmain_world_enduro_spot_courses[];
extern int g_gtmain_world_cup_purse[];
extern char *g_gtmain_world_cup_opponent_cars[];
extern char *g_gtmain_tuned_cup_courses[];
extern int g_gtmain_tuned_cup_purse[];
extern char *g_gtmain_tuned_cup_opponent_cars[];
extern char *g_gtmain_normal_cup_courses[];
extern int g_gtmain_normal_cup_purse[];
extern char *g_gtmain_normal_cup_opponent_cars[];
extern char *g_gtmain_lightweight_cup_courses[];
extern int g_gtmain_lightweight_cup_purse[];
extern char *g_gtmain_lightweight_cup_cars[];
extern char *g_gtmain_ff_cup_courses[];
extern int g_gtmain_ff_cup_purse[];
extern char *g_gtmain_ff_cup_opponent_cars[];
extern char *g_gtmain_fr_cup_courses[];
extern int g_gtmain_fr_cup_purse[];
extern char *g_gtmain_fr_cup_opponent_cars[];
extern char *g_gtmain_4wd_cup_courses[];
extern int g_gtmain_4wd_cup_purse[];
extern char *g_gtmain_4wd_cup_opponent_cars[];
extern int g_gtmain_spot_race_1_purse[];
extern char *g_gtmain_arcade_class_b_cars[];
extern int g_gtmain_spot_race_2_purse[];
extern int g_gtmain_spot_race_3_purse[];
extern char *g_gtmain_arcade_class_c_cars[];
extern int g_gtmain_spot_race_4_purse[];
extern char *g_gtmain_arcade_class_a_cars[];
extern int g_gtmain_spot_race_5_purse[];
extern char *g_gtmain_megaspeed_sunday_courses[8];
extern int g_gtmain_mega_speed_cup_purse[];
extern char *g_gtmain_mega_speed_opponent_cars[];
extern char *g_gtmain_us_jp_cup_courses[];
extern int g_gtmain_us_jp_cup_purse[];
extern char *g_gtmain_us_jp_cup_opponent_cars[];
extern char *g_gtmain_uk_jp_cup_courses[];
extern int g_gtmain_uk_jp_cup_purse[];
extern char *g_gtmain_uk_jp_cup_opponent_cars[];
extern char *g_gtmain_uk_us_cup_courses[];
extern int g_gtmain_uk_us_cup_purse[];
extern char *g_gtmain_uk_us_cup_opponent_cars[];
extern int g_gtmain_gv300_enduro_purse[];
extern char *g_gtmain_gv300_enduro_cars[];
extern int g_gtmain_ssr11_enduro_purses[];
extern char *g_gtmain_ssr11_enduro_cars[];

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_ff_cup_target_times[3] = { 86030, 73670, 134866 };
#else
int g_gtmain_ff_cup_target_times[3] = { 87052, 75320, 137087 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_fr_cup_target_times[3] = { 72579, 83398, 120292 };
#else
int g_gtmain_fr_cup_target_times[3] = { 72200, 82745, 120184 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_4wd_cup_target_times[3] = { 92799, 116627, 86861 };
#else
int g_gtmain_4wd_cup_target_times[3] = { 94733, 119794, 89661 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_normal_cup_target_times[5] = { 57427, 105212, 57097, 73712, 116744 };
#else
int g_gtmain_normal_cup_target_times[5] = { 57765, 106231, 51103, 74112, 118242 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_tuned_cup_target_times[5] = { 41634, 75375, 60370, 87368, 136110 };
#else
int g_gtmain_tuned_cup_target_times[5] = { 42404, 76176, 62814, 88572, 139284 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_lightweight_cup_target_times[3] = { 40648, 57888, 84116 };
#else
int g_gtmain_lightweight_cup_target_times[3] = { 40918, 60723, 85712 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_us_jp_cup_target_times[5] = { 82830, 79135, 55870, 62135, 116100 };
#else
int g_gtmain_us_jp_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_uk_jp_cup_target_times[5] = { 83601, 80237, 56841, 63588, 116171 };
#else
int g_gtmain_uk_jp_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_uk_us_cup_target_times[5] = { 82831, 79135, 56841, 63991, 116100 };
#else
int g_gtmain_uk_us_cup_target_times[5] = { 80949, 79176, 56165, 62595, 112730 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_mega_speed_target_times[3] = { 54700, 62115, 55969 };
#else
int g_gtmain_mega_speed_target_times[3] = { 54625, 62070, 55714 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_sunday_cup_target_times[3] = { 45760, 74434, 83068 };
#else
int g_gtmain_sunday_cup_target_times[3] = { 41926, 73768, 79156 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_clubman_cup_target_times[3] = { 81918, 56996, 93163 };
#else
int g_gtmain_clubman_cup_target_times[3] = { 80611, 57576, 93433 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_gt_cup_target_times[4] = { 110025, 75621, 82872, 86853 };
#else
int g_gtmain_gt_cup_target_times[4] = { 110937, 76345, 84388, 86632 };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmain_world_enduro_spot_times[14] = {
    54315, 80830, 101611, 77239, 70114, 112595, 104477, 116439,
    120448, 72393, 78750, 45560, 101287, 95039,
};
#else
int g_gtmain_world_enduro_spot_times[14] = {
    54284, 80907, 100389, 78194, 69579, 112728, 102334, 112728,
    118242, 74482, 81167, 44727, 98977, 95234,
};
#endif

static ChampionshipEvent champ_events[22] = {
    {
        &g_gtmain_megaspeed_sunday_courses[4],
        g_gtmain_sunday_cup_purse,
        g_gtmain_sunday_cup_target_times,
        g_gtmain_sunday_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[34],
        2,
    },
    {
        g_gtmain_clubman_cup_courses,
        g_gtmain_clubman_cup_purse,
        g_gtmain_clubman_cup_target_times,
        g_gtmain_clubman_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[36],
        2,
    },
    {
        g_gtmain_gt_cup_courses,
        g_gtmain_gt_cup_purse,
        g_gtmain_gt_cup_target_times,
        g_gtmain_gt_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[38],
        3,
    },
    {
        g_gtmain_world_enduro_spot_courses,
        g_gtmain_world_cup_purse,
        g_gtmain_world_enduro_spot_times,
        g_gtmain_world_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[40],
        3,
    },
    {
        g_gtmain_tuned_cup_courses,
        g_gtmain_tuned_cup_purse,
        g_gtmain_tuned_cup_target_times,
        g_gtmain_tuned_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[16],
        5,
    },
    {
        g_gtmain_normal_cup_courses,
        g_gtmain_normal_cup_purse,
        g_gtmain_normal_cup_target_times,
        g_gtmain_normal_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[13],
        5,
    },
    {
        g_gtmain_lightweight_cup_courses,
        g_gtmain_lightweight_cup_purse,
        g_gtmain_lightweight_cup_target_times,
        g_gtmain_lightweight_cup_cars,
        &g_gtmain_champ_prize_car_table[19],
        2,
    },
    {
        g_gtmain_ff_cup_courses,
        g_gtmain_ff_cup_purse,
        g_gtmain_ff_cup_target_times,
        g_gtmain_ff_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[4],
        2,
    },
    {
        g_gtmain_fr_cup_courses,
        g_gtmain_fr_cup_purse,
        g_gtmain_fr_cup_target_times,
        g_gtmain_fr_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[7],
        2,
    },
    {
        g_gtmain_4wd_cup_courses,
        g_gtmain_4wd_cup_purse,
        g_gtmain_4wd_cup_target_times,
        g_gtmain_4wd_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[10],
        2,
    },
    {
        &g_gtmain_world_enduro_spot_courses[13],
        g_gtmain_spot_race_1_purse,
        &g_gtmain_world_enduro_spot_times[9],
        g_gtmain_arcade_class_b_cars,
        0,
        2,
    },
    {
        &g_gtmain_world_enduro_spot_courses[15],
        g_gtmain_spot_race_2_purse,
        &g_gtmain_world_enduro_spot_times[10],
        g_gtmain_arcade_class_b_cars,
        0,
        2,
    },
    {
        &g_gtmain_world_enduro_spot_courses[17],
        g_gtmain_spot_race_3_purse,
        &g_gtmain_world_enduro_spot_times[11],
        g_gtmain_arcade_class_c_cars,
        0,
        2,
    },
    {
        &g_gtmain_world_enduro_spot_courses[19],
        g_gtmain_spot_race_4_purse,
        &g_gtmain_world_enduro_spot_times[12],
        g_gtmain_arcade_class_a_cars,
        0,
        2,
    },
    {
        &g_gtmain_world_enduro_spot_courses[21],
        g_gtmain_spot_race_5_purse,
        &g_gtmain_world_enduro_spot_times[13],
        g_gtmain_arcade_class_c_cars,
        0,
        2,
    },
    {
        g_gtmain_megaspeed_sunday_courses,
        g_gtmain_mega_speed_cup_purse,
        g_gtmain_mega_speed_target_times,
        g_gtmain_mega_speed_opponent_cars,
        &g_gtmain_champ_prize_car_table[31],
        2,
    },
    {
        g_gtmain_us_jp_cup_courses,
        g_gtmain_us_jp_cup_purse,
        g_gtmain_us_jp_cup_target_times,
        g_gtmain_us_jp_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[22],
        3,
    },
    {
        g_gtmain_uk_jp_cup_courses,
        g_gtmain_uk_jp_cup_purse,
        g_gtmain_uk_jp_cup_target_times,
        g_gtmain_uk_jp_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[25],
        3,
    },
    {
        g_gtmain_uk_us_cup_courses,
        g_gtmain_uk_us_cup_purse,
        g_gtmain_uk_us_cup_target_times,
        g_gtmain_uk_us_cup_opponent_cars,
        &g_gtmain_champ_prize_car_table[28],
        3,
    },
    {
        &g_gtmain_world_enduro_spot_courses[7],
        g_gtmain_gv300_enduro_purse,
        &g_gtmain_world_enduro_spot_times[6],
        g_gtmain_gv300_enduro_cars,
        &g_gtmain_champ_prize_car_table[41],
        60,
    },
    {
        &g_gtmain_world_enduro_spot_courses[9],
        g_gtmain_ssr11_enduro_purses,
        &g_gtmain_world_enduro_spot_times[7],
        g_gtmain_ssr11_enduro_cars,
        &g_gtmain_champ_prize_car_table[43],
        30,
    },
    {
        &g_gtmain_world_enduro_spot_courses[11],
        &g_gtmain_ssr11_enduro_purses[9],
        &g_gtmain_world_enduro_spot_times[8],
#if defined(VERSION_US) || defined(VERSION_EU)
        &g_gtmain_ssr11_enduro_cars[13],
#else
        &g_gtmain_ssr11_enduro_cars[14],
#endif
        &g_gtmain_champ_prize_car_table[45],
        30,
    },
};

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_eu_hud_locale_text_bank[];
const char *speed_test_titles[3] = { g_gtmain_eu_hud_locale_text_bank + 0x1c, g_gtmain_eu_hud_locale_text_bank + 0x15, g_gtmain_eu_hud_locale_text_bank + 0x183 };
#else
extern const char k_gtmain_speed_test_400m_label[], k_gtmain_speed_test_1000m_label[], k_gtmain_speed_test_max_label[];
const char *speed_test_titles[3] = { k_gtmain_speed_test_400m_label, k_gtmain_speed_test_1000m_label, k_gtmain_speed_test_max_label };
#endif

int g_gtmain_active_vis_block_idx = 0;


asm("\t.globl g_gtmain_champ_event_table\ng_gtmain_champ_event_table = champ_events\n"
    "\t.globl g_gtmain_champ_event_purses\ng_gtmain_champ_event_purses = champ_events + 4\n"
    "\t.globl g_gtmain_champ_event_times_view\ng_gtmain_champ_event_times_view = champ_events + 8\n"
    "\t.globl g_gtmain_champ_event_opponents_view\ng_gtmain_champ_event_opponents_view = champ_events + 12\n");

#include "record_entry.h"
#include "gtmain_internal.h"

enum GtLeagueEvent {
    GT_EVENT_SUNDAY_CUP,
    GT_EVENT_CLUBMAN_CUP,
    GT_EVENT_GT_CUP,
    GT_EVENT_GT_WORLD_CUP,
    GT_EVENT_TUNED_CUP,
    GT_EVENT_NORMAL_CUP,
    GT_EVENT_LIGHTWEIGHT_CUP,
    GT_EVENT_FF_CUP,
    GT_EVENT_FR_CUP,
    GT_EVENT_4WD_CUP,
    GT_EVENT_SPOT_RACE_1,
    GT_EVENT_SPOT_RACE_2,
    GT_EVENT_SPOT_RACE_3,
    GT_EVENT_SPOT_RACE_4,
    GT_EVENT_SPOT_RACE_5,
    GT_EVENT_MEGA_SPEED_CUP,
    GT_EVENT_US_VS_JP,
    GT_EVENT_UK_VS_JP,
    GT_EVENT_UK_VS_US,
    GT_EVENT_GV300_ENDURO,
    GT_EVENT_SSR11_ENDURO_1,
    GT_EVENT_SSR11_ENDURO_2
};

typedef struct {
    RecordEntry entries[3];
} RaceRecord;

typedef struct {
    unsigned char prefix[16512];
    RaceRecord records[64];
    unsigned char rest[5684];
    struct EventSelection {
        unsigned char kind;
        unsigned char index;
    } event;
} RaceResults;

int current_gt_event_record(void)
{
    RaceResults *results = (RaceResults *)&g_gtmain_player_credits;
    RaceRecord *record;
    const struct EventSelection *sel = &results->event;
    int kind = sel->kind;
    int index = sel->index;
    switch (kind) {
    case GT_EVENT_SUNDAY_CUP:
        record = &results->records[index];
        break;
    case GT_EVENT_CLUBMAN_CUP:
        record = &results->records[index + 3];
        break;
    case GT_EVENT_GT_CUP:
        record = &results->records[index + 6];
        break;
    case GT_EVENT_GT_WORLD_CUP:
        record = &results->records[index + 10];
        break;
    case GT_EVENT_TUNED_CUP:
        record = &results->records[index + 16];
        break;
    case GT_EVENT_NORMAL_CUP:
        record = &results->records[index + 21];
        break;
    case GT_EVENT_LIGHTWEIGHT_CUP:
        record = &results->records[index + 32];
        break;
    case GT_EVENT_FF_CUP:
        record = &results->records[index + 26];
        break;
    case GT_EVENT_FR_CUP:
        record = &results->records[index + 29];
        break;
    case GT_EVENT_4WD_CUP:
        record = &results->records[index + 35];
        break;
    case GT_EVENT_SPOT_RACE_1:
    case GT_EVENT_SPOT_RACE_2:
    case GT_EVENT_SPOT_RACE_3:
    case GT_EVENT_SPOT_RACE_4:
    case GT_EVENT_SPOT_RACE_5:
        record = &results->records[g_gtmain_active_series_or_license_class + 28];
        break;
    case GT_EVENT_MEGA_SPEED_CUP:
        record = &results->records[index + 43];
        break;
    case GT_EVENT_US_VS_JP:
        record = &results->records[index + 46];
        break;
    case GT_EVENT_UK_VS_JP:
        record = &results->records[index + 51];
        break;
    case GT_EVENT_UK_VS_US:
        record = &results->records[index + 56];
        break;
    case GT_EVENT_GV300_ENDURO:
        record = &results->records[61];
        break;
    case GT_EVENT_SSR11_ENDURO_1:
        record = &results->records[62];
        break;
    case GT_EVENT_SSR11_ENDURO_2:
        record = &results->records[63];
        break;
    default:
        record = 0;
        break;
    }
    return (int)record;
}

#include "gtmain_internal.h"
#include "championship_stage.h"
#include "course_indices.h"

extern int g_gtmain_champ_event_opponents_view;

void setup_championship_opponents(void)
{
    unsigned short packed = *(unsigned short *)&g_gtmain_player_car_records;
    int low = (packed & 0xfff) - 1;
    unsigned int index = *(unsigned char *)&g_gtmain_active_series_or_license_class;

    generate_opponent_lineup((int)champ_events[index].opponents, 5, low, packed >> 12);
}

extern struct S24 g_gtmain_champ_event_times_view[];

int championship_qualifying_target(void)
{
    int i = g_gtmain_active_series_or_license_class;
    int j = g_gtmain_active_round_or_license_test;
    return champ_events[i].target_times[j];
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
    char *name;

    *(unsigned char *)&g_gtmain_is_single_race_flag = event->courses[1] == 0;
    name = event->courses[g_gtmain_active_round_or_license_test];
    if (name == 0)
        return 1;

    index = find_course_by_name(name);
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

#include "lap_times.h"
#include "race_entry.h"
#include "record_entry.h"
#include "gtmain_internal.h"

void load_gt_event_records(int is_final_race)
{
    int *record;
    int *entry;

    record = (int *)current_gt_event_record();
    if (is_final_race == 0) {
        entry = record + 7;
    } else {
        entry = record + 14;
    }
    g_gtmain_best_total_record_ms = entry[3];
    g_gtmain_best_lap_record_ms = record[3];
}

/* A race record is three RecordEntry entries: [0] best lap, [1] qualify, [2] final. */

extern short g_gtmain_race_lap_limit;
extern char g_gtmain_player_finish_rank;
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_replay_primary_buf[];
void show_championship_race_result(int new_record, int rank, int unused, int final, RecordEntry *record, int laps, int lap_count, int total, int give_machine);

void store_race_record(int final)
{
    RecordEntry *record;
    RecordEntry *race;
    RecordEntry *lap;
    int updated;

    record = (RecordEntry *)current_gt_event_record();
    if (final == 0) {
        race = record + 1;
        updated = 0;
        lap = record;
    } else {
        race = record + 2;
        updated = 0;
        lap = record;
    }
    if (*(char *)&g_gtmain_new_total_record_flag != 0) {
        race->time = g_gtmain_best_total_record_ms;
        race->id = g_gtmain_race_entries[0].id;
        updated = 2;
    }
    if (*(char *)&g_gtmain_new_best_lap_flag != 0) {
        lap->time = g_gtmain_best_lap_record_ms;
        lap->id = g_gtmain_race_entries[0].id;
        updated |= 1;
    }
    show_championship_race_result(updated, g_gtmain_player_finish_rank, 0, final, record, g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, *(int *)g_gtmain_replay_primary_buf, 0);
}

void award_race_credits(int is_final)
{
    unsigned int idx;
    int rank;
    int *table;
    int amount;
    int total;

    idx = g_gtmain_active_series_or_license_class;
    rank = g_gtmain_player_finish_rank;
    table = champ_events[idx].purse;
    amount = 0;
    if (is_final == 0) {
        if (rank == 0) {
            amount = table[0];
        }
    } else {
        amount = table[rank + 1];
    }
    {
        int credits = g_gtmain_player_credits;
        total = credits + amount;
    }
    if (total >= 2000000000) {
        total = 2000000000;
    }
    g_gtmain_player_credits = total;
    prize_result_menu(is_final, rank, amount, total, 0);
}

#include "gtmain_internal.h"
#include "race_finish_phase.h"
#include "region.h"

typedef struct {
    int before_purse_padding;
    int *purse;
    int after_purse_padding[2];
    int *prizes;
    int tail_padding;
} PrizeTable;

extern int g_gtmain_champ_overall_place;
extern int next_exe;
extern int g_gtmain_player_credits;
extern unsigned char g_gtmain_active_series_or_license_class;
int garage_add_car(char *name);
void prize_result_menu(int prize_kind, int finish_place, int credit_amount, int total_credits, int prize_flags);

typedef struct {
    int credits;
    char before_best_padding[0x4064];
    union {
        unsigned char places[4];
        unsigned int word;
    } best;
} PrizeRaceResults;

static inline int award_prize(int *prizes)
{
    int count;
#ifdef VERSION_WEST
    unsigned int timer_seed_west(void);
#endif

    if (prizes == 0)
        return 0;
    for (count = 0; prizes[count] != 0; count++)
        ;
    if (count == 0)
        return 0;
#ifdef VERSION_WEST
    return garage_add_car((char *)prizes[timer_seed_west() % count]);
#else
    return garage_add_car(prizes[*(volatile unsigned short *)0x1f801120 % count]);
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_is_single_race_flag;
extern char g_gtmain_player_finish_rank;
#endif

void award_race_prize(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int idx;
    int place;
#else
    unsigned int idx = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    int place = *(char *)&g_gtmain_champ_overall_place;
#endif
    int amount = 0;
    int flags = 0;
    PrizeRaceResults *state = (PrizeRaceResults *)&g_gtmain_player_credits;
    PrizeTable *event;
    int *purse;
    int total;
    int best;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(char *)&g_gtmain_is_single_race_flag == 0)
        place = *(char *)&g_gtmain_champ_overall_place;
    else
        place = g_gtmain_player_finish_rank;
    idx = *(unsigned char *)&g_gtmain_active_series_or_license_class;
#endif
    event = &((PrizeTable *)g_gtmain_champ_event_table)[idx];
    purse = event->purse;
    if (place == 0) {
        int *prizes = event->prizes;
        amount = purse[7];
        flags |= 1;
        if (award_prize(prizes))
            flags |= 2;
    }
    {
        int credits = g_gtmain_player_credits;
        total = credits + amount;
    }
    if (total >= 2000000000) {
        amount += 2000000000;
        amount -= total;
        total = 2000000000;
    }
    g_gtmain_player_credits = total;
    if (amount != 0)
        prize_result_menu(1, place, amount, total, flags);

    best = state->best.places[*(unsigned char *)(int *)&g_gtmain_active_series_or_license_class];
    if (best == 0 || place + 1 < best)
        best = place + 1;
    state->best.places[*(unsigned char *)(int *)&g_gtmain_active_series_or_license_class] = best;
    if ((state->best.word & 0xffffff) == 0x10101 && place == 0 && *(unsigned char *)(int *)&g_gtmain_active_series_or_license_class == 3)
        next_exe = (int)"gtend.exe";
}

extern int g_gtmain_is_single_race_flag;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;
extern int g_gtmain_active_stage_phase;

void championship_finish(void)
{
    unsigned char stage;
    int base_key;
    int single_race;
    int phase;
    int fps;

    stage = *(unsigned char *)&g_gtmain_active_stage_phase;
    if (stage != 2) {
        if (stage == 0) {
            base_key = championship_qualifying_target();
            generate_qualifying_times(base_key);
            g_gtmain_finish_phase = RACE_FINISH_BANNER;
        } else {
            single_race = *(char *)&g_gtmain_is_single_race_flag;
            if (single_race == 0) {
                phase = RACE_FINISH_STANDINGS;
            } else {
                phase = RACE_FINISH_BANNER;
            }
            g_gtmain_finish_phase = phase;
        }
        fps = frame_rate;
        g_gtmain_finish_phase_timer = fps * CHAMPIONSHIP_FINISH_SECONDS;
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
        snapshot_race_standings();
    }
}
