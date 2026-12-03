#include "engine_curve.h"
#include "gtmain_internal.h"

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

typedef struct {
    unsigned char lead_padding[45];
    unsigned char boost_limit;
    unsigned char pad2E[330];
    unsigned char primary_boost_rpm;
    unsigned char primary_boost_peak;
    unsigned char primary_boost_response;
    unsigned char secondary_boost_rpm;
    unsigned char secondary_boost_peak;
    unsigned char secondary_boost_response;
} TurboCarSpec;

typedef struct {
    unsigned char lead_padding[148];
    short center[2];
    short height[2];
    int f9c[2];
    int scale[2];
    short lim;
} TurboEngineCurve;

void engine_init_turbo_curve(TurboCarSpec *car, TurboEngineCurve *eng, void *unused_ctx)
{
    if (car->boost_limit == 0) {
        eng->lim = 0;
    } else {
        eng->lim = (car->boost_limit * 4096) / 10;
        if (car->primary_boost_rpm == 0 || car->primary_boost_peak == 0 || car->primary_boost_response == 0) {
            eng->lim = 0;
        }
    }

    if (eng->lim == 0) {
        eng->height[0] = 0;
        eng->f9c[0] = 0;
        eng->scale[0] = 0;
        eng->center[0] = 0;
        eng->height[1] = 0;
        eng->f9c[1] = 0;
        eng->scale[1] = 0;
        eng->center[1] = 0;
        return;
    }

    eng->height[0] = (car->primary_boost_peak * 4096) / 10;
    eng->f9c[0] = (car->primary_boost_response * 4096) / 10;
    {
        short center = car->primary_boost_rpm * 100;
        long long prod = (long long)center * (long long)center;
        long long x = eng->height[0];
        long long num;
        eng->center[0] = center;
        num = x << 12;
        if (prod < 0) {
            prod += 4095;
        }
        eng->scale[0] = num / (int)(prod >> 12);
    }

    eng->height[1] = 0;
    eng->f9c[1] = 0;
    eng->center[1] = 0;
    eng->scale[1] = 0;

    if ((car->secondary_boost_peak + car->secondary_boost_response + car->secondary_boost_rpm) != 0 &&
        car->secondary_boost_peak != 0 && car->secondary_boost_rpm != 0 && car->secondary_boost_response != 0) {
        short center;
        long long prod;
        long long x;
        long long num;
        eng->height[1] = (car->secondary_boost_peak * 4096) / 10;
        eng->f9c[1] = (car->secondary_boost_response * 4096) / 10;
        center = car->secondary_boost_rpm * 100;
        prod = (long long)center * (long long)center;
        x = eng->height[1];
        eng->center[1] = center;
        num = x << 12;
        if (prod < 0) {
            prod += 4095;
        }
        eng->scale[1] = num / (int)(prod >> 12);
    }
}
