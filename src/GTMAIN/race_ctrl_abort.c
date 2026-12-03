#include "race_ctrl.h"
#include "gtmain_internal.h"
#include "car_physics.h"

int car_set_drive_mode();

void race_ctrl_abort(int car)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_ABORTED;
    car_set_drive_mode(car, DRIVE_MODE_5);
}
