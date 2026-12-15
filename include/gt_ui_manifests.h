#ifndef GT_UI_MANIFESTS_H
#define GT_UI_MANIFESTS_H

#include "gt_config.h"

/* Menu layout, ending credits, and title screen constants. */

#if GT_LOCALE_WEST
#define BOOT_RECORD_TIME_1           0x00013a74
#define BOOT_RECORD_TIME_4           0x0001fbd0
#define BOOT_GTZIP_UNPACK_BUF_SIZE   0x50000
#define CREDITS_SMALL_FONT_HEIGHT    20
#define MENU_TEST_PAGE_BGM           3
#define MENU_WASH_PAGE_BGM           2
#define CAR_POWER_BAR_X              0x1fe
#define OPENING_MOVIE_RING_COUNT     76
#define TITLE_IDLE_DEMO_SECONDS      30
#define TITLE_ITEM_IMAGE_BYTES       27840
#define ARCADE_BONUS_COURSE_FILE     0x53
#define PAD_CONFIG_COL_LEFT_X_OFF    102
#define PAD_CONFIG_COL_RIGHT_X_OFF   86
#define MC_GAME_DATA_TITLE_STR       "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1"
#define GTOS_PAD_CFG_P1_BACK_OFF     114
#define GTOS_PAD_CFG_P2_BACK_OFF     73
#define CLEAR_INFO_BONUS_SPRITES_INIT { \
    SPRITE_25(0x7d646400u, 56, 24), \
    SPRITE_25(0x7d656438u, 56, 24), \
    SPRITE_25(0x7d666770u, 56, 24), \
    SPRITE_25(0x7d6767a8u, 56, 24) \
}
#define MENU_CURSOR_PALETTE_EXTRA_INIT \
    { 2, 2, 3 }, \
    { 3, 6, 6 }, \
    { 3, 3, 0 }, \
    { 4, 0, 4 }, \
    { 6, 6, 6 }
#else
#define BOOT_RECORD_TIME_1           0x000135c4
#define BOOT_RECORD_TIME_4           0x0001f2d4
#define BOOT_GTZIP_UNPACK_BUF_SIZE   0x28000
#define CREDITS_SMALL_FONT_HEIGHT    19
#define MENU_TEST_PAGE_BGM           2
#define MENU_WASH_PAGE_BGM           3
#define CAR_POWER_BAR_X              0x17e
#define OPENING_MOVIE_RING_COUNT     77
#define TITLE_IDLE_DEMO_SECONDS      15
#define TITLE_ITEM_IMAGE_BYTES       26880
#define ARCADE_BONUS_COURSE_FILE     0x3f
#define PAD_CONFIG_COL_LEFT_X_OFF    94
#define PAD_CONFIG_COL_RIGHT_X_OFF   78
#define MC_GAME_DATA_TITLE_STR       "\xa3\xc7\xa3\xd4\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf"
#define GTOS_PAD_CFG_P1_BACK_OFF     116
#define GTOS_PAD_CFG_P2_BACK_OFF     75
#define CLEAR_INFO_BONUS_SPRITES_INIT { \
    SPRITE_25(0x7ce73d38u, 56, 24), \
    SPRITE_25(0x7ce63d00u, 56, 24), \
    SPRITE_25(0x7d244070u, 56, 24), \
    SPRITE_25(0x7d2540a8u, 56, 24) \
}
#define MENU_CURSOR_PALETTE_EXTRA_INIT \
    { 2, 2, 3 }, \
    { 3, 6, 6 }, \
    { 3, 3, 0 }, \
    { 0, 3, 3 }, \
    { 6, 6, 6 }
#endif

#if GT_LOCALE_EU
#define GTEND_DRAW_TIMER_TARGET        0x4e20
#define MENU_STATUS_WEST_SUB_Y         436
#define OPENING_MOVIE_DECODE_Y_OFF     48
#else
#define GTEND_DRAW_TIMER_TARGET        0x1838
#define MENU_STATUS_WEST_SUB_Y         412
#define OPENING_MOVIE_DECODE_Y_OFF     24
#endif

#if GT_LOCALE_EU
#define CREDITS_SPACER_HEIGHT          62
#define CREDITS_HOLD_FRAMES            75
#define TRADE_PRICE_Y                  221
#elif GT_LOCALE_US
#define CREDITS_SPACER_HEIGHT          82
#define CREDITS_HOLD_FRAMES            90
#define TRADE_PRICE_Y                  205
#else
#define CREDITS_SPACER_HEIGHT          104
#define CREDITS_HOLD_FRAMES            150
#define TRADE_PRICE_Y                  212
#endif

#endif
