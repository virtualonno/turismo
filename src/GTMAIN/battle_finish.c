#include "race_entry.h"
#include "race_finish_phase.h"
#include "region.h"
#include "time_record_def.h"
#include "gtmain_internal.h"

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

extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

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
