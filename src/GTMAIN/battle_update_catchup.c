#include "gt_config.h"
#include "car_physics.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"
#include "battle_update_catchup.h"
#include "catchup_params_init.h"
/* Battle races: each frame, the catch-up between the two cars, applied to
   both from their lap and position difference. */
#if !GT_LOCALE_US
#include "car_physics.h"

extern int g_gtmain_catchup_boost_max_q12;
void battle_apply_catchup(CarPhys *other, CarPhys *car, int lap_diff, int pos_diff);
void car_progress_diff(CarPhys *car0, CarPhys *car1, int *lap_diff, int *progress_diff);

void battle_update_catchup(CarPhys *car0, CarPhys *car1)
{
    int lap_diff;
    int pos_diff;

    if (g_gtmain_catchup_boost_max_q12 != 0) {
        car_progress_diff(car0, car1, &lap_diff, &pos_diff);
        battle_apply_catchup(car0, car1, lap_diff, pos_diff);
        battle_apply_catchup(car1, car0, -lap_diff, -pos_diff);
    }
}
#endif

/* Sets a computer car's catch-up scale (CarPhys.mass, 1/4096) from its lap
 * and distance differences: 1.0 up to the start gap, rising to 1 plus the
 * maximum boost at the peak gap. */


void ai_catchup_boost(CarPhys *car, int lap_diff, int pos_diff)
{
    int scale;

    if ((car->flags_3a & 0x10) != 0) {
        scale = 0x1000;
    } else if (lap_diff > 0 || pos_diff >= g_gtmain_ai_trail_boost_peak_gap) {
        scale = g_gtmain_ai_trail_boost_max_q12 + 0x1000;
    } else if (pos_diff > g_gtmain_ai_trail_boost_start_gap) {
        int ratio = ((long long)(pos_diff - g_gtmain_ai_trail_boost_start_gap) << 12) / (long long)(g_gtmain_ai_trail_boost_peak_gap - g_gtmain_ai_trail_boost_start_gap);
        scale = FMUL32(ratio, g_gtmain_ai_trail_boost_max_q12) + 0x1000;
    } else {
        scale = 0x1000;
    }
    car->mass = scale;
}
