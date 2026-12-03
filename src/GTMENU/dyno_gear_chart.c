#include "gear_chart.h"
#include "engine_curve.h"
#include "gt_render.h"

/* A car's gear chart from its spec. */

void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra);
void build_transmission_spec(TransmissionCarSpec *car, Transmission *trans, EngineCurve *eng, int unused);
void build_gear_chart(Transmission *trans, EngineCurve *eng, GearChart *chart);

static void compute_car_gear_chart(void *spec, void *gear_chart)
{
    char trans[160];
    char engine[176];

    build_engine_curve(spec, (EngineCurve *)engine, 0);
    build_transmission_spec(spec, (Transmission *)trans, (EngineCurve *)engine, 0);
    build_gear_chart((Transmission *)trans, (EngineCurve *)engine, (GearChart *)gear_chart);
}

/* A car's dyno curve and gear chart from its spec; returns its peak power. */
struct EngineSpec;
struct DynoOut;
void compute_dyno_curve(struct EngineSpec *spec, struct DynoOut *out);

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

#define Q12_MUL(a, b)                                               \
    ({                                                              \
        long long _p = (long long)(a) * (b);                        \
        if (_p < 0) {                                               \
            _p += 4095;                                             \
        }                                                           \
        (int)(_p >> 12);                                            \
    })

#define Q12_DIV(a, b) ((int)(((long long)(a) << 12) / (b)))

int eval_engine_curve(EngineCurve *c, int x)
{
    unsigned short idx;
    unsigned short lo;
    unsigned short hi;
    int x0;
    int x1;
    int y0;
    int y1;

    idx = (unsigned short)c->count - 1;
    x0 = c->x_ptr[0];
    x1 = c->x_ptr[idx];

    if (x <= x0) {
        x1 = c->x_ptr[1];
        y0 = c->y_ptr[0];
        y1 = c->y_ptr[1];
        if (x != x0) {
            if (c->extrap_lo != 0) {
                return y1 + Q12_DIV(Q12_MUL(y0 - y1, x - x1), x0 - x1);
            }
        }
        return y0;
    }

    hi = idx;
    if (x >= x1) {
        x0 = c->x_ptr[idx - 1];
        y0 = c->y_ptr[idx - 1];
        y1 = c->y_ptr[idx];
        if (x1 != x) {
            if (c->extrap_hi != 0) {
                return y0 + Q12_DIV(Q12_MUL(y1 - y0, x - x0), x1 - x0);
            }
        }
        return y1;
    }

    lo = 0;
    if (hi - lo >= 4) {
        do {
            idx = (hi + lo) >> 1;
            if (x < c->x_ptr[idx]) {
                hi = idx;
            } else if (x == c->x_ptr[idx]) {
                return c->y_ptr[idx];
            } else {
                lo = idx;
            }
        } while (hi - lo >= 4);
    }

    if (lo == hi) {
        return c->y_ptr[lo];
    }

    for (idx = lo; idx < hi; idx++) {
        if (x < c->x_ptr[idx]) {
            break;
        }
    }
    x0 = c->x_ptr[idx - 1];
    x1 = c->x_ptr[idx];
    y0 = c->y_ptr[idx - 1];
    y1 = c->y_ptr[idx];

    if (x != x0) {
        return Q12_DIV(Q12_MUL(x - x0, y1) + Q12_MUL(x1 - x, y0), x1 - x0);
    }
    return y0;
}
