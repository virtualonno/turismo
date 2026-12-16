#ifndef BUILD_CAR_SPEC_FROM_PARTS_H
#define BUILD_CAR_SPEC_FROM_PARTS_H

#include "engine_curve.h"
#include "car_setup.h"

struct DbHdr;
extern void build_car_spec_from_parts(CarSpec *dst, TuneCar *settings, struct DbHdr *db);

#endif
