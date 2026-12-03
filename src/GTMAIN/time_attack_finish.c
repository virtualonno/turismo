#include "lap_times.h"
#include "race_entry.h"
#include "race_finish_phase.h"
#include "region.h"
#include "time_record_def.h"
#include "gtmain_internal.h"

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

extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_race_lap_limit;
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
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

extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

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
void draw_lap_time_banner(void);
void draw_race_gap_banner(void);
void draw_caption(int ot, int y, int color, int index);
void draw_race_times(int ot);
int draw_race_hud(int ot);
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
