#include "car_physics.h"
int car_set_drive_mode(void *car, int mode);

static int car_enter_race_state(int car)
{
    return car_set_drive_mode(car, DRIVE_RACE);
}
