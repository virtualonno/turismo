#include <stdio.h>
#include "game_mode.h"

typedef struct {
    unsigned char screen_mode;
    unsigned char game_mode;
    unsigned char sub_mode;
    unsigned char reserved;
    unsigned char event_index;
    unsigned char car_slot;
    unsigned short car_id;
} SessionSettings;

extern int replay_mode;
extern int frame_rate_mode;
extern short g_gtmain_race_lap_limit;
extern int g_gtmain_pit_menu_variant;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_player_car_ids[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_race_finished_flag;
#endif
extern signed char g_gtmain_player_car_slot_meta[];
extern int g_gtmain_game_day_counter;
extern unsigned char g_gtmain_sim_2p_lap_index;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_param_db_buf[];
extern unsigned char g_gtmain_selectable_lap_counts[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern const char *g_gtmain_jp_pause_race_items[];
asm("\t.extern\tg_gtmain_jp_pause_race_items, 16\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_eu_pause_race_ids[];
extern unsigned char g_gtmain_eu_pause_ghost_ids[];
asm("\t.extern\tg_gtmain_eu_pause_race_ids, 4\n"
    "\t.extern\tg_gtmain_eu_pause_ghost_ids, 5\n");
/* Course keys precede the dispatch jump table in Western builds. */
extern const char course_n_00n[8];
extern const char course_t_rdn[8];
extern const char course_dcphn[8];
extern const char TRACK_COURSE_LICENSE[12];
static const char TRACK_MAX_SPEED[12] = "maxspeed";
static const char course_speed[8] = "speed";
static const char course_rev_outbahn[12] = "rev_outbahn";
static const char course_rev_circuit[12] = "rev_circuit";
static const char course_rev_highway[12] = "rev_highway";
static const char course_rev_test_in2[16] = "rev_test_in2";
static const char course_rev_autumn[12] = "rev_autumn";
static const char course_rev_mountain[16] = "rev_mountain";
static const char course_rev_shortway[16] = "rev_shortway";
static const char course_rev_short[12] = "rev_short";
static const char course_rev_mini[12] = "rev_mini";
static const char course_rev_testline[16] = "rev_testline";
static const char course_outbahn[8] = "outbahn";
static const char course_circuit[8] = "circuit";
static const char course_highway[8] = "highway";
static const char course_test_in2[12] = "test_in2";
static const char course_autumn[8] = "autumn";
static const char course_mountain[12] = "mountain";
static const char course_shortway[12] = "shortway";
static const char course_short[8] = "short";
static const char course_mini[8] = "mini";
static const char course_testline[12] = "testline";
static const char course_hifi_outbahn[16] = "hifi_outbahn";
static const char course_hifi_highway[16] = "hifi_highway";
static const char course_hifi_shortway[16] = "hifi_shortway";
const char *g_gtmain_special_demo_car_codes[3] = {
    course_dcphn, course_t_rdn, course_n_00n,
};
char *k_gtmain_course_name_table[22] = {
    course_testline, course_mini, course_short, course_shortway,
    course_mountain, course_autumn, course_test_in2, course_highway,
    course_circuit, course_outbahn, course_rev_testline, course_rev_mini,
    course_rev_short, course_rev_shortway, course_rev_mountain, course_rev_autumn,
    course_rev_test_in2, course_rev_highway, course_rev_circuit, course_rev_outbahn,
    course_speed, 0,
};
char *k_gtmain_hifi_course_name_table[7] = {
    course_hifi_shortway, course_hifi_highway, course_hifi_outbahn, course_hifi_shortway,
    course_hifi_highway, course_hifi_outbahn, 0,
};
const char *k_gtmain_arcade_course_name_table[10] = {
    course_testline, course_mini, course_short, course_shortway,
    course_mountain, course_autumn, course_test_in2, course_highway,
    course_circuit, course_outbahn,
};

#else
extern char *g_gtmain_special_demo_car_codes[3];
extern const char TRACK_COURSE_LICENSE[12];
static const char TRACK_MAX_SPEED[12] = "maxspeed";
char *k_gtmain_course_name_table[22] = {
    "testline", "mini", "short", "shortway", "mountain", "autumn",
    "test_in2", "highway", "circuit", "outbahn", "rev_testline", "rev_mini",
    "rev_short", "rev_shortway", "rev_mountain", "rev_autumn", "rev_test_in2", "rev_highway",
    "rev_circuit", "rev_outbahn", "speed", 0,
};
char *k_gtmain_hifi_course_name_table[7] = {
    "hifi_shortway", "hifi_highway", "hifi_outbahn", "hifi_shortway", "hifi_highway", "hifi_outbahn",
    0,
};
char *k_gtmain_arcade_course_name_table[] = {
    "testline", "mini", "short", "shortway",
    "mountain", "autumn", "test_in2",
    "highway", "circuit", "outbahn",
};
#endif

void init_race_car_specs(char *buf, int start_kind, int game_mode, int opponent_table);
int garage_add_car(char *);
void clear_opponent_lineup(void);
void validate_ghost_replay(void);
void init_ghost_car_spec(int start_kind);
int load_race_car_models(void);
void build_car_tinted_palettes(int course_index);
void load_trophy_models(void);
void load_free_run_records(int hifi);
void store_free_run_record(int mode);
void set_speed_test_title(int test_idx);
void load_speed_test_best(int kind);
void store_speed_test_record(int kind);
void reset_loaded_course(void);
void load_course(int index);
void clear_battle_times(void);
int battle_result(void);
int race_and_replay(void);
void select_2p_course(void);
void update_car_dirt_level(void);
void run_championship_session(void);
void init_license_test(void);
int license_store_result(void);
int run_race_loop(void);
#if defined(VERSION_US) || defined(VERSION_EU)
void set_pause_menu_items(void *table);
#else
void set_pause_menu_items(void *);
#endif
void set_race_result_headings(int session);
void load_race_sfx_bank(int bank_index);
int quick_menu_gt_hifi(int can_replay);
int quick_menu_time_trial(int can_replay);
int quick_menu_time_trial_start(void);
int quick_menu_2p_battle(int can_replay);
int quick_menu_400m(int);
int quick_menu_1000m(int);
int max_speed_menu(int can_replay);
int license_result_menu(int medal, int slot, int flags);
int find_course_by_name(char *name);

#if !defined(VERSION_US) && !defined(VERSION_EU)
char g_gtmain_default_steer_axis_cal[4] = { 0x80, 0x25, 0x78, 0 };
char g_gtmain_default_pedal_axis_cal[4] = { 0, 0xff, 0, 0 };
unsigned char g_gtmain_license_ui_phase = 0;
signed char g_gtmain_license_ui_choice = 0;
signed char license_scroll_repeat = 0;
signed char g_gtmain_license_desc_scroll_row = 0;
signed char g_gtmain_license_desc_scroll_max = 0;
signed char g_gtmain_license_desc_scroll_subpx = 0;
signed char g_gtmain_license_desc_scroll_vel = 0;
signed char license_result = 0;
signed char license_result_medal = 0;
asm("\t.globl\tg_gtmain_license_test_outcome\n"
    "g_gtmain_license_test_outcome = license_result\n"
    "\t.globl\tg_gtmain_license_test_trophy\n"
    "g_gtmain_license_test_trophy = license_result_medal\n");
#endif

#define SESSION ((SessionSettings *)g_gtmain_session_settings)

void run_gt_mode_session(void)
{
    int mode;
    int flags;
    int submode;
    int menu_arg;
    int r;

    mode = SESSION->game_mode;
    *(char *)&g_gtmain_pit_menu_variant = 2;
    if (mode != GAME_MODE_LICENSE) {
        load_race_sfx_bank(0);
    }

    switch (mode) {
    case GAME_MODE_LICENSE:
        load_race_sfx_bank(1);
        load_trophy_models();
        clear_opponent_lineup();
    license_next_test:
        init_license_test();
    license_retry:
        submode = -1;
        flags = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_race_finished_flag = 0;
#endif
        replay_mode = 0;
        g_gtmain_game_day_counter++;
        menu_arg = -1;
        r = run_race_loop();
        if (r != 4 && r != 6) {
            submode = license_store_result();
            menu_arg = submode >> 24;
            flags = (submode >> 16) & 0xff;
            submode &= 0xffff;
        }
        if ((flags & 2) != 0) {
            if (garage_add_car((char *)g_gtmain_special_demo_car_codes[SESSION->event_index]) != 0) {
                flags |= 4;
            }
        }
    license_menu:
        {
            enum {
                LIC_MENU_REPLAY = 0,
                LIC_MENU_RETRY = 1,
                LIC_MENU_NEXT = 2
            };
            switch (license_result_menu(submode, menu_arg, flags)) {
            case LIC_MENU_RETRY:
                goto license_retry;
            case LIC_MENU_NEXT:
                goto license_next_test;
            case LIC_MENU_REPLAY:
                replay_mode = 1;
                submode = -1;
                run_race_loop();
                flags = 0;
                menu_arg = -1;
                goto license_menu;
            }
        }
        break;

    case GAME_MODE_SPECIAL_EVENT:
        submode = SESSION->sub_mode;
        switch (submode) {
        case 0:
        case 1:
            g_gtmain_configured_car_count = 1;
            g_gtmain_race_lap_limit = 1;
            current_course = find_course_by_name((char *)TRACK_COURSE_LICENSE);
            clear_opponent_lineup();
            init_race_car_specs(g_gtmain_car_param_db_buf, 2, 5, 3);
            SESSION->car_id = (unsigned short)g_gtmain_player_car_ids[0];
            set_speed_test_title(SESSION->sub_mode);
#if defined(VERSION_US) || defined(VERSION_EU)
            set_pause_menu_items(g_gtmain_eu_pause_race_ids);
#else
            set_pause_menu_items((char **)g_gtmain_jp_pause_race_items);
#endif
        speed_test_retry:
            g_gtmain_player_car_slot_meta[0] = 0;
            load_speed_test_best(submode);
#if defined(VERSION_US) || defined(VERSION_EU)
            g_gtmain_race_finished_flag = 0;
#endif
            replay_mode = 0;
            menu_arg = 1;
            flags = run_race_loop();
            update_car_dirt_level();
            if (flags != 4) {
                store_speed_test_record(submode);
            }
        speed_test_menu:
            if (submode == 0) {
                r = quick_menu_400m(menu_arg);
            } else {
                r = quick_menu_1000m(menu_arg);
            }
            if (r == -1) {
                break;
            }
            if (r != 0) {
                goto speed_test_retry;
            }
            replay_mode = 1;
            run_race_loop();
            goto speed_test_menu;

        case 2:
            g_gtmain_configured_car_count = 1;
            g_gtmain_race_lap_limit = 1;
            current_course = find_course_by_name((char *)TRACK_MAX_SPEED);
            clear_opponent_lineup();
            init_race_car_specs(g_gtmain_car_param_db_buf, 2, 5, 3);
            SESSION->car_id = (unsigned short)g_gtmain_player_car_ids[0];
            set_speed_test_title(2);
#if defined(VERSION_US) || defined(VERSION_EU)
            set_pause_menu_items(g_gtmain_eu_pause_race_ids);
#else
            set_pause_menu_items((char **)g_gtmain_jp_pause_race_items);
#endif
        max_speed_retry:
            g_gtmain_player_car_slot_meta[0] = 0;
            load_speed_test_best(2);
#if defined(VERSION_US) || defined(VERSION_EU)
            g_gtmain_race_finished_flag = 0;
#endif
            replay_mode = 0;
            submode = 1;
            flags = run_race_loop();
            update_car_dirt_level();
            if (flags != 4) {
                store_speed_test_record(2);
            }
        max_speed_menu:
            r = max_speed_menu(submode);
            if (r == -1) {
                break;
            }
            if (r != 0) {
                goto max_speed_retry;
            }
            replay_mode = 1;
            run_race_loop();
            goto max_speed_menu;

        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            SESSION->game_mode = GAME_MODE_CHAMPIONSHIP;
            SESSION->event_index = submode + 12;
            run_championship_session();
            break;

        case 10:
            break;
        }
        break;

    case GAME_MODE_CHAMPIONSHIP:
        run_championship_session();
        break;

    case GAME_MODE_TIME_TRIAL:
        g_gtmain_course_ranking_idx = SESSION->sub_mode;
        current_course = find_course_by_name((char *)k_gtmain_course_name_table[g_gtmain_course_ranking_idx]);
        g_gtmain_race_lap_limit = 2;
        g_gtmain_configured_car_count = 1;
        validate_ghost_replay();
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 1, 3);
        reset_loaded_course();
        set_race_result_headings(0);
        load_course(current_course);
        load_race_car_models();
        build_car_tinted_palettes(current_course);
        if (quick_menu_time_trial_start() == -1) {
            break;
        }
        init_ghost_car_spec(2);
#if defined(VERSION_US) || defined(VERSION_EU)
        set_pause_menu_items(g_gtmain_eu_pause_ghost_ids);
#else
        set_pause_menu_items((char **)g_gtmain_jp_pause_race_items);
#endif
    time_trial_retry:
        g_gtmain_player_car_slot_meta[0] = 0;
        load_free_run_records(0);
        flags = 1;
        if (race_and_replay() != 4) {
            store_free_run_record(0);
        }
    time_trial_menu:
        r = quick_menu_time_trial(flags);
        if (r == -1) {
            break;
        }
        if (r == 0) {
            replay_mode = 1;
            run_race_loop();
            goto time_trial_menu;
        }
        init_ghost_car_spec(2);
        goto time_trial_retry;

    case GAME_MODE_2P_BATTLE:
        g_gtmain_course_ranking_idx = SESSION->event_index;
        {
            struct PlayerCarSlot {
                signed char meta;
                signed char rest[2];
            } *slot = (void *)g_gtmain_player_car_slot_meta;
            slot[0].meta = 0;
            slot[1].meta = 1;
        }
        current_course = find_course_by_name((char *)k_gtmain_arcade_course_name_table[g_gtmain_course_ranking_idx]);
        printf("Battle course = %d\n", g_gtmain_course_ranking_idx);
        select_2p_course();
        g_gtmain_configured_car_count = 2;
        g_gtmain_race_lap_limit = g_gtmain_selectable_lap_counts[g_gtmain_sim_2p_lap_index];
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 2, 3);
        reset_loaded_course();
        set_race_result_headings(0);
    battle_retry:
        clear_battle_times();
        flags = 1;
        if (race_and_replay() != 4) {
            battle_result();
        }
    battle_menu:
        r = quick_menu_2p_battle(flags);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto battle_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto battle_menu;

    case GAME_MODE_HIFI:
        g_gtmain_course_ranking_idx = SESSION->sub_mode;
        SESSION->game_mode = GAME_MODE_TIME_TRIAL;
        frame_rate_mode = 1;
        current_course = find_course_by_name((char *)k_gtmain_hifi_course_name_table[g_gtmain_course_ranking_idx]);
        g_gtmain_race_lap_limit = 2;
        validate_ghost_replay();
        g_gtmain_configured_car_count = 1;
        clear_opponent_lineup();
        reset_loaded_course();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 1, 3);
        set_race_result_headings(0);
    hifi_retry:
        g_gtmain_player_car_slot_meta[0] = 0;
        load_free_run_records(1);
        flags = 1;
        if (race_and_replay() != 4) {
            store_free_run_record(1);
        }
    hifi_menu:
        r = quick_menu_gt_hifi(flags);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto hifi_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto hifi_menu;
    }
}


#include "total_time.h"
#include "lap_times.h"
#include "course_indices.h"
#include "game_mode.h"
#include "gt_crt.h"

typedef struct {
    short words[97];
} ReplayHeaderCopyBlock;

typedef struct {
    int total_time_ms;
    int lap_times_ms[LAP_TIME_CAPACITY];
    unsigned char course;
    unsigned char after_course_padding;
    short ai_car_packed_ids[5];
    unsigned short primary_player_car_id;
    unsigned short secondary_player_car_id;
    char player_car_records[96];
    char p2_car_record[96];
    ReplayHeaderCopyBlock copy_src;
    char before_frame_rate_padding[9];
    unsigned char frame_rate_mode;
    unsigned char start_kind;
    unsigned char event_kind;
    unsigned char stage_phase;
    unsigned char before_slot_meta_padding;
    unsigned char player_grid_slot;
    unsigned char opponent_table;
    unsigned char car_count;
    unsigned char lap_limit;
} ReplaySessionHeader;

extern int replay_mode;
extern int frame_rate_mode;
extern short g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_player_car_ids[];
extern signed char g_gtmain_player_car_slot_meta[];
extern short g_gtmain_ai_car_packed_ids[];
extern char g_gtmain_player_car_records[];
extern char g_gtmain_p2_car_record[];
extern char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
extern char g_gtmain_replay_primary_buf[];
extern char g_gtmain_car_param_db_buf[];

void init_race_car_specs(char *buf, int start_kind, int game_mode, int opponent_table);
void set_speed_test_title(int test_idx);
void license_set_title(void);
int run_race_loop(void);
void set_race_result_headings(int session);
void load_race_sfx_bank(int bank_index);

int run_replay_session(void)
{
    ReplaySessionHeader *r = (ReplaySessionHeader *)g_gtmain_replay_primary_buf;

    total_time_ms = r->total_time_ms;
    crt_memcpy(g_gtmain_lap_times_ms, r->lap_times_ms, sizeof(r->lap_times_ms));
    current_course = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->course;
    crt_memcpy(g_gtmain_ai_car_packed_ids, r->ai_car_packed_ids, sizeof(r->ai_car_packed_ids));
    g_gtmain_player_car_ids[0] = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->primary_player_car_id;
    g_gtmain_player_car_ids[1] = ((ReplaySessionHeader *)g_gtmain_replay_primary_buf)->secondary_player_car_id;
    crt_memcpy(g_gtmain_player_car_records, r->player_car_records, 96);
    crt_memcpy(g_gtmain_p2_car_record, r->p2_car_record, 96);
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        ReplayHeaderCopyBlock *dst = (ReplayHeaderCopyBlock *)((char *)r - 232);
        *dst = r->copy_src;
    }
#else
    {
        ReplayHeaderCopyBlock *dst = (ReplayHeaderCopyBlock *)((char *)r - 228);
        *dst = r->copy_src;
    }
#endif
    frame_rate_mode = r->frame_rate_mode;
    g_gtmain_active_event_kind = r->event_kind;
    *(unsigned char *)g_gtmain_session_settings = r->start_kind;
    *(unsigned char *)&g_gtmain_active_stage_phase = r->stage_phase;
    g_gtmain_player_car_slot_meta[0] = r->player_grid_slot;
    g_gtmain_player_car_slot_meta[3] = 1;
    g_gtmain_configured_car_count = r->car_count;
    *(short *)&g_gtmain_race_lap_limit = r->lap_limit;
    load_race_sfx_bank(g_gtmain_active_event_kind == GAME_MODE_LICENSE);
    set_race_result_headings(0);
    if (*(unsigned char *)g_gtmain_session_settings == 1) {
        g_gtmain_course_ranking_idx = arcade_course_ranking_index(current_course);
    }
    switch (g_gtmain_active_event_kind) {
    case GAME_MODE_LICENSE:
        license_set_title();
        break;
    case GAME_MODE_SPECIAL_EVENT:
        set_speed_test_title(*(unsigned char *)&g_gtmain_active_stage_phase);
        break;
    }
    init_race_car_specs(g_gtmain_car_param_db_buf, 3, g_gtmain_active_event_kind, r->opponent_table);
    replay_mode = 1;
    return run_race_loop();
}

#include "start_kind.h"
#include "heap.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char demo_replay;
#endif
extern char g_gtmain_session_settings[];

void run_session(void)
{
    int kind;

    heap_init();
    init_session();
    init_session_state();
    load_race_sfx_bank(0);
    kind = *(unsigned char *)&g_gtmain_session_settings;
    next_exe = (int)"gtos.exe";
#if defined(VERSION_US) || defined(VERSION_EU)
    demo_replay = 0;
#endif
    switch (kind) {
    case START_GTOS:
        run_arcade_session();
        break;
    case START_GTMENU:
        next_exe = (int)"gtmenu.exe";
        run_gt_mode_session();
        break;
#if defined(VERSION_US) || defined(VERSION_EU)
    case START_DEMO:
        demo_replay = 1;
#endif
    case START_REPLAY:
        run_replay_session();
        break;
    }
}
