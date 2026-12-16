#ifndef CAR_COLLISION_H
#define CAR_COLLISION_H

#include "../src/GTMAIN/car_physics.h"

extern void car_update_feedback(CarPhys *car);
extern void car_update_local_velocities(CarSlot *cars, int count);

#endif
