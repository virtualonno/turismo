/* Loads the arcade course's best lap and best total time. */
#include "time_record.h"
#include "gtmain_internal.h"

/* Per course: the best lap, then the best total. */

void load_arcade_records(void)
{
    struct TimeRecord *best = ((struct TimeRecord (*)[2])g_gtmain_arcade_progress_records)[g_gtmain_course_ranking_idx];

    g_gtmain_best_total_record_ms = best[1].time;
    g_gtmain_best_lap_record_ms = best[0].time;
}
