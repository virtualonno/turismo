#include "../dyno_format.h"
#include "parts/gear_chart.h"
#include "../gtmain_internal.h"
/* Widens the dyno chart's axis maxima to take in one more measured curve. */

void dyno_bounds_update(struct DynoData *dyno, GearChart *chart, struct DynoCurve *curve)
{
    unsigned int v;
    v = chart->rpm_hi[chart->num_gears - 1];
    if (dyno->max_rpm < (int)v) {
        dyno->max_rpm = v;
    }
    v = curve->peak_power;
    if (dyno->max_power < (int)v) {
        dyno->max_power = v;
    }
    v = curve->peak_torque;
    if (dyno->max_torque < (int)v) {
        dyno->max_torque = v;
    }
}

/* Resets the dyno chart's axis maxima to 1. */

void dyno_bounds_reset(struct DynoData *dyno)
{
    dyno->max_rpm = 1;
    dyno->max_power = 1;
    dyno->max_torque = 1;
}
