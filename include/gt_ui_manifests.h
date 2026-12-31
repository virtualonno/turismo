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
#define MENU_STATUS_SUB_X                110
#define CLEAR_INFO_DIFFICULTY_SPRITES_INIT { \
    SPRITE_25(0x7ca42790u, 16, 16), \
    SPRITE_25(0x7ca527a0u, 16, 16), \
    SPRITE_25(0x7c672780u, 16, 16) \
}
#define CLEAR_INFO_CARD_BADGE_SPRITE_INIT SPRITE_25(0x7ca627b0u, 48, 12)
#define CLEAR_INFO_LOCKED_SPRITE_INIT     SPRITE_25(0x7ca727e0u, 24, 32)
#define CLEAR_INFO_COURSE_ICON_SPRITES_INIT { \
    SPRITE_25(0x7ce43400u, 56, 24), \
    SPRITE_25(0x7ce53438u, 56, 24), \
    SPRITE_25(0x7ce63770u, 56, 24), \
    SPRITE_25(0x7ce737a8u, 56, 24), \
    SPRITE_25(0x7d244c00u, 56, 24), \
    SPRITE_25(0x7d254c38u, 56, 24), \
    SPRITE_25(0x7d264f70u, 56, 24), \
    SPRITE_25(0x7d274fa8u, 56, 24) \
}
#define GTOS_CTRL_BUTTON_SPRITES_INIT { \
    { 25, 0x7da447e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7da547f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7da657e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7da757f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7de467e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7de567f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7de677e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7de77c00u, 32, 16, 0x00100020u }, \
    { 25, 0x7e247c20u, 32, 16, 0x00100020u }, \
    { 25, 0x7e257c40u, 32, 16, 0x00100020u }, \
    { 25, 0x7e267f60u, 32, 16, 0x00100020u }, \
    { 25, 0x7e277f80u, 32, 16, 0x00100020u }, \
    { 25, 0x7e647fa0u, 32, 16, 0x00100020u }, \
    { 25, 0x7e657fc0u, 32, 16, 0x00100020u }, \
    { 25, 0x7e6687e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7e678c00u, 32, 16, 0x00100020u }, \
    { 25, 0x7ea48c20u, 32, 16, 0x00100020u }, \
    { 25, 0x7ea58c40u, 32, 16, 0x00100020u }, \
    { 25, 0x7ea68f60u, 16, 16, 0x00100010u }, \
    { 25, 0x7ea78f70u, 16, 16, 0x00100010u }, \
    { 25, 0x7ee48f80u, 16, 16, 0x00100010u }, \
    { 25, 0x7ee58f90u, 16, 16, 0x00100010u }, \
    { 25, 0x7ee68fa0u, 16, 16, 0x00100010u }, \
    { 25, 0x7ee78fb0u, 16, 16, 0x00100010u }, \
    { 25, 0x7f248fc0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f259c00u, 64, 40, 0x00280040u }, \
    { 25, 0x7f269f40u, 64, 40, 0x00280040u }, \
    { 25, 0x7f279f80u, 64, 40, 0x00280040u }, \
    { 25, 0x7f6497e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f659fc0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f66a7e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f67afc0u, 32, 16, 0x00100020u }, \
    { 25, 0x7fa4b7e0u, 12, 12, 0x000c000cu } \
}
#define GTOS_ANALOG_GAUGE_CURSOR_SPRITE_INIT { 25, 0x7fa527f8u, 8, 6, 0x00060008u }
#define GTOS_FRONTEND_ICON_MID_INIT \
    { 0, 8, { 0, 0, 40, 0, 0, 0 }, 0x00100048u, 0x00000000u }, \
    { 0, 8, { 112, 0, 24, 0, 0, 0 }, 0x00100050u, 0x00000000u }, \
    { 0, 8, { 192, 0, 24, 0, 0, 0 }, 0x00100040u, 0x00000000u }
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
#define MENU_STATUS_SUB_X                127
#define CLEAR_INFO_DIFFICULTY_SPRITES_INIT { \
    SPRITE_25(0x7c260090u, 16, 16), \
    SPRITE_25(0x7c2700a0u, 16, 16), \
    SPRITE_25(0x7c250080u, 16, 16) \
}
#define CLEAR_INFO_CARD_BADGE_SPRITE_INIT SPRITE_25(0x7c6400b0u, 48, 12)
#define CLEAR_INFO_LOCKED_SPRITE_INIT     SPRITE_25(0x7c6500e0u, 24, 32)
#define CLEAR_INFO_COURSE_ICON_SPRITES_INIT { \
    SPRITE_25(0x7c660d00u, 56, 24), \
    SPRITE_25(0x7c670d38u, 56, 24), \
    SPRITE_25(0x7ca41070u, 56, 24), \
    SPRITE_25(0x7ca510a8u, 56, 24), \
    SPRITE_25(0x7ca62500u, 56, 24), \
    SPRITE_25(0x7ca72538u, 56, 24), \
    SPRITE_25(0x7ce42870u, 56, 24), \
    SPRITE_25(0x7ce528a8u, 56, 24) \
}
#define GTOS_CTRL_BUTTON_SPRITES_INIT { \
    { 25, 0x7d2620e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7d2720f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7d6430e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7d6530f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7d6640e0u, 16, 16, 0x00100010u }, \
    { 25, 0x7d6740f0u, 16, 16, 0x00100010u }, \
    { 25, 0x7da450e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7da55500u, 32, 16, 0x00100020u }, \
    { 25, 0x7da65520u, 32, 16, 0x00100020u }, \
    { 25, 0x7da75540u, 32, 16, 0x00100020u }, \
    { 25, 0x7de45860u, 32, 16, 0x00100020u }, \
    { 25, 0x7de55880u, 32, 16, 0x00100020u }, \
    { 25, 0x7de658a0u, 32, 16, 0x00100020u }, \
    { 25, 0x7de758c0u, 32, 16, 0x00100020u }, \
    { 25, 0x7e2460e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7e256500u, 32, 16, 0x00100020u }, \
    { 25, 0x7e266520u, 32, 16, 0x00100020u }, \
    { 25, 0x7e276540u, 32, 16, 0x00100020u }, \
    { 25, 0x7e646860u, 16, 16, 0x00100010u }, \
    { 25, 0x7e656870u, 16, 16, 0x00100010u }, \
    { 25, 0x7e666880u, 16, 16, 0x00100010u }, \
    { 25, 0x7e676890u, 16, 16, 0x00100010u }, \
    { 25, 0x7ea468a0u, 16, 16, 0x00100010u }, \
    { 25, 0x7ea568b0u, 16, 16, 0x00100010u }, \
    { 25, 0x7ea668c0u, 32, 16, 0x00100020u }, \
    { 25, 0x7ea77500u, 64, 40, 0x00280040u }, \
    { 25, 0x7ee47840u, 64, 40, 0x00280040u }, \
    { 25, 0x7ee57880u, 64, 40, 0x00280040u }, \
    { 25, 0x7ee670e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7ee778c0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f2480e0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f2588c0u, 32, 16, 0x00100020u }, \
    { 25, 0x7f2690e0u, 12, 12, 0x000c000cu } \
}
#define GTOS_ANALOG_GAUGE_CURSOR_SPRITE_INIT { 25, 0x7f2700f8u, 8, 6, 0x00060008u }
#define GTOS_FRONTEND_ICON_MID_INIT \
    { 0, 8, { 112, 0, 24, 0, 0, 0 }, 0x00100050u, 0x00000000u }, \
    { 0, 8, { 192, 0, 24, 0, 0, 0 }, 0x00100040u, 0x00000000u }, \
    { 0, 8, { 0, 0, 40, 0, 0, 0 }, 0x00100048u, 0x00000000u }
#endif

#if GT_LOCALE_EU
#define GTEND_DRAW_TIMER_TARGET        0x4e20
#define MENU_STATUS_WEST_SUB_Y         436
#define OPENING_MOVIE_DECODE_Y_OFF     48
#define TITLE_TILES_WEST_INIT { \
    { 14, 14, 14, 14, 14, 14 }, \
    { 17, 17, 17, 17, 17, 17 }, \
    { 18, 22, 19, 20, 22, 21 }, \
    { 23, 27, 24, 25, 27, 26 }, \
    { 29, 29, 29, 29, 29, 29 }, \
    { 31, 31, 31, 31, 31, 31 }, \
    { 35, 35, 35, 32, 33, 34 }, \
    { 39, 39, 39, 36, 37, 38 } \
}
#else
#define GTEND_DRAW_TIMER_TARGET        0x1838
#define MENU_STATUS_WEST_SUB_Y         412
#define OPENING_MOVIE_DECODE_Y_OFF     24
#define TITLE_TILES_WEST_INIT { \
    { 12, 12, 12, 12, 12, 12 }, \
    { 15, 15, 15, 15, 15, 15 }, \
    { 18, 22, 19, 20, 22, 21 }, \
    { 23, 27, 24, 25, 27, 26 }, \
    { 28, 28, 28, 28, 28, 28 }, \
    { 30, 30, 30, 30, 30, 30 }, \
    { 35, 35, 35, 32, 33, 34 }, \
    { 39, 39, 39, 36, 37, 38 } \
}
#endif

#if GT_LOCALE_EU
#define CREDITS_SPACER_HEIGHT          62
#define CREDITS_HOLD_FRAMES            75
#define TRADE_PRICE_Y                  221
#define MENU_STATUS_SUB_Y              436
#define CREDITS_PRE_HEADING            210
#define CREDITS_PRE_ROLE               58
#define CREDITS_PRE_PERSON             14
#define CREDITS_PRE_SUBITEM            2
#define CREDITS_PRE_TITLE_LARGE        60
#define CREDITS_PRE_TITLE_SMALL        14
#define CREDITS_POST_HEADING           88
#define CREDITS_POST_LARGE             26
#define CREDITS_POST_SMALL             12
#elif GT_LOCALE_US
#define CREDITS_SPACER_HEIGHT          82
#define CREDITS_HOLD_FRAMES            90
#define TRADE_PRICE_Y                  205
#define MENU_STATUS_SUB_Y              412
#define CREDITS_PRE_HEADING            240
#define CREDITS_PRE_ROLE               76
#define CREDITS_PRE_PERSON             20
#define CREDITS_PRE_SUBITEM            4
#define CREDITS_PRE_TITLE_LARGE        84
#define CREDITS_PRE_TITLE_SMALL        20
#define CREDITS_POST_HEADING           100
#define CREDITS_POST_LARGE             26
#define CREDITS_POST_SMALL             12
#else
#define CREDITS_SPACER_HEIGHT          104
#define CREDITS_HOLD_FRAMES            150
#define TRADE_PRICE_Y                  212
#define MENU_STATUS_SUB_Y              410
#define CREDITS_PRE_HEADING            500
#define CREDITS_PRE_ROLE               104
#define CREDITS_PRE_PERSON             26
#define CREDITS_PRE_SUBITEM            6
#define CREDITS_PRE_TITLE_LARGE        104
#define CREDITS_PRE_TITLE_SMALL        26
#define CREDITS_POST_HEADING           100
#define CREDITS_POST_LARGE             25
#define CREDITS_POST_SMALL             13
#endif

#endif
