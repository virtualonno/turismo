#include "car_physics.h"
#include "gtmain_internal.h"

enum {
    CAR_RESET_CLUTCH_ENGAGED = 0
};

/* Defined in car_physics_init.c; byte +2 is aliased as g_gtmain_ai_rubberband_mode. */
extern int g_gtmain_ai_handicap_global_scale;

#define TUNE_BYTE_AI_RUBBERBAND_MODE 2

/* Parameter stays int to match callers declaring void car_reset(int). */
void car_reset(int car_addr)
{
    CarPhys *car = (CarPhys *)car_addr;
    CarCfg *cfg;
    int i;
    int inv_brake_decel;
    int brake_limit;
    int j;
    int k;

#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned short scale = g_gtmain_ai_handicap_global_scale;
#else
    unsigned short scale = 0x1000;
#endif

    car->slip_angle[0] = 0;
    car->slip_angle[1] = 0;
    car->slip_weight[0] = 0;
    car->slip_weight[1] = 0;
    car->front_cornering_force = 0;
    car->rear_cornering_force = 0;
    car->lat_force[0] = 0;
    car->lat_force[1] = 0;
    car->front_drive_force = 0;
    car->rear_drive_force = 0;
    car->front_resist_force = 0;
    car->f6ec = 0;
    /* CarPhys.mass holds the Q12 AI catch-up / collision-weight scale (0x1000 = 1.0). */
    car->mass = scale;
    switch (g_gtmain_boost_and_tire_tune_bytes[TUNE_BYTE_AI_RUBBERBAND_MODE]) {
    case AI_RUBBERBAND_SPEED_SCALE:
        car->ai_speed_catchup = 0x1000;
        break;
    case AI_RUBBERBAND_GRIP:
    case AI_RUBBERBAND_SPEED_OFFSET:
        car->ai_speed_catchup = 0;
        break;
    }
    i = 0;
    car->steer_angle = 0;
    car->steer_limit_left = 0;
    car->steer_limit_right = 0;
    car->yaw_vel = 0;
    car->steer_vel = 0;
    car->lane_blocked = 0;
    car->slipstream_in = 0;
    car->slipstream = 0;
    do {
        car->lane_clear[i] = 0;
    } while (++i < 8);
    cfg = &car->cfg;
    /* cfg->c4cc is effective_mass / max_brake_force (Q12 inverse brake decel,
     * positive from car_init_speed_limit); brake_limit converts it to max decel. */
    inv_brake_decel = cfg->c4cc;
    car->vel[0] = 0;
    car->vel[1] = 0;
    car->vel[2] = 0;
    car->throttle_pedal = 0;
    car->throttle = 0;
    car->f14 = 0;
    car->brake_front = 0;
    car->brake_rear = 0;
    car->f7ae = 0;
    car->pad7af = 0;
    car->start_rev_on = 0;
    brake_limit = 0x800000LL / inv_brake_decel;
    if (cfg->peak_grip_accel >= brake_limit) {
        car->brake_grip_ratio = 0x1000;
    } else {
        car->brake_grip_ratio = ((long long)cfg->peak_grip_accel << 12) / brake_limit;
    }

    car->blowoff_state = -1;
    car->boost = 0;
    car->boost_ratio = 0;
    car->spool[1] = 0;
    car->spool[0] = 0;
    car->spool_peak = 0;
    car->f690 = 0;
    car->f694 = 0;
    car->f7aa = 0;
    car->unused_input_word = 0;
    car->speedometer = 0;
    car->gear = 1;
    car->rpm = 0;
    car->track_hit = 0;
    car->timer_22 = 0;
    car->impact = 0;
    car->impact_peak = 0;
    car->airborne = 0;
    car->vibration_level = 0;
    car->vibration_on = 0;
    car_reset_wheels(car);
    j = 0;
    car->fwd_speed = 0;
    car->side_speed = 0;
    car->clutch_state = CAR_RESET_CLUTCH_ENGAGED;
    car->engine_speed = 0;
    car->axle_fwd_speed[0] = 0;
    car->axle_fwd_speed[1] = 0;
    car->axle_flags[0] = 0;
    car->axle_flags[1] = 0;
    car->pitch_vel = 0;
    car->roll_vel = 0;
    car->ground_mask = 0;
    car->collision_flags = 0;
    car->shift_lock = 0;
    car->downforce_f = 0;
    car->downforce_r = 0;
    car->f784 = 0;
    car->f788 = 0;
    car->axle_side_speed[0] = 0;
    car->axle_side_speed[1] = 0;
    car->f794 = 0;
    car->f798 = 0;
    car->f79c = 0;
    do {
        car->hit_normal[j] = 0;
    } while (++j < 2);
    k = 0;
    car->hit_edge = 0;
    car->hit_response = 0;
    do {
        car->external_force[k] = 0;
    } while (++k < 2);
}
