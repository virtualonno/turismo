#ifndef CAR_PHYSICS_RESET_H
#define CAR_PHYSICS_RESET_H

#include "../src/GTMAIN/car_physics.h"

extern void car_reset_heading(CarPhys *car);
extern void car_set_drive_modes(CarPhys *car, int physics_mode, int control_mode, int trans_mode);

#endif
