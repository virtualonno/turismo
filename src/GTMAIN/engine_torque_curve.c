#include "gt_config.h"
#include "engine_curve.h"
#include "gtmain_internal.h"
#include "gt_phys_math.h"
#include "car_physics.h"
#include "dyno_format.h"
#include "engine_torque_curve.h"

/* The turbo boost multiplier (q12, 4096 = 1.0), capped at 1.0 plus the curve's boost_limit. */

int engine_calc_boost_clamped(EngineCurve *eng, short rpm0, short rpm1)
{
    int boost = engine_calc_turbo_boost(eng, rpm0, rpm1);
    int limit = eng->boost_limit + 4096;

    if (limit < boost) {
        boost = limit;
    }
    return boost;
}

static void engine_init_turbo_curve(CarSpec *car, EngineCurve *eng, void *unused_ctx)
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
        short center = car->boost[0].rpm * 100;
        long long prod = (long long)center * (long long)center;
        long long x = eng->boost_peak[0];
        long long num;
        eng->boost_rpm[0] = center;
        num = x << 12;
        if (prod < 0) {
            prod += 4095;
        }
        eng->boost_falloff[0] = num / (int)(prod >> 12);
    }

    eng->boost_peak[1] = 0;
    eng->boost_spool_rate[1] = 0;
    eng->boost_rpm[1] = 0;
    eng->boost_falloff[1] = 0;

    if ((car->boost[1].peak + car->boost[1].spool_rate + car->boost[1].rpm) != 0 &&
        car->boost[1].peak != 0 && car->boost[1].rpm != 0 && car->boost[1].spool_rate != 0) {
        short center;
        long long prod;
        long long x;
        long long num;
        eng->boost_peak[1] = (car->boost[1].peak * 4096) / 10;
        eng->boost_spool_rate[1] = (car->boost[1].spool_rate * 4096) / 10;
        center = car->boost[1].rpm * 100;
        prod = (long long)center * (long long)center;
        x = eng->boost_peak[1];
        eng->boost_rpm[1] = center;
        num = x << 12;
        if (prod < 0) {
            prod += 4095;
        }
        eng->boost_falloff[1] = num / (int)(prod >> 12);
    }
}

/* Engine torque curve: built from the car's rpm and torque points, then sampled for the dyno chart. */

void engine_build_torque_curve(CarSpec *car, EngineCurve *eng, void *ctx)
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

    engine_init_turbo_curve(car, eng, ctx);

    for (i = 0; i < eng->count; i++) {
        short rpm = car->curve_rpm[i] * 100;
        int clamped = engine_calc_boost_clamped(eng, rpm, rpm);
        int boost = engine_calc_turbo_boost(eng, rpm, rpm);
        int ratio = (clamped << 12) / boost;
        eng->ys[i] = FMUL(ratio, eng->ys[i]);
    }
}

/* struct DynoCurve (dyno_format.h) as this unit reads it: its rpm compares are signed. */
typedef struct SignedDynoCurve {
    short peak_power;
    short peak_power_rpm;
    short peak_torque;
    short peak_torque_rpm;
    unsigned char pad_0[2];
    short n_points;
    short rpm[16];
    short power[16];
    short torque[16];
} SignedDynoCurve;

int curve_eval_i32(LinearCurve *c, int x);

void engine_sample_dyno(EngineCurve *eng, SignedDynoCurve *out)
{
    int peak_power;
    int peak_power_rpm;
    int peak_torque;
    int peak_torque_rpm;
    int i;
    int n;
    int rpm;
    int scaled_torque;
    int raw_torque;
    int raw_power;
    int torque;
    int power;
    long long product;
    int unused[2]; /* kept: nothing reads it; without it the frame is 8 bytes smaller */

    peak_power = 0;
    peak_power_rpm = 0;
    peak_torque = 0;
    i = 0;
    peak_torque_rpm = 0;
    n = eng->count;
    out->n_points = n;
    if (n > 0) {
        do {
            rpm = eng->xs[i] * 60 / 4096;
            rpm = (rpm + 50) / 100 * 100;
            out->rpm[i] = rpm;
            i++;
        } while (i < n);
    }
    rpm = out->rpm[0];
    i = 0;
    while (rpm <= eng->max_rpm) {
        raw_torque = curve_eval_i32(eng, (rpm << 12) / 60);
        torque = raw_torque * 10 / 39;
        scaled_torque = ((long long)raw_torque << 12) / 40141;
#if GT_LOCALE_US
        torque = torque * 72329 / 10000; /* kgf-m to lb-ft */
#endif
        product = (long long)scaled_torque * rpm;
        if (product < 0)
            product += 4095;
        raw_power = product >> 12;
        power = ((long long)raw_power << 12) / 2864;
#if GT_LOCALE_US
        power = power * 1000 / 1014; /* PS to hp */
#elif GT_LOCALE_EU
        {
            /* Under o1_sched_hf (needed by US), reusing t on += power matches EU's sched1 order without a barrier. */
            int t = power * 31;
            t <<= 2;
            t += power;
            power = (t << 3) / 1014; /* PS to hp */
        }
#endif
        if (out->rpm[i] == rpm) {
            out->power[i] = power;
            out->torque[i] = torque;
            i++;
        }
        if (peak_torque < torque) {
            peak_torque = torque;
            peak_torque_rpm = rpm;
        }
        if (peak_power < power) {
            peak_power = power;
            peak_power_rpm = rpm;
        }
        rpm += 100;
    }
    if (out != 0) {
        out->peak_power = peak_power;
        out->peak_power_rpm = peak_power_rpm;
        out->peak_torque = peak_torque;
        out->peak_torque_rpm = peak_torque_rpm;
    }
}

/* Builds a car spec's engine, samples its dyno curve into curve and returns
   the curve's peak power. */

static unsigned short engine_calc_peak_power(void *spec, struct DynoCurve *curve)
{
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    engine_sample_dyno(engine, curve);
    return curve->peak_power;
}
