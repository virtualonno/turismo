#include "arcade_unlock.h"
#include "lap_times.h"
#include "race_entry.h"
#include "region.h"
#include "time_record_def.h"
#include "gtmain_internal.h"
#include "race_finish_phase.h"

/* Loads the arcade course's best lap and best total time. */


void load_arcade_records(void)
{
    struct TimeRecord *best = ((struct TimeRecord (*)[2])g_gtmain_arcade_progress_records)[g_gtmain_course_ranking_idx];

    g_gtmain_best_total_record_ms = best[1].time;
    g_gtmain_best_lap_record_ms = best[0].time;
}

extern int g_gtmain_arcade_class_idx;
extern short g_gtmain_race_lap_limit;
extern int next_exe;
extern unsigned char g_gtmain_course_ranking_idx;
extern char g_gtmain_player_finish_rank;
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_arcade_progress_records[];

struct SavePlayer {
    int before_record_padding;
    int value;
    unsigned short value2;
    char tail_padding[10];
};
struct SaveState {
    struct SavePlayer players[8][2];
    char pad[1980];
    unsigned char flags[8][4];
    char after_flags_padding[161];
    unsigned char shift;
#if defined(VERSION_US) || defined(VERSION_EU)
    char after_shift_padding[230];
#else
    char after_shift_padding[226];
#endif
    int value;
};
int arcade_race_result(void)
{
    int player = g_gtmain_course_ranking_idx;
    int after = 0;
    int before = 0;
    int changed = 0;
    struct SaveState *save = (struct SaveState *)g_gtmain_arcade_progress_records;
    int *value = &save->value;
    struct SavePlayer *first = save->players[player];
    struct SavePlayer *second = first + 1;
    int mask;
    char *lap_times;
    int mode;
    int setting;
    int total;

    if (g_gtmain_player_finish_rank == 0) {
        int oldA = arcade_entry_unlocked(player);
        int oldC, newA, newC;
        unsigned char *flags;
        unsigned char *sp;
        int index, shift;
        before = all_arcade_tracks_cleared_normal();
        oldC = all_arcade_tracks_cleared_hard();
        flags = (unsigned char *)save + g_gtmain_course_ranking_idx * 4;
        flags += 2300;
        index = (*(unsigned char *)&g_gtmain_arcade_class_idx);
        sp = &save->shift;
        shift = *sp;
        flags[index] |= 1 << shift;
        newA = arcade_entry_unlocked(g_gtmain_course_ranking_idx);
        after = all_arcade_tracks_cleared_normal();
        newC = all_arcade_tracks_cleared_hard();
        if (oldA != newA || before != after || oldC != newC)
            changed = 1;
    }
    mask = 0;
    if ((*(char *)&g_gtmain_new_total_record_flag)) {
        second->value = g_gtmain_best_total_record_ms;
        mask = 2;
        second->value2 = g_gtmain_race_entries[0].id;
    }
    if ((*(char *)&g_gtmain_new_best_lap_flag)) {
        first->value = g_gtmain_best_lap_record_ms;
        mask |= 1;
        first->value2 = g_gtmain_race_entries[0].id;
    }
    lap_times = (char *)g_gtmain_lap_times_ms;
    mode = g_gtmain_player_finish_rank;
    setting = (*(short *)&g_gtmain_race_lap_limit);
    total = *value;
    show_arcade_race_result(mask, mode, first, second, lap_times, setting, total, changed);
    mask = 0;
    if (after != 0)
        mask = before != after;
    if (mask != 0) {
        next_exe = (int)"gtend.exe";
    }
    return mask;
}

extern int replay_mode;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;
void sort_race_standings(void);
void record_player_positions(void);

enum {
    ARCADE_FIN_PHASE_START = 7
};

void arcade_finish(void)
{
    int fps;
    int v2;

#ifdef VERSION_WEST
    g_gtmain_finish_phase = ARCADE_FIN_PHASE_START;
    fps = frame_rate;
    v2 = replay_mode;
    g_gtmain_finish_phase_timer = (short)(fps * FINISH_BANNER_SECONDS);
#else
    fps = frame_rate;
    v2 = replay_mode;
    g_gtmain_finish_phase = ARCADE_FIN_PHASE_START;
    g_gtmain_finish_phase_timer = (short)(fps * FINISH_BANNER_SECONDS);
#endif
    if (v2 == 0) {
        sort_race_standings();
        record_player_positions();
    }
}

extern unsigned short g_gtmain_car0_finish_place;
extern char g_gtmain_mirror_render_enable;
extern unsigned char g_gtmain_session_exit_code;
void play_xa_track(int track_id, int loop);
void finish_input_recording(void);
int choice_box_update_input(void);

enum {
    ARCADE_FINISH_BANNER_WIN = 6,
    ARCADE_FINISH_BANNER_LOSE = 7,
    ARCADE_FINISH_STANDINGS_REVEAL = 8,
    ARCADE_FINISH_STANDINGS_WAIT = 9
};

void arcade_finish_update(void)
{
    int count = g_gtmain_finish_phase_timer;
    int state = g_gtmain_finish_phase;
    int fps = frame_rate;
    switch (state) {
    case ARCADE_FINISH_BANNER_WIN:
    case ARCADE_FINISH_BANNER_LOSE:
        count--;
        if (count == 0) {
            if (replay_mode == 1) {
                g_gtmain_session_exit_code = 3;
            } else {
                play_xa_track(g_gtmain_car0_finish_place == 0 ? 18 : 16, 1);
                g_gtmain_finish_phase = ARCADE_FINISH_STANDINGS_REVEAL;
                g_gtmain_mirror_render_enable = 0;
                finish_input_recording();
            }
        }
        break;
    case ARCADE_FINISH_STANDINGS_REVEAL:
        count++;
        if (count >= 56) {
            g_gtmain_finish_phase = ARCADE_FINISH_STANDINGS_WAIT;
        }
        break;
    case ARCADE_FINISH_STANDINGS_WAIT:
        count++;
        if (count >= fps * 15 + 56 || choice_box_update_input() >= 0) {
            g_gtmain_session_exit_code = 2;
        }
        break;
    }
    g_gtmain_finish_phase_timer = count;
}

void draw_race_standings(int ot, int y, int rows);
void draw_lap_time_banner(void);
void draw_caption(int ot, int y, int color, int index);
void draw_race_times(int ot);
/* Original captures $v0 into result from draw_race_hud(ot). */
int draw_race_hud(int ot);
void draw_championship_start_caption(int ot, int y, int stage, int second_line);
#ifdef VERSION_EU
void draw_result_banner(int ot, int caption, int bar_color);
#else
void draw_result_banner(int ot, int caption, int shade);
#endif
void draw_choice_footer_bar(int ot);

int arcade_draw(void)
{
    short mode = g_gtmain_finish_phase;
    int ot = g_gtmain_ot_cur_prio2_hud;
    int result;
    switch (mode) {
    case ARCADE_FINISH_BANNER_LOSE:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    case ARCADE_FINISH_BANNER_WIN:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    default:
        result = 0;
        break;
    case ARCADE_FINISH_STANDINGS_REVEAL:
    case ARCADE_FINISH_STANDINGS_WAIT:
        draw_race_standings(ot, 0x44, (*(unsigned short *)&g_gtmain_finish_phase_timer << 16) >> 19);
#ifdef VERSION_EU
        draw_result_banner(ot, 0xf, 0x70);
#else
        draw_result_banner(ot, 0xf, 0x70);
#endif
        draw_choice_footer_bar(ot);
        result = 1;
        break;
    }
    if (result == 0) {
        draw_championship_start_caption(ot, 0x44, *(unsigned char *)&g_gtmain_active_stage_phase, 0);
        draw_race_times(ot);
        draw_lap_time_banner();
        result = draw_race_hud(ot);
    }
    return result;
}

/* Loads the course's best lap and best total time from the arcade or GT HiFi time attack rankings. */


void load_time_attack_records(int hifi)
{
    struct TimeRecord *ranking;

    if (hifi == 0) {
        ranking = ((struct TimeRecord (*)[9])g_gtmain_arcade_time_attack_rankings)[g_gtmain_course_ranking_idx];
    } else {
        ranking = ((struct TimeRecord (*)[9])g_gtmain_sim_time_attack_rankings)[g_gtmain_course_ranking_idx];
    }
    g_gtmain_best_total_record_ms = ranking[1].time;
    g_gtmain_best_lap_record_ms = ranking[0].time;
}

extern char g_gtmain_arcade_time_attack_rankings[];
extern char g_gtmain_sim_time_attack_rankings[];
extern char g_gtmain_replay_primary_buf[];

int time_attack_result(int is_hifi)
{
    struct TimeRecord *rec;
    struct TimeRecord *list;
    struct TimeRecord *tab;
    unsigned int t;
    int i;
    int j;
    int flags;
    int (*fn)();

    if (is_hifi == 0) {
        tab = (struct TimeRecord *)(g_gtmain_arcade_time_attack_rankings + g_gtmain_course_ranking_idx * 180);
    } else {
        tab = (struct TimeRecord *)(g_gtmain_sim_time_attack_rankings + g_gtmain_course_ranking_idx * 180);
    }
    rec = tab;
    list = rec + 1;
    t = *(unsigned int *)g_gtmain_replay_primary_buf;
    for (i = 0; i < 8; i++) {
        if (list[i].time == 0 || t < list[i].time) {
            break;
        }
    }
    for (j = 7; j > i; j--) {
        list[j] = list[j - 1];
    }
    if (i < 8) {
        list[i].time = t;
        list[i].car = (unsigned short)g_gtmain_race_entries[0].id;
    } else {
        i = -1;
    }
    flags = (*(char *)&g_gtmain_new_total_record_flag != 0) << 1;
    if (*(char *)&g_gtmain_new_best_lap_flag != 0) {
        rec->time = g_gtmain_best_lap_record_ms;
        rec->car = (unsigned short)g_gtmain_race_entries[0].id;
        flags |= 1;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    update_ghost_replay(t);
#else
    update_ghost_replay(flags & 2);
#endif
    fn = show_hifi_time_attack_result;
    if (is_hifi == 0) {
        fn = show_time_attack_result;
    }
    fn(flags, i, rec, list, g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, t);
    return 0;
}

/* End of a time-attack run: starts the finish banner countdown (7 s JP, 8 s West). */


void time_attack_finish(void)
{
    int fps;

    fps = frame_rate;
    g_gtmain_finish_phase = RACE_FINISH_BANNER;
    g_gtmain_finish_phase_timer = fps * FINISH_BANNER_SECONDS;
}

void time_attack_finish_update(void)
{
    int state;
    int count;

    state = g_gtmain_finish_phase;
    count = g_gtmain_finish_phase_timer;
    if (state == RACE_FINISH_BANNER) {
        count--;
        if (count == 0) {
            g_gtmain_session_exit_code = 2;
        }
    }
    g_gtmain_finish_phase_timer = count;
}

extern char g_gtmain_session_settings[];
void draw_race_gap_banner(void);
void draw_race_title_countdown(int ot, int y, int caption);

int time_attack_draw(void)
{
    int state;
    int ot;
    int title;

    state = g_gtmain_finish_phase;
    ot = g_gtmain_ot_cur_prio2_hud;
    if (state != 0) {
        draw_caption(ot, 0x44, 0x808080, 1);
    }
    if ((unsigned char)g_gtmain_session_settings[0] == 1) {
        title = 8;
    } else {
        title = 9;
    }
    draw_race_title_countdown(ot, 0x44, title);
    draw_race_times(ot);
    draw_lap_time_banner();
    draw_race_gap_banner();
    return draw_race_hud(ot);
}

void clear_battle_times(void)
{
    g_gtmain_p1_battle_finish_time = 0;
    g_gtmain_p2_battle_finish_time = 0;
}

int battle_result(void)
{
    struct TimeRecord rank;
    struct TimeRecord *p;
    int winner;
    unsigned int time2;
    unsigned int time1;

    winner = 0;
    time2 = g_gtmain_p2_battle_finish_time;
    time1 = g_gtmain_p1_battle_finish_time;
    p = &rank;
    if (time2 != 0 && (time1 == 0 || time2 < time1)) {
        winner = 1;
    }
    if (winner == 0) {
        p->time = time1;
    } else {
        p->time = time2;
    }
    p->car = g_gtmain_race_entries[winner].id;
    show_vs_battle_result(winner, (int)p, p->time);
    return 0;
}

/* End of a two-player battle: starts the finish banner countdown (7 s JP, 8 s West). */


void battle_finish(void)
{
    int fps;

    fps = frame_rate;
    g_gtmain_finish_phase = RACE_FINISH_BANNER;
    g_gtmain_finish_phase_timer = fps * FINISH_BANNER_SECONDS;
}

void battle_finish_update(void)
{
    int state;
    int count;

    state = g_gtmain_finish_phase;
    count = g_gtmain_finish_phase_timer;
    if (state == RACE_FINISH_BANNER) {
        count--;
        if (count == 0) {
            g_gtmain_session_exit_code = 2;
        }
    }
    g_gtmain_finish_phase_timer = count;
}

#include "gt_crt.h"
#include "gtmain_internal.h"

static int arcade_car_count(void)
{
    int env_val;

    env_val = crt_getenv((int)"arcade.car");
    return crt_atoi(env_val);
}

extern char g_gtmain_carinf_lookup_buf[];

asm("\t.extern\tg_gtmain_carinf_lookup_buf, 8\n");

static char *arcade_car_list_entry(int idx)
{
    return crt_getenv_csv_field("arcade.car.list", idx, g_gtmain_carinf_lookup_buf);
}
