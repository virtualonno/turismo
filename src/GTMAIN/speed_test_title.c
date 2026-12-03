#include "record_entry.h"
#include "gtmain_internal.h"

extern int g_gtmain_speed_test_title_ptrs;

void set_speed_test_title(int test_idx)
{
    if ((unsigned char)(test_idx < 3) != 0) {
        if (test_idx >= 0) {
        set_race_title_text(((int *)&g_gtmain_speed_test_title_ptrs)[test_idx]);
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
