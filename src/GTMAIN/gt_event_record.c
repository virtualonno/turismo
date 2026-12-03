#include "record_entry.h"
#include "gtmain_internal.h"

enum GtLeagueEvent {
    GT_EVENT_SUNDAY_CUP,
    GT_EVENT_CLUBMAN_CUP,
    GT_EVENT_GT_CUP,
    GT_EVENT_GT_WORLD_CUP,
    GT_EVENT_TUNED_CUP,
    GT_EVENT_NORMAL_CUP,
    GT_EVENT_LIGHTWEIGHT_CUP,
    GT_EVENT_FF_CUP,
    GT_EVENT_FR_CUP,
    GT_EVENT_4WD_CUP,
    GT_EVENT_SPOT_RACE_1,
    GT_EVENT_SPOT_RACE_2,
    GT_EVENT_SPOT_RACE_3,
    GT_EVENT_SPOT_RACE_4,
    GT_EVENT_SPOT_RACE_5,
    GT_EVENT_MEGA_SPEED_CUP,
    GT_EVENT_US_VS_JP,
    GT_EVENT_UK_VS_JP,
    GT_EVENT_UK_VS_US,
    GT_EVENT_GV300_ENDURO,
    GT_EVENT_SSR11_ENDURO_1,
    GT_EVENT_SSR11_ENDURO_2
};

typedef struct {
    RecordEntry entries[3];
} RaceRecord;

typedef struct {
    unsigned char prefix[16512];
    RaceRecord records[64];
    unsigned char rest[5684];
    unsigned char kind;
    unsigned char index;
} RaceResults;


int current_gt_event_record(void)
{
    RaceResults *results = (RaceResults *)&g_gtmain_player_credits;
    RaceRecord *record;
    int kind = results->kind;
    int index = results->index;
    switch (kind) {
    case GT_EVENT_SUNDAY_CUP:
        record = &results->records[index];
        break;
    case GT_EVENT_CLUBMAN_CUP:
        record = &results->records[index + 3];
        break;
    case GT_EVENT_GT_CUP:
        record = &results->records[index + 6];
        break;
    case GT_EVENT_GT_WORLD_CUP:
        record = &results->records[index + 10];
        break;
    case GT_EVENT_TUNED_CUP:
        record = &results->records[index + 16];
        break;
    case GT_EVENT_NORMAL_CUP:
        record = &results->records[index + 21];
        break;
    case GT_EVENT_LIGHTWEIGHT_CUP:
        record = &results->records[index + 32];
        break;
    case GT_EVENT_FF_CUP:
        record = &results->records[index + 26];
        break;
    case GT_EVENT_FR_CUP:
        record = &results->records[index + 29];
        break;
    case GT_EVENT_4WD_CUP:
        record = &results->records[index + 35];
        break;
    case GT_EVENT_SPOT_RACE_1:
    case GT_EVENT_SPOT_RACE_2:
    case GT_EVENT_SPOT_RACE_3:
    case GT_EVENT_SPOT_RACE_4:
    case GT_EVENT_SPOT_RACE_5:
        record = &results->records[g_gtmain_active_series_or_license_class + 28];
        break;
    case GT_EVENT_MEGA_SPEED_CUP:
        record = &results->records[index + 43];
        break;
    case GT_EVENT_US_VS_JP:
        record = &results->records[index + 46];
        break;
    case GT_EVENT_UK_VS_JP:
        record = &results->records[index + 51];
        break;
    case GT_EVENT_UK_VS_US:
        record = &results->records[index + 56];
        break;
    case GT_EVENT_GV300_ENDURO:
        record = &results->records[61];
        break;
    case GT_EVENT_SSR11_ENDURO_1:
        record = &results->records[62];
        break;
    case GT_EVENT_SSR11_ENDURO_2:
        record = &results->records[63];
        break;
    default:
        record = 0;
        break;
    }
    return (int)record;
}
