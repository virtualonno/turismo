#include "gtmain_internal.h"
#include "race_finish_phase.h"
#include "region.h"

extern int g_gtmain_is_single_race_flag;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;
extern int g_gtmain_active_stage_phase;

void championship_finish(void)
{
    unsigned char stage;
    int base_key;
    int single_race;
    int phase;
    int fps;

    stage = *(unsigned char *)&g_gtmain_active_stage_phase;
    if (stage != 2) {
        if (stage == 0) {
            base_key = championship_qualifying_target();
            generate_qualifying_times(base_key);
            g_gtmain_finish_phase = RACE_FINISH_BANNER;
        } else {
            single_race = *(char *)&g_gtmain_is_single_race_flag;
            if (single_race == 0) {
                phase = RACE_FINISH_STANDINGS;
            } else {
                phase = RACE_FINISH_BANNER;
            }
            g_gtmain_finish_phase = phase;
        }
        fps = frame_rate;
        g_gtmain_finish_phase_timer = fps * CHAMPIONSHIP_FINISH_SECONDS;
        sort_race_standings();
        record_player_positions();
        commit_player_positions();
        snapshot_race_standings();
    }
}
