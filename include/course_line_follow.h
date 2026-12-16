#ifndef COURSE_LINE_FOLLOW_H
#define COURSE_LINE_FOLLOW_H

#include "../src/GTMAIN/car_physics.h"

extern void car_apply_abs(CarPhys *car);
extern void car_apply_tcs(CarPhys *car);
extern void car_start_throttle(CarPhys *car, int idx, int frames);
extern void course_line_check_braking(CarPhys *car, int unused);

#endif
