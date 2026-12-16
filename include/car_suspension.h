#ifndef CAR_SUSPENSION_H
#define CAR_SUSPENSION_H

#include "../src/GTMAIN/car_physics.h"

extern void car_copy_corners(CarPhys *car);
extern int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx);
extern void car_update_corners(CarPhys *car);
extern void update_car_suspensions(CarSlot *cars, int count);

#endif
