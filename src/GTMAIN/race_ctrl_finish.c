#include "race_ctrl.h"
#include "gtmain_internal.h"

int car_set_drive_mode();

enum {
    RC_FIN_MODE_LAPS = 3,
    RC_FIN_MODE_SECTORS = 4
};

void race_ctrl_finish(int car)
{
    int mode;
    g_gtmain_race_ctrl_state.state = RACE_CTRL_FINISHED;
    switch (g_gtmain_race_ctrl_state.mode) {
    case RC_FIN_MODE_LAPS:
        mode = DRIVE_FINISHED;
        break;
    case RC_FIN_MODE_SECTORS:
        mode = DRIVE_MODE_6;
        break;
    default:
        mode = DRIVE_MODE_5;
        break;
    }
    car_set_drive_mode(car, mode);
}
