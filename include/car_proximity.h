#ifndef CAR_PROXIMITY_H
#define CAR_PROXIMITY_H

#include "../src/GTMAIN/car_physics.h"

extern void car_clear_proximity(CarPhys *car);
extern int car_update_proximity(CarPhys *a, CarPhys *b);

#endif
