#ifndef MENU_SFX_H
#define MENU_SFX_H

/* Logical menu cues mapped to the active menu sound bank. */
enum MenuSfx {
    MENU_SFX_CURSOR = 0,
    MENU_SFX_SLIDE = 1,
    MENU_SFX_BACK = 2,
    MENU_SFX_CANCEL = 3,
    MENU_SFX_SELECT = 4,
    MENU_SFX_CONFIRM = 5,
    MENU_SFX_ERROR = 6
};

/* The purchase and sale cues each start a left/right pair. */
enum ShopSfx {
    SHOP_SFX_CAR_WASH = 7,
    SHOP_SFX_BUY = 8,
    SHOP_SFX_SELL = 10
};

enum PrizeSfx {
    PRIZE_SFX_COUNT = 31,
    PRIZE_SFX_COUNT_ALT = 32,
    PRIZE_SFX_COUNT_DONE = 33
};

void menu_play_sfx(int index);
void menu_play_sfx_gtmenu(int id);

#endif
