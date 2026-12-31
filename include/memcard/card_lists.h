#ifndef CARD_LISTS_H
#define CARD_LISTS_H

#include "tuning/setting.h"
#include "ui/scroll_menu.h"

/* The lists are built in work space after the card blocks, not saved to disk.
   Two blocks hold a settings file; a replay file can span all 15 user blocks. */
#define CARD_BLOCK_BYTES 8192
struct SettingListBuffer {
    struct SettingData file;
    char unused[2 * CARD_BLOCK_BYTES - sizeof(struct SettingData)];
    struct ScrollMenuItem items[SETTING_SLOTS + 4];
    signed char flags[SETTING_SLOTS + 4];
};

struct ReplayListBuffer {
    char file[15 * CARD_BLOCK_BYTES];
    struct ScrollMenuItem items[1];
};

#endif
