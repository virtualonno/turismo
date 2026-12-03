/* Stores a car's transmission setting; in states 2 and 4 it is cleared instead. */
#include "car_physics.h"

enum {
    TRANS_CAR_STATE_PLAYER = 0,
    TRANS_CAR_STATE_AI_LINE = 2,
    TRANS_CAR_STATE_PARKED = 4
};

void car_set_transmission_mode(CarPhys *car, int mode)
{
    CarCfg *cfg;

    cfg = &car->cfg;
    switch (car->state) {
    case TRANS_CAR_STATE_PLAYER:
        cfg->transmission = mode;
        break;
    case TRANS_CAR_STATE_AI_LINE:
    case TRANS_CAR_STATE_PARKED:
        cfg->transmission = 0;
        break;
    }
}
