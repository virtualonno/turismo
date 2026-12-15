#include "gt_config.h"
#include "engine_curve.h"
#include "gt_phys_math.h"

/* The turbo boost multiplier (q12, 4096 = 1.0), capped at 1.0 plus the curve's boost_limit. */

struct EngineTurboBoostParams;
int engine_calc_turbo_boost(struct EngineTurboBoostParams *p, short a, short b);

static int eval_turbo_boost_clamped(EngineCurve *eng, short rpm0, short rpm1)
{
    int boost = engine_calc_turbo_boost(eng, rpm0, rpm1);
    int limit = eng->boost_limit + 4096;

    if (limit < boost) {
        boost = limit;
    }
    return boost;
}

/* The turbo boost stages from the car spec: each stage's peak rpm, peak boost and
   falloff, all zero when the car has no boost limit or its first stage is incomplete. */

void init_turbo_boost_curve(CarSpec *car, EngineCurve *eng, void *extra)
{
    if (car->boost_limit == 0) {
        eng->boost_limit = 0;
    } else {
        eng->boost_limit = (car->boost_limit * 4096) / 10;
        if (car->boost[0].rpm == 0 || car->boost[0].peak == 0 || car->boost[0].spool_rate == 0) {
            eng->boost_limit = 0;
        }
    }

    if (eng->boost_limit == 0) {
        eng->boost_peak[0] = 0;
        eng->boost_spool_rate[0] = 0;
        eng->boost_falloff[0] = 0;
        eng->boost_rpm[0] = 0;
        eng->boost_peak[1] = 0;
        eng->boost_spool_rate[1] = 0;
        eng->boost_falloff[1] = 0;
        eng->boost_rpm[1] = 0;
        return;
    }

    eng->boost_peak[0] = (car->boost[0].peak * 4096) / 10;
    eng->boost_spool_rate[0] = (car->boost[0].spool_rate * 4096) / 10;
    {
        short rpm = car->boost[0].rpm * 100;
        long long rpm_sq = (long long)rpm * (long long)rpm;
        long long peak = eng->boost_peak[0];
        long long num;
        eng->boost_rpm[0] = rpm;
        num = peak << 12;
        if (rpm_sq < 0) {
            rpm_sq += 4095;
        }
        eng->boost_falloff[0] = num / (int)(rpm_sq >> 12);
    }

    eng->boost_peak[1] = 0;
    eng->boost_spool_rate[1] = 0;
    eng->boost_rpm[1] = 0;
    eng->boost_falloff[1] = 0;

    if ((car->boost[1].peak + car->boost[1].spool_rate + car->boost[1].rpm) != 0 &&
        car->boost[1].peak != 0 && car->boost[1].rpm != 0 && car->boost[1].spool_rate != 0) {
        short rpm;
        long long rpm_sq;
        long long peak;
        long long num;
        eng->boost_peak[1] = (car->boost[1].peak * 4096) / 10;
        eng->boost_spool_rate[1] = (car->boost[1].spool_rate * 4096) / 10;
        rpm = car->boost[1].rpm * 100;
        rpm_sq = (long long)rpm * (long long)rpm;
        peak = eng->boost_peak[1];
        eng->boost_rpm[1] = rpm;
        num = peak << 12;
        if (rpm_sq < 0) {
            rpm_sq += 4095;
        }
        eng->boost_falloff[1] = num / (int)(rpm_sq >> 12);
    }
}

/* The torque curve: built from the car's rpm and torque points, then scaled at each
   point by the turbo boost the curve's limit allows. */


void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra)
{
    int i;

    eng->min_rpm = car->min_rpm * 10;
    if (car->max_rpm == 0) {
        car->max_rpm = car->curve_rpm[car->curve_points - 1];
    }
    eng->max_rpm = car->max_rpm * 100;
    if (car->curve_torque[car->curve_points - 1] == 0) {
        car->curve_torque[car->curve_points - 1] = car->curve_torque[car->curve_points - 2];
    }

    for (i = 0; i < car->curve_points; i++) {
        eng->xs[i] = ((car->curve_rpm[i] * 100) << 12) / 60;
        eng->ys[i] = (((car->curve_torque[i] * 160564) / 4096) * car->torque_scale) / 10000;
    }

    eng->count = car->curve_points;
    eng->x_ptr = eng->xs;
    eng->extrap_lo = 0;
    eng->extrap_hi = 0;
    eng->y_ptr = eng->ys;

    eng->engine_brake_slope = ((long long)((car->engine_brake_torque * 160564) / 4096) << 12) / eng->xs[car->curve_points - 1];

    init_turbo_boost_curve(car, eng, extra);

    for (i = 0; i < eng->count; i++) {
        short rpm = car->curve_rpm[i] * 100;
        int clamped = eval_turbo_boost_clamped(eng, rpm, rpm);
        int boost = engine_calc_turbo_boost(eng, rpm, rpm);
        int ratio = (clamped << 12) / boost;
        eng->ys[i] = FMUL(ratio, eng->ys[i]);
    }
}

typedef struct EngineSpec {
    short count;
    char pad_0[10];
    int rpms[32];
    unsigned short max_rpm;
} EngineSpec;

typedef struct DynoOut {
    short max_ps;
    short max_ps_rpm;
    short max_torque;
    short max_torque_rpm;
    unsigned char pad_1[2];
    short count;
    short rpms[16];
    short ps[16];
    short torque[16];
} DynoOut;

int eval_engine_curve(EngineCurve *c, int x);

void compute_dyno_curve(EngineSpec *spec, DynoOut *out)
{
    int max_ps = 0;
    int max_ps_rpm = 0;
    int max_tq = 0;
    int max_tq_rpm = 0;
    int i = 0;
    int rpm;

    {
        int n = spec->count;
        out->count = n;
        for (; i < n; i++) {
            rpm = (spec->rpms[i] * 60) / 4096;
            rpm = ((rpm + 50) / 100) * 100;
            out->rpms[i] = rpm;
        }
    }

    i = 0;
    for (rpm = out->rpms[0]; rpm <= spec->max_rpm; rpm += 100) {
        int tq_raw = eval_engine_curve(spec, (rpm << 12) / 60);
        int tq = (tq_raw * 10) / 39;
        int kgm = (int)(((long long)tq_raw << 12) / 40141);
        long long prod;
        int ps;
#if GT_LOCALE_US
        tq = (tq * 72329) / 10000;
#endif
        prod = (long long)kgm * rpm;
        if (prod < 0) {
            prod += 4095;
        }
        ps = (int)(((long long)(int)(prod >> 12) << 12) / 2864);
#if GT_LOCALE_US
        ps = (ps * 1000) / 1014;
#elif GT_LOCALE_EU
        {
            /* Under o1_sched_hf (needed by US), reusing t on += ps matches EU's sched1 order without a barrier. */
            int t = ps * 31;
            t <<= 2;
            t += ps;
            ps = (t << 3) / 1014;
        }
#endif

        if (out->rpms[i] == rpm) {
            out->ps[i] = ps;
            out->torque[i] = tq;
            i++;
        }
        if (max_tq < tq) {
            max_tq = tq;
            max_tq_rpm = rpm;
        }
        if (max_ps < ps) {
            max_ps = ps;
            max_ps_rpm = rpm;
        }
    }

    if (out != 0) {
        out->max_ps = max_ps;
        out->max_ps_rpm = max_ps_rpm;
        out->max_torque = max_tq;
        out->max_torque_rpm = max_tq_rpm;
    }
}

/* A car's dyno curve from its spec; returns its peak power. */

struct EngineSpec;
struct DynoOut;

static unsigned short compute_car_max_power(void *spec, unsigned short *dyno)
{
    char engine[176];

    build_engine_curve(spec, engine, 0);
    compute_dyno_curve(engine, dyno);
    return *dyno;
}
