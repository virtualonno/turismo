#include "dyno_format.h"
/* Builds a car spec's engine and gearbox and its gear chart into chart. */
void engine_build_torque_curve(void *car, void *eng, void *unused_ctx);
void car_build_transmission(void *, void *, void *, int);
void build_gear_chart(void *, void *, void *);

void car_calc_gear_chart(void *spec, void *chart)
{
    char trans[160];
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    car_build_transmission(spec, trans, engine, 0);
    build_gear_chart(trans, engine, chart);
}

/* Builds a car spec's engine and gearbox, samples its dyno curve into curve and its gear
 * chart into chart, and returns the curve's peak power. */

void engine_sample_dyno(void *eng, void *out);

int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve)
{
    char trans[160];
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    car_build_transmission(spec, trans, engine, 0);
    engine_sample_dyno(engine, curve);
    build_gear_chart(trans, engine, chart);
    return curve->peak_power;
}
