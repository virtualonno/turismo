#include "gt_config.h"
#include "race/record_entry.h"
#include "../gtmain_internal.h"
#include "../lap_times.h"
#include "../race_entry.h"
#include "gt_crt.h"
#include "race/race_decls.h"

/* Loads the course's best lap and best total time from the Time Trial or GT HiFi course records. */

void load_free_run_records(int hifi)
{
    RecordEntry (*records)[2] = (RecordEntry (*)[2])g_gtmain_course_time_records_secondary;
    RecordEntry *best;

    if (hifi == 0) {
        records -= 21;
    }
    best = records[g_gtmain_course_ranking_idx];
    g_gtmain_best_total_record_ms = best[1].time;
    g_gtmain_best_lap_record_ms = best[0].time;
}

#if GT_LOCALE_WEST
#define FREE_RUN_RECORDS_BASE(data) ((RecordEntry (*)[2])((data) - 4740))
#define FREE_RUN_UPDATE_GHOST(data, mask, total) \
    (total) = *(unsigned int *)(data); \
    update_ghost_replay(total)
#define FREE_RUN_TOTAL_ARG(data, total) (total)
#else
#define FREE_RUN_RECORDS_BASE(data) ((RecordEntry (*)[2])((data) - 4736))
#define FREE_RUN_UPDATE_GHOST(data, mask, total) \
    (void)(total); \
    update_ghost_replay((mask) & 2)
#define FREE_RUN_TOTAL_ARG(data, total) (*(int *)(data))
#endif

void store_free_run_record(int mode)
{
    char *data = g_gtmain_replay_primary_buf;
    RecordEntry (*base)[2];
    RecordEntry *first;
    int mask;
    RecordEntry *second;
    int (*run)(int, int, int, int, int, int);
    unsigned int total;

    base = FREE_RUN_RECORDS_BASE(data);
    if (mode == 0) {
        base -= 21;
    }
    first = base[g_gtmain_course_ranking_idx];
    mask = 0;
    second = first;
    ++second;
    if (*(char *)&g_gtmain_new_total_record_flag != 0) {
        second->time = g_gtmain_best_total_record_ms;
        second->id = g_gtmain_race_entries[0].id;
        mask = 2;
    }
    if (*(char *)&g_gtmain_new_best_lap_flag != 0) {
        first->time = g_gtmain_best_lap_record_ms;
        first->id = g_gtmain_race_entries[0].id;
        mask |= 1;
    }
    FREE_RUN_UPDATE_GHOST(data, mask, total);
    run = show_hifi_time_trial_result;
    if (mode == 0) {
        run = show_time_trial_result;
    }
    run(mask, (int)first, (int)second, (int)g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, FREE_RUN_TOTAL_ARG(data, total));
}


void set_speed_test_title(int test_idx)
{
    if ((unsigned char)(test_idx < 3) != 0) {
        if (test_idx >= 0) {
        set_race_title_text(speed_test_titles[test_idx]);
    }
    }
}

/* The speed tests' ranking tables, one per test kind. */

RecordEntry *speed_test_records(int kind)
{
    RecordEntry *records;

    switch (kind) {
    case SPEED_TEST_400M:
        records = speed_test_400m_records;
        break;
    case SPEED_TEST_1000M:
        records = speed_test_1000m_records;
        break;
    default:
        records = speed_test_max_speed_records;
        break;
    }
    return records;
}

/* Before a timed speed test: the time to beat is the kind's top ranking, or -1 when it has none. */

void load_speed_test_best(int kind)
{
    int best;

    if (kind != SPEED_TEST_MAX_SPEED) {
        best = speed_test_records(kind)->time;
        if (best == 0) {
            best = -1;
        }
        g_gtmain_best_total_record_ms = best;
    }
}

/* After a speed test: rank the run in the kind's table, then show the kind's result screen. */

#if GT_LOCALE_WEST
int show_400m_result(int time, int rank, int records);
int show_speed_test_time_result(int time, int rank, int records);
#else
int show_speed_test_time_result(int time, int rank, int records);
int show_1000m_result(int time, int rank, int records);
#endif

void store_speed_test_record(int kind)
{
    int result;
    RecordEntry *records;
    int rank;
    int count;
    int (*show)(int, int, int);
    int new_rank;
    RecordEntry *entry;

    if (kind != SPEED_TEST_MAX_SPEED) {
        result = g_gtmain_car0_finish_time;
    } else {
        result = g_gtmain_session_max_speed;
    }
    records = speed_test_records(kind);
    rank = 0;
    if (kind != SPEED_TEST_MAX_SPEED) {
        for (; rank < SPEED_TEST_RANKS; rank++) {
            int time = records[rank].time;
            if (time == 0 || (unsigned int)result < time)
                break;
        }
#if GT_LOCALE_WEST
        show = show_speed_test_time_result;
        count = SPEED_TEST_RANKS;
        if (kind == SPEED_TEST_400M) {
            show = show_400m_result;
        }
#else
        show = show_1000m_result;
        count = SPEED_TEST_RANKS;
        if (kind == SPEED_TEST_400M) {
            show = show_speed_test_time_result;
        }
#endif
    } else {
        /* explicit loop-break header preserves GCC 2.7.2 branch layout */
        for (;;) {
            if ((unsigned int)records[rank].time >= result) {
                ++rank;
                if (rank < SPEED_TEST_RANKS)
                    continue;
            }
            count = SPEED_TEST_RANKS;
            break;
        }
        show = show_max_speed_result;
    }
    new_rank = -1;
    if (rank < count) {
        new_rank = rank;
        if (new_rank != count - 1) {
            crt_memmove(&records[new_rank + 1], &records[new_rank], (count - new_rank - 1) * sizeof(RecordEntry));
        }
        entry = &records[new_rank];
        crt_memset(entry, 0, sizeof(RecordEntry));
        entry->time = result;
        entry->id = g_gtmain_race_entries[0].id;
    }
    show(result, new_rank, (int)records);
}
