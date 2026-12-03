/*
 * Regional compile-time constants shared across the Japan, North America,
 * and Europe builds (`VERSION_US`, `VERSION_EU`, `VERSION_WEST`, `REGION_PAL`).
 */
#ifndef GT_REGION_H
#define GT_REGION_H

#ifdef REGION_PAL
#define PAL_Y_OFFSET            16
#define FPS_FULL                50
#define FPS_HALF                25
#define PHYS_DT_FULL            1310
#define PHYS_DT_HALF            2621
#define RACE_CLOCK_STEP_HALF    0x14
#define RACE_CLOCK_STEP_FULL    0x28
#define REPLAY_LABEL_Y          0xe4
#define RESULT_BANNER_CAPTION_Y 4
#define RESULT_BANNER_TOP_H     16
#define RESULT_BANNER_SUB_H     40
#define GTOS_MENU_DISP_MODE     0x21
#else
#define PAL_Y_OFFSET            0
#define FPS_FULL                60
#define FPS_HALF                30
#define PHYS_DT_FULL            1092
#define PHYS_DT_HALF            2184
#define RACE_CLOCK_STEP_HALF    0x32
#define RACE_CLOCK_STEP_FULL    0x64
#define REPLAY_LABEL_Y          0xd8
#define RESULT_BANNER_CAPTION_Y 12
#define RESULT_BANNER_TOP_H     24
#define RESULT_BANNER_SUB_H     48
#define GTOS_MENU_DISP_MODE     1
#endif

#ifdef VERSION_WEST
#define CAR_RECORD_SIZE             424
#define START_COUNTDOWN             9
#define FINISH_BANNER_SECONDS       8
#define CHAMPIONSHIP_FINISH_SECONDS 8
#define REPLAY_LABEL_X              0x10
#define COURSE_PREVIEW_TIM_HIFI     0x2c
#define COURSE_PREVIEW_TIM_NORMAL   0x24
#else
#define CAR_RECORD_SIZE             448
#define START_COUNTDOWN             8
#define FINISH_BANNER_SECONDS       7
#define CHAMPIONSHIP_FINISH_SECONDS 5
#define REPLAY_LABEL_X              0x0c
#define COURSE_PREVIEW_TIM_HIFI     0x2b
#define COURSE_PREVIEW_TIM_NORMAL   0x23
#endif

#ifdef VERSION_EU
#define SAVE_PRODUCT_CODE "BESCES-00984GT"
#elif defined(VERSION_US)
#define SAVE_PRODUCT_CODE "BASCUS-94194GT"
#else
#define SAVE_PRODUCT_CODE "BISCPS-10045GT"
#endif

#endif
