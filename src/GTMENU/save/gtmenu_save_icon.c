#include "save_icons.h"
#include "memcard/mc_game_icon_lzss.inc"
#include "memcard/mc_replay_icon_lzss.inc"
#include "memcard/mc_setting_icon_lzss.inc"

struct SaveIcons k_gtmenu_mc_save_icon_data = {
    { MC_GAME_ICON_LZSS_INIT },
    { MC_REPLAY_ICON_LZSS_INIT },
    { MC_SETTING_ICON_LZSS_INIT },
};
