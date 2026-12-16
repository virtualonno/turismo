#ifndef CAR_PARTS_APPLY_H
#define CAR_PARTS_APPLY_H

#include "engine_curve.h"
#include "car_setup.h"

struct DbHdr;
extern void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db);

#endif
