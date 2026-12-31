/*
 * Regional compile-time constants shared across the Japan, North America,
 * and Europe builds (`VERSION_US`, `VERSION_EU`, `VERSION_WEST`, `REGION_PAL`).
 */
#ifndef GT_REGION_H
#define GT_REGION_H

#include "gt_config.h"

#if GT_VIDEO_PAL
#define PAL_Y_OFFSET            16
#define PAL_PACKED_Y_OFFSET     0x00100000
#define MENU_DISP_HEIGHT        512
#define GTMAIN_HUD_PAL_Y_SHIFT  8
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
#define GTOS_STATE_FRAME_RATE   50
#else
#define PAL_Y_OFFSET            0
#define PAL_PACKED_Y_OFFSET     0
#define MENU_DISP_HEIGHT        480
#define GTMAIN_HUD_PAL_Y_SHIFT  0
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
#define GTOS_STATE_FRAME_RATE   60
#endif

#if GT_LOCALE_WEST
#define CAR_RECORD_SIZE             424
#define CAR_MAKE_NAME_OFF           0x188
#define CAR_MODEL_NAME_OFF          0x18c
#define PART_VAR_TAIL_EXTRA         0
#define START_COUNTDOWN             9
#define FINISH_BANNER_SECONDS       8
#define CHAMPIONSHIP_FINISH_SECONDS 8
#define REPLAY_LABEL_X              0x10
#define COURSE_PREVIEW_TIM_HIFI     0x2c
#define COURSE_PREVIEW_TIM_NORMAL   0x24
#define MENU_SYS_ICON_COUNT         27
#define MENU_SPECIAL_ICON_BASE      24
#define MENU_TROPHY_ICON_BASE       19
#define MENU_EVENT_BADGE_ICON       0x17
#define GTOS_STATE_CHECKSUM_SIZE    0xb398
#define GTOS_STATE_MAGIC            0x47546f73
#define GTOS_STATE_CHECKSUM_OFFSET  0xb398
#define GTOS_STATE_PAD_SIZE         0x24
#define CAR_SETUP_TAIL_PAD_16_20    0x10
#define CAR_SETUP_TAIL_PAD_14_18    14
#define CAR_SETUP_TAIL_PAD_28_32    0x1c
#define CAR_DB_NAME_ENTRY_SIZE      424
#define MC_REPLAY_USAGE_BAR_Y_OFF   190
#define MC_SAVE_ICON_FLAG           0x11
#define IS_SCREEN_Y_16_MODE(m)      ((m) == 7 || (m) == 37)
#define AUDIO_SETTING_ENABLED(v)    ((v) != 0)
#else
#define CAR_RECORD_SIZE             448
#define CAR_MAKE_NAME_OFF           0x18c
#define CAR_MODEL_NAME_OFF          0x194
#define PART_VAR_TAIL_EXTRA         4
#define START_COUNTDOWN             8
#define FINISH_BANNER_SECONDS       7
#define CHAMPIONSHIP_FINISH_SECONDS 5
#define REPLAY_LABEL_X              0x0c
#define COURSE_PREVIEW_TIM_HIFI     0x2b
#define COURSE_PREVIEW_TIM_NORMAL   0x23
#define MENU_SYS_ICON_COUNT         25
#define MENU_SPECIAL_ICON_BASE      22
#define MENU_TROPHY_ICON_BASE       17
#define MENU_EVENT_BADGE_ICON       0x15
#define GTOS_STATE_CHECKSUM_SIZE    0xb394
#define GTOS_STATE_MAGIC            0x47544f53
#define GTOS_STATE_CHECKSUM_OFFSET  0xb394
#define GTOS_STATE_PAD_SIZE         0x28
#define CAR_SETUP_TAIL_PAD_16_20    0x14
#define CAR_SETUP_TAIL_PAD_14_18    18
#define CAR_SETUP_TAIL_PAD_28_32    0x20
#define CAR_DB_NAME_ENTRY_SIZE      448
#define MC_REPLAY_USAGE_BAR_Y_OFF   186
#define MC_SAVE_ICON_FLAG           0x13
#define IS_SCREEN_Y_16_MODE(m)      ((m) == 6)
#define AUDIO_SETTING_ENABLED(v)    ((v) == 0)
#endif

#if GT_LOCALE_EU
#define SAVE_PRODUCT_CODE      "BESCES-00984GT"
#define SAVE_SETTING_CODE      "BESCES-00984CS"
#define SAVE_REPLAY_CODE       "BESCES-00984RT"
#define MENU_DISP_VIDEO_MODE   47
#define ENDING_DISP_VIDEO_MODE 46
#define TITLE_DISP_VIDEO_MODE  54
#elif GT_LOCALE_US
#define SAVE_PRODUCT_CODE      "BASCUS-94194GT"
#define SAVE_SETTING_CODE      "BASCUS-94194CS"
#define SAVE_REPLAY_CODE       "BASCUS-94194RT"
#define MENU_DISP_VIDEO_MODE   14
#define ENDING_DISP_VIDEO_MODE 14
#define TITLE_DISP_VIDEO_MODE  22
#else
#define SAVE_PRODUCT_CODE      "BISCPS-10045GT"
#define SAVE_SETTING_CODE      "BISCPS-10045CS"
#define SAVE_REPLAY_CODE       "BISCPS-10045RT"
#define MENU_DISP_VIDEO_MODE   13
#define ENDING_DISP_VIDEO_MODE 13
#define TITLE_DISP_VIDEO_MODE  21
#endif

#endif
