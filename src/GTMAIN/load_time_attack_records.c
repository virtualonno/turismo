/* Loads the course's best lap and best total time from the arcade or GT HiFi time attack rankings. */
#include "time_record.h"
#include "gtmain_internal.h"

/* Per course: the best lap, then the ranking of best totals. */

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
