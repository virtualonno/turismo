/* A car's gear chart from its spec. */
#include "engine_curve.h"

void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra);
void build_transmission_spec(void *, void *, void *, int);
void build_gear_chart(void *, void *, void *);

static void compute_car_gear_chart(void *spec, void *gear_chart)
{
    char trans[160];
    char engine[176];

    build_engine_curve(spec, engine, 0);
    build_transmission_spec(spec, trans, engine, 0);
    build_gear_chart(trans, engine, gear_chart);
}

/* A car's dyno curve and gear chart from its spec; returns its peak power. */
void compute_dyno_curve(void *spec, void *out);

unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno)
{
    char trans[160];
    char engine[176];

    build_engine_curve(spec, engine, 0);
    build_transmission_spec(spec, trans, engine, 0);
    compute_dyno_curve(engine, dyno);
    build_gear_chart(trans, engine, gear_chart);
    return *dyno;
}
