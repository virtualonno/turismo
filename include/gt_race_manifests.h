#ifndef GT_RACE_MANIFESTS_H
#define GT_RACE_MANIFESTS_H

#include "gt_config.h"

/* Regional race target times, opponent rosters, camera/audio timing, and pit UI constants. */

#if GT_LOCALE_WEST
#define GT_FF_CUP_TARGET_TIMES_INIT          { 86030, 73670, 134866 }
#define GT_FR_CUP_TARGET_TIMES_INIT          { 72579, 83398, 120292 }
#define GT_4WD_CUP_TARGET_TIMES_INIT         { 92799, 116627, 86861 }
#define GT_NORMAL_CUP_TARGET_TIMES_INIT      { 57427, 105212, 57097, 73712, 116744 }
#define GT_TUNED_CUP_TARGET_TIMES_INIT       { 41634, 75375, 60370, 87368, 136110 }
#define GT_LIGHTWEIGHT_CUP_TARGET_TIMES_INIT { 40648, 57888, 84116 }
#define GT_US_JP_CUP_TARGET_TIMES_INIT       { 82830, 79135, 55870, 62135, 116100 }
#define GT_UK_JP_CUP_TARGET_TIMES_INIT       { 83601, 80237, 56841, 63588, 116171 }
#define GT_UK_US_CUP_TARGET_TIMES_INIT       { 82831, 79135, 56841, 63991, 116100 }
#define GT_MEGA_SPEED_TARGET_TIMES_INIT      { 54700, 62115, 55969 }
#define GT_SUNDAY_CUP_TARGET_TIMES_INIT      { 45760, 74434, 83068 }
#define GT_CLUBMAN_CUP_TARGET_TIMES_INIT     { 81918, 56996, 93163 }
#define GT_GT_CUP_TARGET_TIMES_INIT          { 110025, 75621, 82872, 86853 }
#define GT_WORLD_ENDURO_SPOT_TIMES_INIT      { \
    54315, 80830, 101611, 77239, 70114, 112595, 104477, 116439, \
    120448, 72393, 78750, 45560, 101287, 95039 \
}
#define GT_SSR11_ENDURO_CARS_SPLIT_IDX       13

#define GT_FF_CUP_OPPONENTS_INIT { \
    "hinrn", "hpnvn", "mecln", "hcrxn", "mftnn", "hcvon", \
    "tlevn", "nprin", "hcvrn", "tstln", "altsn", "hdesn", \
    "tceln", 0 \
}
#define GT_FR_CUP_OPPONENTS_INIT { \
    "tspnn", "afd7n", "ns15n", "ns14n", "tspon", "ns23n", \
    "nzxsn", "n180n", "n18nn", "afc7n", "ttron", "tlvon", 0 \
}
#define GT_4WD_CUP_OPPONENTS_INIT { \
    "mgtmn", "siprn", "mlnon", "sipcn", "nr34n", "mlnnn", \
    "tcegn", "nplon", "slgan", "ssvxn", 0 \
}
#define GT_NORMAL_CUP_OPPONENTS_INIT { \
    "hnsrn", "tspnn", "afd7n", "nv34n", "nn32n", "mlnon", \
    "tchvn", "hcvnn", 0 \
}
#define GT_TUNED_CUP_OPPONENTS_INIT { \
    "hnsnn", "t-rdn", "sipbn", "afa7n", "nr34n", "mlnnn", 0 \
}
#define GT_LIGHTWEIGHT_CUP_CARS_INIT { \
    "hinrn", "hcvon", "hcvrn", "tlvon", "ttron", "tlevn", \
    "ttrnn", "h-rxn", "mmgrn", "ademn", "mmgon", "tstln", 0 \
}
#define GT_US_JP_CUP_OPPONENTS_INIT { \
    "sipxr", "nr32r", "dvprr", "ccrvr", "ccrcr", "dvpgr", \
    "mgntr", "ccamr", "mlnnr", "n-00r", "dcphn", 0 \
}
#define GT_UK_JP_CUP_OPPONENTS_INIT { \
    "afa7r", "vgrfr", "afd7r", "tspnr", "hnsnr", "tspor", \
    "vcrbr", "vgr5r", "ld7cr", "ld7vr", "acoer", 0 \
}
#define GT_UK_US_CUP_OPPONENTS_INIT { \
    "dvpgr", "ccrvr", "ccrcr", "dvprr", "vgrfr", "vcrbr", \
    "ld7cr", "ld7vr", "ccamr", "vgr5r", "dcphn", 0 \
}
#define GT_MEGA_SPEED_OPPONENTS_INIT { \
    "nv34n", "mgntn", "tspnn", "hnssn", "tsoan", "tspon", \
    "tmr2n", "nzx2n", "acoen", 0 \
}
#define GT_SUNDAY_CUP_OPPONENTS_INIT { \
    "tstln", "tmrln", "hcfon", "tlevn", "ademn", "mmgon", \
    "hcvnn", "mmgrn", "nq15n", 0 \
}
#define GT_CLUBMAN_CUP_OPPONENTS_INIT { \
    "sipcn", "tmr2n", "n18nn", "ns15n", "nt33n", "mftnn", \
    "mecln", "hinrn", "hpnvn", "hcvrn", 0 \
}
#define GT_GT_CUP_OPPONENTS_INIT { \
    "hnsnn", "vgr5n", "dvpgn", "mgtmn", "tspnn", "nv34n", \
    "sipbn", "mlnnn", 0 \
}

#define QM_ITEM_SAVE_REPLAY              5
#define QM_ITEM_RACE_GRID                6
#define QM_ITEM_RECORDS                  7
#define QM_ITEM_LOAD_GHOST               8
#define QM_ITEM_CHALLENGE_RECORDS        9
#define QM_SECONDARY_RECORD_COUNT        3
#define QM_TIME_ATTACK_REPLAY_SLOT       4
#define LAST_CHASE_VIEW                  2
#define ARCADE_REPLAY_THEATER_BGM        6
#define ARCADE_MACHINE_GROUP_SIZES_INIT  { 4, 4, 4, 4, 2, 4, 4, 4, 3, 3 }
#define ARCADE_MAKER_TILE_IDX_8          10
#define ARCADE_MAKER_TILE_IDX_9          9
#define LICENSE_MENU_SESSION_Y_OFF       40
#define LICENSE_MENU_RESULT_X_OFF        80
#define LICENSE_DESC_SCROLL_STEP         12
#define LICENSE_RECORDS_HEADER_Y_OFF     56
#define TUNE_PIT_CAR_NAME_X_OFF          32
#define TUNE_PIT_WEIGHT_X_OFF            152
#define TUNE_PIT_TIM_OFFSET              0x6000
#define CAR_SPEC_DB_ID_MUL               53
#define CAR_SPEC_DB_ID_SCALE             8
#define REPLAY_HEADER_COPY_BACK_OFF      232
#define GTMAIN_EXEC_STAGING_OFF          0x9078
#define PRIZE_CREDIT_INIT_COUNT          0
#define RACE_PARAMS_MODE_TO_OPTION_SIZE  1040
#define RESULT_SCREEN_LIST_X_OFF         164
#define PIT_ROW_TRANSMISSION             1
#define PIT_ROW_TUNE_FILE                2
#define GT_EVENT_RACE_PARAMS_DIFF_INIT \
    { { 100, 100, 100, 100 }, { 100, 100, 100, 100 }, { 95, 100, 95, 95 }, { 95, 100, 95, 95 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 200, 30, 15, 10, 10, 160, 20 } }, \
    { { 100, 100, 100, 100 }, { 100, 100, 100, 100 }, { 95, 100, 95, 95 }, { 95, 100, 95, 95 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 150, 30, 15, 10, 10, 120, 20 } }, \
    { { 100, 110, 100, 100 }, { 100, 100, 100, 100 }, { 95, 100, 95, 95 }, { 95, 130, 95, 95 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 150, 30, 15, 10, 10, 120, 20 } }
#define GT_ARCADE_CLASS_B_CARS_INIT { \
    "mgaln", "tsoan", "mecln", "tsoon", "nplon", "nt33n", \
    "ns15n", "ns14n", "tsgtn", "acoen", "afc7n", "ns23n", \
    "tsorn", "tsprn", "n18nn", "hpnen", "hinrn", "n180n", \
    "hpnvn", "hprvn", "afr7n", "mftnn", "nt32n", "nzx3n", \
    "nzxvn", "mfton", "mftxn", "ssvxn", "ssv4n", "ns13n", \
    "hinsn", "acosn", "tchsn", "n432n", "tmrln", "mgnon", \
    "mgton", "mgoon", "tm2sn", 0 \
}
#define ARCADE_TILES_INIT { \
    { 31, 0x7c3e1888, 0x00180078, 0x00180078 }, \
    { 31, 0x7c3f3000, 0x001800a0, 0x001800a0 }, \
    { 31, 0x7c7c4800, 0x00180070, 0x00180070 }, \
    { 31, 0x7c7d6000, 0x001800a0, 0x001800a0 }, \
    { 31, 0x7c7e7800, 0x001800e8, 0x001800e8 }, \
    { 31, 0x7c7f9000, 0x001800d8, 0x001800d8 }, \
    { 31, 0x7c3d1800, 0x00180088, 0x00180088 }, \
    { 31, 0x7c3c0000, 0x001800a8, 0x001800a8 }, \
    { 31, 0x7cbc4870, 0x00180090, 0x00180090 }, \
    { 31, 0x7cbe30a0, 0x00180060, 0x00180060 }, \
    { 31, 0x7cbda800, 0x00180098, 0x00180098 }, \
    { 31, 0x7cbfc000, 0x001800a0, 0x001800a0 }, \
    { 31, 0x7cfcd800, 0x00180078, 0x00180078 }, \
    { 31, 0x7e3d60f0, 0x00100010, 0x00100010 }, \
    { 31, 0x7e3e70f0, 0x00100010, 0x00100010 }, \
    { 31, 0x7e3f80e8, 0x00100010, 0x00100010 }, \
    { 31, 0x7e7cd0a0, 0x00100010, 0x00100010 }, \
    { 31, 0x7e7dd0b0, 0x00100010, 0x00100010 }, \
    { 31, 0x7e7ed0c0, 0x00100010, 0x00100010 }, \
    { 31, 0x7e7fd0d0, 0x00100010, 0x00100010 }, \
    { 31, 0x7ebcd0e0, 0x00100010, 0x00100010 }, \
    { 31, 0x7dbe00a8, 0x00100058, 0x00100058 }, \
    { 31, 0x7dbf60a0, 0x00180028, 0x00180028 }, \
    { 31, 0x7dfc60c8, 0x00180028, 0x00180028 }, \
    { 31, 0x7dfda898, 0x00100030, 0x00100030 }, \
    { 31, 0x7dfeb0c8, 0x00100030, 0x00100030 }, \
    { 31, 0x7dffc0a0, 0x00100030, 0x00100030 }, \
    { 31, 0x7e3cc0d0, 0x00100030, 0x00100030 } \
}
#define ARCADE_MACHINES_INIT { \
    {  0, 0x30, { 205, 255, 255, 0 }, 15, 280 }, \
    {  0, 0x10, { 205, 205, 155, 0 }, 14, 280 }, \
    {  0, 0x50, { 155, 155, 155, 0 }, 12, 205 }, \
    {  0, 0x80, { 105,  55, 155, 0 }, 13, 150 }, \
    {  1, 0x20, { 205, 255, 255, 0 },  6, 280 }, \
    {  1, 0x40, { 155, 155, 155, 0 },  7, 200 }, \
    {  1, 0x40, { 155, 105, 255, 0 },  5, 200 }, \
    {  1, 0x80, { 105, 105, 155, 0 },  4, 170 }, \
    {  2, 0x12, { 205, 255, 255, 0 },  0, 265 }, \
    {  2, 0x50, { 105, 155, 205, 0 },  1, 215 }, \
    {  2, 0x90, {  55,  55, 205, 0 },  2, 130 }, \
    {  2, 0x90, { 105, 105, 205, 0 },  3, 130 }, \
    {  3, 0x32, { 205, 255, 205, 0 },  9, 280 }, \
    {  3, 0x40, { 155, 255, 255, 0 }, 10, 230 }, \
    {  3, 0x40, { 155, 155, 255, 0 },  8, 200 }, \
    {  3, 0x80, { 105, 105, 205, 0 }, 11, 175 }, \
    {  4, 0x10, { 205, 255, 105, 0 }, 24, 340 }, \
    {  4, 0x10, { 205, 255, 105, 0 }, 25, 340 }, \
    {  4, 0x10, { 255, 255, 255, 0 }, 24, 280 }, \
    {  4, 0x10, { 255, 255, 255, 0 }, 24, 280 }, \
    {  5, 0x10, { 205, 205, 105, 0 }, 31, 289 }, \
    {  5, 0x10, { 255, 255, 155, 0 }, 30, 335 }, \
    {  5, 0x10, { 255, 255, 155, 0 }, 29, 335 }, \
    {  5, 0x10, { 255, 255,  55, 0 }, 32, 441 }, \
    {  6, 0x12, { 205, 205, 255, 0 }, 22, 280 }, \
    {  6, 0x30, { 155, 205, 205, 0 }, 20, 255 }, \
    {  6, 0x20, { 205, 205, 255, 0 }, 21, 245 }, \
    {  6, 0x50, { 105, 155, 155, 0 }, 23, 240 }, \
    {  7, 0x32, { 155, 255, 255, 0 }, 18, 280 }, \
    {  7, 0x32, { 155, 155, 205, 0 }, 16, 280 }, \
    {  7, 0x32, { 155, 255, 255, 0 }, 19, 280 }, \
    {  7, 0x32, { 155, 155, 255, 0 }, 17, 280 }, \
    { 10, 0x10, { 255, 255, 205, 0 }, 28, 223 }, \
    { 10, 0x10, { 255, 255, 205, 0 }, 27, 456 }, \
    { 10, 0x10, { 255, 255, 205, 0 }, 26, 400 }, \
    { 10, 0x10, { 255, 255, 255, 0 }, 27, 455 }, \
    {  9, 0x10, { 255, 255, 155, 0 }, 33, 355 }, \
    {  9, 0x10, { 255, 255, 205, 0 }, 34, 345 }, \
    {  9, 0x10, { 255, 255, 205, 0 }, 35, 340 }, \
    {  9, 0x10, { 255, 255, 255, 0 }, 35, 280 } \
}
#else
#define GT_FF_CUP_TARGET_TIMES_INIT          { 87052, 75320, 137087 }
#define GT_FR_CUP_TARGET_TIMES_INIT          { 72200, 82745, 120184 }
#define GT_4WD_CUP_TARGET_TIMES_INIT         { 94733, 119794, 89661 }
#define GT_NORMAL_CUP_TARGET_TIMES_INIT      { 57765, 106231, 51103, 74112, 118242 }
#define GT_TUNED_CUP_TARGET_TIMES_INIT       { 42404, 76176, 62814, 88572, 139284 }
#define GT_LIGHTWEIGHT_CUP_TARGET_TIMES_INIT { 40918, 60723, 85712 }
#define GT_US_JP_CUP_TARGET_TIMES_INIT       { 80949, 79176, 56165, 62595, 112730 }
#define GT_UK_JP_CUP_TARGET_TIMES_INIT       { 80949, 79176, 56165, 62595, 112730 }
#define GT_UK_US_CUP_TARGET_TIMES_INIT       { 80949, 79176, 56165, 62595, 112730 }
#define GT_MEGA_SPEED_TARGET_TIMES_INIT      { 54625, 62070, 55714 }
#define GT_SUNDAY_CUP_TARGET_TIMES_INIT      { 41926, 73768, 79156 }
#define GT_CLUBMAN_CUP_TARGET_TIMES_INIT     { 80611, 57576, 93433 }
#define GT_GT_CUP_TARGET_TIMES_INIT          { 110937, 76345, 84388, 86632 }
#define GT_WORLD_ENDURO_SPOT_TIMES_INIT      { \
    54284, 80907, 100389, 78194, 69579, 112728, 102334, 112728, \
    118242, 74482, 81167, 44727, 98977, 95234 \
}
#define GT_SSR11_ENDURO_CARS_SPLIT_IDX       14

#define GT_FF_CUP_OPPONENTS_INIT { \
    "hinrn", "hcvrn", "mftnn", "mecln", "hpnvn", "hcrxn", \
    "hcvon", "tlevn", "hdesn", "tstln", "tceln", "altsn", \
    "nprin", 0 \
}
#define GT_FR_CUP_OPPONENTS_INIT { \
    "afd7n", "tspnn", "tspon", "nzxsn", "afc7n", "ns14n", \
    "ns15n", "ns23n", "n180n", "n18nn", "tlvon", "ttron", 0 \
}
#define GT_4WD_CUP_OPPONENTS_INIT { \
    "siprn", "mlnon", "mlnnn", "slgan", "nplon", "tcegn", \
    "nr34n", "sipcn", "mgtmn", "ssvxn", 0 \
}
#define GT_NORMAL_CUP_OPPONENTS_INIT { \
    "hnsrn", "mlnon", "afd7n", "tchvn", "nn32n", "tspnn", \
    "nv34n", "hcvnn", 0 \
}
#define GT_TUNED_CUP_OPPONENTS_INIT { \
    "sipbn", "hnsnn", "afa7n", "mlnnn", "t-rdn", "nr34n", 0 \
}
#define GT_LIGHTWEIGHT_CUP_CARS_INIT { \
    "hinrn", "hcvrn", "mmgon", "h-rxn", "mmgrn", "hcvon", \
    "tlevn", "ttrnn", "tstln", "tlvon", "ttron", "ademn", 0 \
}
#define GT_US_JP_CUP_OPPONENTS_INIT { \
    "sipxr", "dvprr", "dvpgr", "n-00r", "ccrvr", "ccrcr", \
    "dcphn", "mlnnr", "nr32r", "ccamr", "mgntr", 0 \
}
#define GT_UK_JP_CUP_OPPONENTS_INIT { \
    "vgr5r", "vcrbr", "vgrfr", "hnsnr", "afa7r", "afd7r", \
    "tspnr", "tspor", "ld7cr", "ld7vr", "acoer", 0 \
}
#define GT_UK_US_CUP_OPPONENTS_INIT { \
    "vgr5r", "vcrbr", "vgrfr", "dvprr", "dvpgr", "ccrvr", \
    "ccrcr", "dcphn", "ccamr", "ld7cr", "ld7vr", 0 \
}
#define GT_MEGA_SPEED_OPPONENTS_INIT { \
    "hnssn", "tmr2n", "tspnn", "tspon", "nv34n", "tsoan", \
    "nzx2n", "acoen", "mgntn", 0 \
}
#define GT_SUNDAY_CUP_OPPONENTS_INIT { \
    "mmgon", "mmgrn", "tlevn", "hcvnn", "hcfon", "tstln", \
    "tmrln", "nq15n", "ademn", 0 \
}
#define GT_CLUBMAN_CUP_OPPONENTS_INIT { \
    "tmr2n", "nt33n", "hinrn", "sipcn", "ns15n", "hcvrn", \
    "mftnn", "mecln", "n18nn", "hpnvn", 0 \
}
#define GT_GT_CUP_OPPONENTS_INIT { \
    "vgr5n", "dvpgn", "sipbn", "hnsnn", "mlnnn", "tspnn", \
    "nv34n", "mgtmn", 0 \
}

#define QM_ITEM_SAVE_REPLAY              4
#define QM_ITEM_RACE_GRID                5
#define QM_ITEM_RECORDS                  6
#define QM_ITEM_LOAD_GHOST               7
#define QM_ITEM_CHALLENGE_RECORDS        8
#define QM_SECONDARY_RECORD_COUNT        6
#define QM_TIME_ATTACK_REPLAY_SLOT       3
#define LAST_CHASE_VIEW                  1
#define ARCADE_REPLAY_THEATER_BGM        5
#define ARCADE_MACHINE_GROUP_SIZES_INIT  { 4, 4, 4, 4, 4, 4, 2, 3, 3, 3 }
#define ARCADE_MAKER_TILE_IDX_8          8
#define ARCADE_MAKER_TILE_IDX_9          11
#define LICENSE_MENU_SESSION_Y_OFF       44
#define LICENSE_MENU_RESULT_X_OFF        96
#define LICENSE_DESC_SCROLL_STEP         18
#define LICENSE_RECORDS_HEADER_Y_OFF     65
#define TUNE_PIT_CAR_NAME_X_OFF          48
#define TUNE_PIT_WEIGHT_X_OFF            144
#define TUNE_PIT_TIM_OFFSET              0
#define CAR_SPEC_DB_ID_MUL               7
#define CAR_SPEC_DB_ID_SCALE             64
#define REPLAY_HEADER_COPY_BACK_OFF      228
#define GTMAIN_EXEC_STAGING_OFF          0x8078
#define PRIZE_CREDIT_INIT_COUNT          2
#define RACE_PARAMS_MODE_TO_OPTION_SIZE  1036
#define RESULT_SCREEN_LIST_X_OFF         128
#define PIT_ROW_TUNE_FILE                1
#define PIT_ROW_TRANSMISSION             2
#define GT_EVENT_RACE_PARAMS_DIFF_INIT \
    { { 100, 100, 100, 100 }, { 100, 100, 100, 100 }, { 85, 100, 85, 85 }, { 85, 100, 85, 85 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 250, 20, 8, 10, 5, 200, 12 } }, \
    { { 100, 110, 100, 100 }, { 100, 110, 100, 100 }, { 90, 90, 90, 90 }, { 100, 100, 100, 100 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 180, 20, 8, 10, 5, 150, 12 } }, \
    { { 100, 100, 100, 100 }, { 100, 100, 100, 100 }, { 95, 95, 95, 95 }, { 100, 100, 100, 100 }, 100, 1, { 0, 0, 0, 0, 0, 0, 0 }, { 180, 20, 8, 10, 5, 150, 12 } }
#define GT_ARCADE_CLASS_B_CARS_INIT { \
    "mgaln", "nplon", "nt33n", "hinrn", "tsoan", "afc7n", \
    "tsoon", "ns14n", "ns15n", "ns23n", "mftnn", "mecln", \
    "mfton", "mftxn", "nt32n", "acoen", "n180n", "n18nn", \
    "hpnvn", "afr7n", "hinsn", "nzx3n", "hpnen", "tsorn", \
    "nzxvn", "ns13n", "tsprn", "hprvn", "tsgtn", "n432n", \
    "acosn", "tmrln", "tchsn", "mgnon", "mgoon", "mgton", \
    "tm2sn", "ssvxn", "ssv4n", 0 \
}
#define ARCADE_TILES_INIT { \
    { 31, 0x7c3c0000, 0x001800a8, 0x001800a8 }, \
    { 31, 0x7c3d1800, 0x00180088, 0x00180088 }, \
    { 31, 0x7c3e1888, 0x00180078, 0x00180078 }, \
    { 31, 0x7c3f3000, 0x001800a0, 0x001800a0 }, \
    { 31, 0x7c7c4800, 0x00180070, 0x00180070 }, \
    { 31, 0x7c7d6000, 0x001800a0, 0x001800a0 }, \
    { 31, 0x7c7e7800, 0x001800e8, 0x001800e8 }, \
    { 31, 0x7c7f9000, 0x001800d8, 0x001800d8 }, \
    { 31, 0x7cbc4870, 0x00180090, 0x00180090 }, \
    { 31, 0x7cbd30a0, 0x0018005c, 0x0018005c }, \
    { 31, 0x7cbe60a0, 0x00180060, 0x00180060 }, \
    { 31, 0x7cbfa800, 0x00180060, 0x00180060 }, \
    { 31, 0x7cfca860, 0x00180090, 0x00180090 }, \
    { 31, 0x7cfd00a8, 0x00100010, 0x00100010 }, \
    { 31, 0x7cfe00b8, 0x00100010, 0x00100010 }, \
    { 31, 0x7cff00c8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d3c00d8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d3d00e8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d3e78e8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d3f88e8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d7c90d8, 0x00100010, 0x00100010 }, \
    { 31, 0x7d7dc000, 0x00100058, 0x00100058 }, \
    { 31, 0x7d7ec058, 0x00180028, 0x00180028 }, \
    { 31, 0x7d7fc080, 0x00180028, 0x00180028 }, \
    { 31, 0x7dbcc0a8, 0x00100030, 0x00100030 }, \
    { 31, 0x7dbdd000, 0x00100030, 0x00100030 }, \
    { 31, 0x7dbed0a8, 0x00100030, 0x00100030 }, \
    { 31, 0x7dbfd830, 0x00100030, 0x00100030 } \
}
#define ARCADE_MACHINES_INIT { \
    {  0, 0x32, { 155, 255, 255, 0 }, 18, 280 }, \
    {  0, 0x32, { 155, 155, 205, 0 }, 16, 280 }, \
    {  0, 0x32, { 155, 255, 255, 0 }, 19, 280 }, \
    {  0, 0x32, { 155, 155, 255, 0 }, 17, 280 }, \
    {  1, 0x12, { 205, 205, 255, 0 }, 22, 280 }, \
    {  1, 0x30, { 155, 205, 205, 0 }, 20, 255 }, \
    {  1, 0x20, { 205, 205, 255, 0 }, 21, 245 }, \
    {  1, 0x90, { 105,  55, 155, 0 }, 23, 130 }, \
    {  2, 0x30, { 205, 255, 255, 0 }, 15, 280 }, \
    {  2, 0x50, { 155, 155, 155, 0 }, 14, 205 }, \
    {  2, 0x50, { 155, 155, 155, 0 }, 12, 205 }, \
    {  2, 0x80, { 105,  55, 155, 0 }, 13, 150 }, \
    {  3, 0x20, { 205, 255, 255, 0 },  6, 280 }, \
    {  3, 0x40, { 155, 155, 155, 0 },  7, 200 }, \
    {  3, 0x40, { 155, 105, 255, 0 },  5, 200 }, \
    {  3, 0x80, { 105, 105, 155, 0 },  4, 170 }, \
    {  4, 0x12, { 205, 255, 255, 0 },  0, 265 }, \
    {  4, 0x50, { 105, 155, 205, 0 },  1, 215 }, \
    {  4, 0x90, {  55,  55, 205, 0 },  3, 130 }, \
    {  4, 0x80, { 105, 105, 255, 0 },  2, 170 }, \
    {  5, 0x32, { 205, 255, 205, 0 },  9, 280 }, \
    {  5, 0x30, { 155, 255, 255, 0 }, 10, 280 }, \
    {  5, 0x40, { 155, 155, 255, 0 },  8, 200 }, \
    {  5, 0x80, { 105, 105, 205, 0 }, 11, 175 }, \
    {  6, 0x10, { 205, 255, 105, 0 }, 24, 340 }, \
    {  6, 0x10, { 205, 255, 105, 0 }, 25, 340 }, \
    {  6, 0x10, { 255, 255, 255, 0 }, 24, 280 }, \
    {  6, 0x10, { 255, 255, 255, 0 }, 24, 280 }, \
    {  7, 0x10, { 205, 205, 105, 0 }, 31, 289 }, \
    {  7, 0x10, { 255, 255, 155, 0 }, 30, 335 }, \
    {  7, 0x10, { 255, 255, 155, 0 }, 29, 335 }, \
    {  7, 0x10, { 255, 255, 255, 0 }, 29, 280 }, \
    {  9, 0x10, { 255, 255, 205, 0 }, 28, 223 }, \
    {  9, 0x10, { 255, 255, 205, 0 }, 27, 456 }, \
    {  9, 0x10, { 255, 255, 205, 0 }, 26, 400 }, \
    {  9, 0x10, { 255, 255, 255, 0 }, 27, 455 }, \
    { 11, 0x10, { 255, 255, 155, 0 }, 32, 355 }, \
    { 11, 0x10, { 255, 255, 205, 0 }, 33, 345 }, \
    { 11, 0x10, { 255, 255, 205, 0 }, 34, 340 }, \
    { 11, 0x10, { 255, 255, 255, 0 }, 34, 280 } \
}
#endif

#if GT_LOCALE_US
#define GT_INTRO_CAM_FRAMES_A_INIT { 108, 336 }
#define GT_INTRO_CAM_FRAMES_B_INIT { -1, 443 }
#elif GT_LOCALE_EU
#define GT_INTRO_CAM_FRAMES_A_INIT { 90, 280 }
#define GT_INTRO_CAM_FRAMES_B_INIT { -1, 370 }
#else
#define GT_INTRO_CAM_FRAMES_A_INIT { 78, 288 }
#define GT_INTRO_CAM_FRAMES_B_INIT { -1, 366 }
#endif

#if GT_LOCALE_EU
#define START_CAM_DELAY         100
#define CAM_SPEED_LIMIT         13926
#define AI_START_GRACE_TIME     2000
#define GAP_SECTOR_INIT_TIME    0x157529ff
#define DOPPLER_C_SOUND_2VBLANK 0xd998
#define DOPPLER_C_SOUND_1VBLANK 0x6ccc
#define ENGINE_SOUND_ADSR_INIT  0x7000f
#else
#define START_CAM_DELAY         120
#define CAM_SPEED_LIMIT         11605
#define AI_START_GRACE_TIME     6000
#define GAP_SECTOR_INIT_TIME    0x405f7dfd
#define DOPPLER_C_SOUND_2VBLANK 0xb554
#define DOPPLER_C_SOUND_1VBLANK 0x5aaa
#define ENGINE_SOUND_ADSR_INIT  0x3000f
#endif

#endif
