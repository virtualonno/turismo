/*
 * Regional compile-time constants shared across the Japan, North America,
 * and Europe builds (`VERSION_US`, `VERSION_EU`, `VERSION_WEST`, `REGION_PAL`).
 */
#ifndef GT_REGION_H
#define GT_REGION_H

#ifdef REGION_PAL
#define PAL_Y_OFFSET  16
#define FPS_FULL      50
#define FPS_HALF      25
#define PHYS_DT_FULL  1310
#define PHYS_DT_HALF  2621
#else
#define PAL_Y_OFFSET  0
#define FPS_FULL      60
#define FPS_HALF      30
#define PHYS_DT_FULL  1092
#define PHYS_DT_HALF  2184
#endif

#ifdef VERSION_WEST
#define CAR_RECORD_SIZE  424
#define START_COUNTDOWN  9
#else
#define CAR_RECORD_SIZE  448
#define START_COUNTDOWN  8
#endif

#endif
