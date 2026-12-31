#include "gt_config.h"
#include "../gtmain_internal.h"
#include "race/game_mode.h"

void race_finish(void)
{
    unsigned char event_kind;

#if GT_LOCALE_WEST
    g_gtmain_us_race_finished_flag = 1;
#endif
    if (replay_mode == 0) {
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
    }
    event_kind = *(unsigned char *)&g_gtmain_active_event_kind;
    switch (event_kind) {
    case GAME_MODE_ARCADE:
        arcade_finish();
        play_finish_track();
        break;
    case GAME_MODE_TIME_TRIAL:
        time_attack_finish();
        play_finish_track();
        break;
    case GAME_MODE_2P_BATTLE:
        battle_finish();
        play_finish_track();
        break;
    case GAME_MODE_CHAMPIONSHIP:
        championship_finish();
        play_finish_track();
        break;
    case GAME_MODE_SPECIAL_EVENT:
        special_event_finish();
        break;
    }
}
