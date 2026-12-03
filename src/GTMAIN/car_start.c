/* Throttle and control inputs while a car waits at the start or in the pits. */
#include "car_physics.h"

extern int frame_rate;

void car_start_throttle(CarPhys *car, int idx, int frames)
{
    CarCfg *cfg;

    PHYS_SCRATCH->ctrl[idx].clutch_cmd = 0;
    cfg = &car->cfg;
    if (frames > frame_rate) {
        if (car->start_rev_on == 0) {
            if (car->rpm < car->cfg.max_shift_rpm * 2 - car->cfg.rev_limit) {
                car->start_rev_on = 1;
            }
        } else {
            if (car->rpm >= (cfg->rev_limit + cfg->max_shift_rpm) >> 1) {
                car->start_rev_on = 0;
            }
        }
        if (car->start_rev_on != 0) {
            car->throttle_pedal = 4096;
        } else {
            car->throttle_pedal = 0;
        }
    } else {
        short throttle = 2560 - ((car->rpm - cfg->max_shift_rpm) << 13) / cfg->rev_limit;
        car->throttle_pedal = throttle;
        if (throttle > 4096) {
            car->throttle_pedal = 4096;
        } else if (car->throttle_pedal < 0) {
            car->throttle_pedal = 0;
        }
    }
    car->f14 = 0;
    car->brake_rear = 0;
    car->brake_front = 0;
    car->steer_angle = 0;
    car->throttle = car->throttle_pedal;
}
