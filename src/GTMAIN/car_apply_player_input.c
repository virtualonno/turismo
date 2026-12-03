#include "car_physics.h"
#include "gtmain_internal.h"

struct CarControllerInput {
    unsigned short flags;
    short steer;
    short brake;
    short accel;
    unsigned char f8;
    signed char f9;
    signed char fa;
};

extern int g_gtmain_steer_spring_gain_q12;
extern int g_gtmain_steer_damper_gain_q12;
extern int g_gtmain_steer_return_gain_q12;
static short k_gtmain_analog_steer_curve_xs[10] = { 0x0000, 0x0200, 0x0400, 0x0600, 0x0800, 0x0a00, 0x0c00, 0x0e00, 0x1000, 0 };
static short k_gtmain_analog_steer_curve_ys[10] = { 0x0000, 0x06b8, 0x0a28, 0x0c58, 0x0db6, 0x0e92, 0x0f28, 0x0f8c, 0x1000, 0 };
struct SteerResponseCurve { int count; short *x; short *y; };
static struct SteerResponseCurve k_gtmain_analog_steer_curve = { 9, k_gtmain_analog_steer_curve_xs, k_gtmain_analog_steer_curve_ys };
short g_gtmain_throttle_rise_rate[2] = { 4096, 4096 };
short g_gtmain_throttle_fall_rate[2] = { 4096, 4096 };
short g_gtmain_brake_rise_rate[2] = { 1024, 1024 };
short g_gtmain_brake_fall_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_rise_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_fall_rate[2] = { 4096, 4096 };

int curve_table_lookup();

void car_apply_player_input(CarPhys *car, struct CarControllerInput *input, unsigned char *out, int rate_idx)
{
    CarCfg *sub;
    short slip_angle;
    int spd;
    short max_steer;
    short lim;

    spd = 0;
    slip_angle = car->slip_angle[0];
    sub = &car->cfg;

    if (car->fwd_speed > 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int t = car->fwd_speed * 461;
        if (t < 0) t += 4095;
        spd = t >> 12;
#else
        spd = car->speedometer << 7;
#endif
        if (spd > 32767) {
            spd = 32767;
        }
    }

    max_steer = ((short (*)(void *, short))curve_table_lookup)(sub->steer_curve, (short)spd);
    lim = sub->max_steer;
    if (max_steer < lim) {
        lim = max_steer;
    }

    if (car->fwd_speed <= 0x855b || (-lim <= slip_angle && lim >= slip_angle)) {
        car->steer_limit_right = max_steer;
        car->steer_limit_left = -max_steer;
    } else if (slip_angle > 0) {
        car->steer_limit_right = slip_angle;
        if (car->steer_limit_right > sub->steer_rate_limit) {
            car->steer_limit_right = sub->steer_rate_limit;
        }
        car->steer_limit_left = -max_steer;
    } else if (slip_angle < 0) {
        car->steer_limit_right = max_steer;
        car->steer_limit_left = slip_angle;
        if (car->steer_limit_left < -sub->steer_rate_limit) {
            car->steer_limit_left = -sub->steer_rate_limit;
        }
    }

    if ((input->flags & 1) == 0) {
        short target;
        int acc;
        int next_steer;

        if (input->steer > 0) {
            target = car->steer_limit_right;
        } else if (input->steer < 0) {
            target = car->steer_limit_left;
        } else {
            target = 0;
        }

        {
            int spring_term = (target - car->steer_angle) * g_gtmain_steer_spring_gain_q12;
            int damper_term;
            if (spring_term < 0) spring_term += 4095;
            spring_term >>= 12;
            damper_term = car->steer_vel * g_gtmain_steer_damper_gain_q12;
            if (damper_term < 0) damper_term += 4095;
            acc = spring_term - (damper_term >> 12);
        }
        if (target == 0) {
            int return_term = car->steer_angle * g_gtmain_steer_return_gain_q12;
            if (return_term < 0) return_term += 4095;
            acc -= return_term >> 12;
        }
        {
            int d1 = acc * *(volatile int *)0x1f800000;
            int d2, prev;
            if (d1 < 0) d1 += 65535;
            car->steer_vel += d1 >> 16;
            d2 = car->steer_vel * *(volatile int *)0x1f800000;
            prev = car->steer_angle;
            if (d2 < 0) d2 += 65535;
            next_steer = prev + (d2 >> 16);
        }
        if ((target > 0 && target < next_steer) || (target < 0 && next_steer < target) ||
            (car->steer_angle < target && next_steer >= target) || (car->steer_angle > target && next_steer <= target)) {
            car->steer_angle = target;
            car->steer_vel = 0;
        } else {
            car->steer_angle = next_steer;
        }
    } else {
        int st;
        if (input->flags & 8) {
            st = input->steer;
            if (st < 0) {
                st = -st;
            }
            st = (short)curve_table_lookup(&k_gtmain_analog_steer_curve, (short)st);
            if (input->steer < 0) {
                st = -st;
            }
        } else {
            st = input->steer * input->steer;
            if (st < 0) st += 4095;
            st >>= 12;
            if (input->steer < 0) {
                st = -st;
            }
        }
        if (st >= 0) {
            int r = car->steer_limit_right * st;
            if (r < 0) r += 4095;
            car->steer_angle = r >> 12;
        } else {
            int r = car->steer_limit_left * -st;
            if (r < 0) r += 4095;
            car->steer_angle = r >> 12;
        }
    }

    if ((input->flags & 2) == 0) {
        if (input->f9 != 0 && car->timer_0c == 0) {
            out[0] = 1;
            car->throttle_pedal += g_gtmain_throttle_rise_rate[rate_idx];
            if (car->throttle_pedal > 4096) {
                car->throttle_pedal = 4096;
            }
        } else {
            out[0] = 0;
            if (input->accel != 0) {
                car->throttle_pedal += g_gtmain_throttle_rise_rate[rate_idx];
                if (car->throttle_pedal > 4096) {
                    car->throttle_pedal = 4096;
                }
            } else {
                car->throttle_pedal -= g_gtmain_throttle_fall_rate[rate_idx];
                if (car->throttle_pedal < 0) {
                    car->throttle_pedal = 0;
                }
            }
        }
    } else {
        if (input->f9 != 0) {
            out[0] = 1;
            car->throttle_pedal = 4096;
        } else {
            out[0] = 0;
            car->throttle_pedal = input->accel;
        }
        if (car->throttle_pedal != 0) {
            car->throttle_pedal = (car->throttle_pedal * 3584) / 4096 + 512;
        }
    }

    if ((input->flags & 4) == 0) {
        if (input->brake != 0) {
            car->f14 += g_gtmain_brake_rise_rate[rate_idx];
            if (car->f14 > 4096) {
                car->f14 = 4096;
            }
        } else {
            car->f14 -= g_gtmain_brake_fall_rate[rate_idx];
            if (car->f14 < 0) {
                car->f14 = 0;
            }
        }
    } else {
        car->f14 = input->brake;
        if (car->f14 != 0) {
            car->f14 = (car->f14 * 3584) / 4096 + 512;
        }
    }

    if (car->timer_0c == 0) {
        out[2] = input->f8;
    } else {
        out[2] = 0;
    }

    if (input->fa != 0) {
        car->f69c += g_gtmain_handbrake_rise_rate[rate_idx];
        if (car->f69c > 4096) {
            car->f69c = 4096;
        }
    } else {
        car->f69c -= g_gtmain_handbrake_fall_rate[rate_idx];
        if (car->f69c < 0) {
            car->f69c = 0;
        }
    }

    if (car->flag_698 == 0 && car->timer_0c == 0 && car->drive_mode != DRIVE_STOPPED && (sub->auto_clutch_flag != 1 || car->f69c != 4096)) {
        if (car->clutch_state == 0) {
            out[1] = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
            if (car->f14 != 4096 && (car->rpm > sub->clutch_rpm || car->fwd_speed < -11380 || car->fwd_speed > 11380)) {
                out[1] = 1;
            }
#else
            if (car->f14 != 4096 && car->rpm > sub->clutch_rpm) {
                out[1] = 1;
            }
#endif
        } else {
            out[1] = 1;
            if (car->rpm < sub->idle_rpm) {
                out[1] = 0;
            }
        }
    } else {
        out[1] = 0;
    }
}

/* Shows a notice for a car: a timed notice always replaces the current one, an untimed one
 * only once the current one's timer has run out. */

void car_set_notice(CarPhys *car, int notice, int timer)
{
    if (timer != 0 || car->timer_7ad == 0) {
        car->f7ac = notice;
        car->timer_7ad = timer;
    }
}

struct AiAssistConfig {
    unsigned char f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fa;
};
extern struct AiAssistConfig g_gtmain_ai_assist_cfg_table[];
struct CarControllerInput;
void car_apply_abs(CarPhys *car);
void car_apply_tcs(CarPhys *car);

void car_update_player_controls(CarPhys *car, struct CarControllerInput *input, int car_idx)
{
    /* Scratchpad control outputs at PHYS_SCRATCH->ctrl (4-byte stride per car). */
    car_apply_player_input(car, input, (unsigned char *)&PHYS_SCRATCH->ctrl[car_idx], car_idx);
    car->throttle = car->throttle_pedal;
    car->brake_front = car->f14;
    car->brake_rear = car->f14;
    if (g_gtmain_ai_assist_cfg_table[car_idx].f6 != 0) {
        car_apply_abs(car);
    }
    if (car->gear == 0 || g_gtmain_ai_assist_cfg_table[car_idx].f5 != 0) {
        car_apply_tcs(car);
    }
}

/* Caches each car's step delta in the scratchpad: its velocity and yaw rate
 * scaled by its step time. */

void car_cache_step_deltas(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        /* the scratchpad's step delta {x, z, height, yaw} for car i */
        int *delta = ((int (*)[4])0x1f8000b4)[i];
        SCRATCH_STEP_TIME = car->dt;
        delta[0] = (car->vel[0] * SCRATCH_STEP_TIME) / 65536;
        delta[1] = (car->vel[1] * SCRATCH_STEP_TIME) / 65536;
        delta[2] = (car->vel[2] * SCRATCH_STEP_TIME) / 65536;
        delta[3] = (car->yaw_vel * SCRATCH_STEP_TIME) / 65536;
    }
}
