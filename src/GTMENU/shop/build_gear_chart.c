#include "gt_config.h"
#include "parts/gear_chart.h"

#include "graphics/gt_render.h"

#include "physics/engine_curve.h"
#include "parts/gear_chart_math.h"

#if GT_LOCALE_US
#define GEAR_CHART_STORE_SPEED(dst_slot, spd_val) ((dst_slot) = mul_q12((spd_val), 9164) >> 12)
#elif GT_LOCALE_EU
#define GEAR_CHART_STORE_SPEED(dst_slot, spd_val) ((dst_slot) = mul_q12((spd_val), 14745) >> 12)
#else
#define GEAR_CHART_STORE_SPEED(dst_slot, spd_val) \
    (spd_val) = mul_q12((spd_val), 14745) >> 12; \
    (dst_slot) = (spd_val)
#endif

void build_gear_chart(Transmission *trans, EngineCurve *eng, GearChart *out)
{
    int n;
    int i;

    {
        unsigned char gear_count = trans->num_gears;
        out->num_gears = gear_count;
        n = gear_count;
    }
    for (i = 1; i <= n; i++) {
        unsigned short rpm;
        int spd;

        if (i == 1) {
            rpm = 1000;
        } else {
            rpm = trans->gear_shift_down[i - 2];
        }
        out->rpm_lo[i - 1] = rpm;
        spd = (int)(((long long)((rpm << 12) / 60) << 12) / trans->speed_factor[i]);
        GEAR_CHART_STORE_SPEED(out->speed_lo[i - 1], spd);

        if (i == n) {
            rpm = eng->max_rpm;
        } else {
            rpm = trans->gear_shift_up[i - 1];
        }
        out->rpm_hi[i - 1] = rpm;
        spd = (int)(((long long)((rpm << 12) / 60) << 12) / trans->speed_factor[i]);
        GEAR_CHART_STORE_SPEED(out->speed_hi[i - 1], spd);
    }
}
