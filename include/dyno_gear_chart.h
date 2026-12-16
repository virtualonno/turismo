#ifndef DYNO_GEAR_CHART_H
#define DYNO_GEAR_CHART_H

#include "engine_curve.h"

extern unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno);
extern int eval_engine_curve(EngineCurve *c, int x);

#endif
