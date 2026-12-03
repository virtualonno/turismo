#include "record_entry.h"
#include "gtmain_internal.h"
#include "lap_times.h"
#include "race_entry.h"
#include "gt_crt.h"

extern int speed_test_titles;

void set_speed_test_title(int test_idx)
{
    if ((unsigned char)(test_idx < 3) != 0) {
        if (test_idx >= 0) {
        set_race_title_text(((int *)&speed_test_titles)[test_idx]);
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

#if defined(VERSION_US) || defined(VERSION_EU)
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
#if defined(VERSION_US) || defined(VERSION_EU)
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
