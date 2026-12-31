#ifndef CAR_UPDATE_TIME_STEP_H
#define CAR_UPDATE_TIME_STEP_H

#include "../../src/GTMAIN/car_physics.h"

extern void ai_update_catchup(CarPhys *neighbour, CarPhys *car);
extern void car_cache_step_deltas(CarSlot *cars, int count);
extern void car_collision_detect_pairs(CarSlot *cars, int count);
extern void car_collision_project_corners(CarSlot *cars, int count);
extern void car_collision_reproject_hits(CarSlot *cars, int count);
extern void car_update_time_step(CarPhys *car);
extern short g_gtmain_brake_fall_rate[2];
extern short g_gtmain_brake_rise_rate[2];
extern short g_gtmain_handbrake_fall_rate[2];
extern short g_gtmain_handbrake_rise_rate[2];
extern short g_gtmain_throttle_fall_rate[2];
extern short g_gtmain_throttle_rise_rate[2];
extern void race_standings_init(CarSlot *cars, int count);
extern void race_standings_update(CarSlot *cars, int count);

#endif
