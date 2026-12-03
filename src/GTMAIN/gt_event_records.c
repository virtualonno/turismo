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
