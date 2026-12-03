#include "car_physics.h"
/* Stores a car configuration's physics mode. */

void car_set_physics_mode(CarCfg *cfg, int mode)
{
    cfg->physics_mode = mode;
}

/* Sets a car's control mode and the drive mode it starts in. */

enum {
    CTRL_MODE_PLAYER = 0,
    CTRL_MODE_AI_LINE = 2,
    CTRL_MODE_PARKED = 4
};

void car_set_control_mode(CarPhys *car, int mode)
{
    car->state = mode;
    switch ((signed char)mode) {
    case CTRL_MODE_PLAYER: case CTRL_MODE_AI_LINE:
        car->drive_mode = DRIVE_RACE;
        break;
    case CTRL_MODE_PARKED:
        car->drive_mode = DRIVE_STOPPED;
        break;
    }
}
