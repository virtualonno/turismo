#ifndef CAR_FILTER_H
#define CAR_FILTER_H

#include "garage_car.h"

extern int car_fitted_parts_value(GarageCar *car);
extern int car_matches_race_filter(const unsigned short *car, int field, int value);

#endif
