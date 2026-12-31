#ifndef GT_SAVE_RECORDS_H
#define GT_SAVE_RECORDS_H

#include "race/record_entry.h"
#include "race/race_decls.h"

/* From the first license result to the camera options in both the SPU
 * handoff and the memory-card save. Each license class has eight tests. */
typedef struct {
    unsigned char license_rank[3][8];
    RecordEntry license_records[3][8][LICENSE_TEST_RANKS];
    unsigned char cup_results_and_progress[0x1518];
    RecordEntry course_records[21][2];
    RecordEntry hifi_records[6][2];
    RecordEntry speed_test_records[3][SPEED_TEST_RANKS];
    struct TimeRecord arcade_records[8][2];
    struct TimeRecord arcade_time_attack[8][9];
    struct TimeRecord hifi_time_attack[3][9];
    unsigned char pad_tail[0x23c - 3 * 9 * sizeof(struct TimeRecord)];
} SaveRecords;

#endif
