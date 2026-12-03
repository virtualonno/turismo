/* License test control: the test's mode, target and limit, and its result time. */
#include "race_ctrl.h"
#include "gtmain_internal.h"


enum {
    RACE_CTRL_MODE_STOP_ZONE = 1,
    RACE_CTRL_MODE_SPLIT_TIME = 2,
    RACE_CTRL_MODE_BEST_LAP = 3,
    RACE_CTRL_MODE_TARGET_LAP = 4
};

int race_ctrl_init(int mode, CarPhys *car, int target, int limit)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_RESET;
    g_gtmain_race_ctrl_state.mode = mode;
    g_gtmain_race_ctrl_state.target = target;
    g_gtmain_race_ctrl_state.limit = limit;
    g_gtmain_race_ctrl_state.time = 0x157529ff;
    if (mode == RACE_CTRL_MODE_TARGET_LAP) {
        int dist = oval_track_distance(car->pos);
        car->course_dist = dist;
        if (dist <= 0x3dffff) {
            car->lap = 1;
        }
    }
    return 0;
}

void race_ctrl_record_split_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        break;
    }
}

void race_ctrl_record_lap_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        break;
    }
}

void race_ctrl_record_target_time(int lap, int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        if (g_gtmain_race_ctrl_state.target == lap) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    }
}
