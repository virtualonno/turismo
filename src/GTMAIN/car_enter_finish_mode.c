#include "car_physics.h"
int car_set_drive_mode(void *car, int mode);

static int car_enter_finish_mode(int car)
{
    return car_set_drive_mode(car, DRIVE_FINISHED);
}
