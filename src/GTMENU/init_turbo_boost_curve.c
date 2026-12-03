#include "engine_curve.h"
#include "gt_phys_math.h"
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

int eval_turbo_boost_clamped(EngineCurve *eng, short rpm0, short rpm1);
struct EngineTurboBoostParams;
int engine_calc_turbo_boost(struct EngineTurboBoostParams *p, short a, short b);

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
