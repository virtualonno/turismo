/* Battle races: each frame, the catch-up between the two cars, applied to
   both from their lap and position difference. */
#include "gt_config.h"
#if GT_LOCALE_US
#include "car_physics.h"

extern int g_gtmain_catchup_boost_max_q12;
void battle_apply_catchup(CarPhys *other, CarPhys *car, int lap_diff, int pos_diff);
void car_progress_diff(CarPhys *car0, CarPhys *car1, int *lap_diff, int *progress_diff);

void battle_update_catchup(CarPhys *car0, CarPhys *car1)
{
    int result;
    int lap_diff;
    int pos_diff;

    result = g_gtmain_catchup_boost_max_q12;
    if (result != 0) {
        car_progress_diff(car0, car1, &lap_diff, &pos_diff);
        battle_apply_catchup(car0, car1, lap_diff, pos_diff);
        battle_apply_catchup(car1, car0, 0 - lap_diff, 0 - pos_diff);
    }
}
#endif
