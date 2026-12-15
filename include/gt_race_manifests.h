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
#define RACE_PARAMS_UNUSED2_SIZE         1040
#define RESULT_SCREEN_LIST_X_OFF         164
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
#define RACE_PARAMS_UNUSED2_SIZE         1036
#define RESULT_SCREEN_LIST_X_OFF         128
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
