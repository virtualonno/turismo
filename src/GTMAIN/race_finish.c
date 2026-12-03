#include "gtmain_internal.h"
#include "game_mode.h"

extern unsigned char g_gtmain_us_active_event_kind;

void race_finish(void)
{
    unsigned char mode;

    g_gtmain_us_race_finished_flag = 1;
    if (replay_mode == 0) {
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
    }
    mode = *(unsigned char *)&g_gtmain_us_active_event_kind;
    switch (mode) {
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
