#include "gt_config.h"
#include "engine_curve.h"
#include "gt_phys_math.h"
#include "car_physics.h"
#include "gtmain_internal.h"

/* Engine torque at the car's current rpm: turbo spool and boost, the rev limiter, then throttle against engine braking. */

int engine_calc_boost_clamped(EngineCurve *eng, short rpm0, short rpm1);

int car_engine_torque(CarPhys *arg)
{
    CarPhys *car = arg;
    CarCfg *cfg = &car->cfg;
    int throttle;

    if (cfg->has_turbo == 0) {
        throttle = car->throttle;
    } else {
        int target = FMUL32(car->boost_ratio, car->rpm);
        int i;
        int boost;

        for (i = 0; i < 2; i++) {
            if (cfg->turbo_center[i] != 0) {
                long long p;
                int d = FMUL(target - car->spool[i], cfg->turbo_spool_rate[i]);
                p = (long long)d * (long long)SCRATCH_STEP_TIME;
                if (p < 0) p += 65535;
                d = (int)(p >> 16);
                car->spool[i] += d;
                if ((d > 0 && car->spool[i] > car->rpm) || (d < 0 && car->spool[i] < car->rpm)) {
                    car->spool[i] = car->rpm;
                }
            }
        }

        boost = FMUL32(car->throttle, engine_calc_boost_clamped((EngineCurve *)&cfg->torque_curve, car->spool[0], car->spool[1]));
        car->boost = boost;
        throttle = (boost << 12) / engine_calc_boost_clamped((EngineCurve *)&cfg->torque_curve, car->rpm, car->rpm);
        car->boost_ratio = throttle;

        {
            enum {
                TORQUE_BLOWOFF_DISARMED = -1,
                TORQUE_BLOWOFF_ARMED = 0,
                TORQUE_BLOWOFF_MIN_TRIGGER = 1
            };
            if (car->blowoff_state == TORQUE_BLOWOFF_ARMED) {
                if (car->throttle < 2048) {
                    car->blowoff_state = boost;
                    if ((short)boost <= 0) {
                        car->blowoff_state = TORQUE_BLOWOFF_MIN_TRIGGER;
                    }
                }
            } else if (car->blowoff_state == TORQUE_BLOWOFF_DISARMED) {
                if (car->throttle > 3072) {
                    car->blowoff_state = TORQUE_BLOWOFF_ARMED;
                }
            } else {
                car->blowoff_state = TORQUE_BLOWOFF_DISARMED;
            }
        }

        car->spool_peak = car->spool[0];
        if ((int)car->spool_peak < car->spool[1]) {
            car->spool_peak = car->spool[1];
        }
    }

    if (car->rev_limiter_active == 0) {
        if (car->rpm >= cfg->rev_limit) {
            car->rev_limiter_active = 1;
        }
    } else {
        if (car->rpm < cfg->rev_limit - 500) {
            car->rev_limiter_active = 0;
        }
    }

    if (car->rev_limiter_active == 0) {
        return FMUL(throttle, car->full_throttle_torque + car->engine_brake_torque) - car->engine_brake_torque;
    }
    return -car->engine_brake_torque;
}

/* Chooses a car's next gear: by road speed, engine rpm and driven-wheel spin
 * when the gearbox is automatic, or from the shift input when it is manual. */

#if GT_LOCALE_EU
static __inline__ int auto_shift(CarPhys *car, signed char *ctrl, int hold_shift)
#else
static __inline__ int auto_shift(CarPhys *car, signed char *ctrl)
#endif
{
    int gear = car->gear;
    CarCfg *cfg = &car->cfg;

    if (ctrl[0] != 0) {
        return -(gear == 0);
    }
    if (car->fwd_speed >= 1139 && car->gear == 0) {
        return 1;
    }
    if (car->throttle != 0 && car->fwd_speed < 1138) {
        if (car->gear == 1) {
            return -1;
        }
        return 1;
    }
    if (gear > 0 && gear < cfg->gear_count) {
        long long revs = (long long)((((int)cfg->rev_limit + 1000) << 12) / 60) << 12;
        int top_speed = revs / (long long)cfg->gear_ratio[gear];
        if (top_speed < car->fwd_speed) {
            return gear + 1;
        }
    }
    if (car->clutch_state != 1) {
        return -1;
    }
#if GT_LOCALE_EU
    if (hold_shift != 0) {
        return -1;
    }
#endif
    {
        int up_rpm;
        int down_rpm;
        switch (gear) {
        case 0:
            return -1;
        case 1:
            if (cfg->gear_count == 1) {
                return -1;
            }
            up_rpm = cfg->gear_shift_up[0];
            down_rpm = -0x7fffffff;
            break;
        default:
            up_rpm = (gear < cfg->gear_count) ? cfg->gear_shift_up[gear - 1] : 0x7fffffff;
            down_rpm = cfg->gear_shift_down[gear - 2];
            break;
        }
        if (car->rpm < down_rpm) {
            int next_gear = car->gear - 1;
            if ((car->state == 2 || car->drive_mode != DRIVE_RACE) && car->shift_lock != 0) {
                return -1;
            }
            return next_gear;
        }
        if (up_rpm < car->rpm) {
            int next_gear = car->gear + 1;
            switch (cfg->drivetrain) {
            case DRIVETRAIN_REAR:
            case DRIVETRAIN_4WD_REAR: {
                int peak = cfg->drive_peak_slip_r;
                if (car->w[2].grounded != 0 && peak < car->w[2].slip) {
                    return next_gear;
                }
                if (car->w[3].grounded != 0 && peak < car->w[3].slip) {
                    return next_gear;
                }
                break;
            }
            case DRIVETRAIN_4WD: {
                int peak = cfg->drive_peak_slip_r;
                if (car->w[2].grounded != 0 && peak < car->w[2].slip) {
                    return next_gear;
                }
                if (car->w[3].grounded != 0 && peak < car->w[3].slip) {
                    return next_gear;
                }
            }
                /* fallthrough */
            case DRIVETRAIN_FRONT:
            case DRIVETRAIN_4WD_FRONT: {
                int peak = cfg->drive_peak_slip_f;
                if (car->w[0].grounded != 0 && peak < car->w[0].slip) {
                    return next_gear;
                }
                if (car->w[1].grounded != 0 && peak < car->w[1].slip) {
                    return next_gear;
                }
                break;
            }
            }
        }
    }
    return -1;
}

static __inline__ int manual_shift(CarPhys *car, signed char *ctrl)
{
    int gear = car->gear;
    CarCfg *cfg = &car->cfg;

    if (ctrl[0] != 0) {
        return -(gear == 0);
    }
    if (car->gear == 0 && car->throttle_pedal != 0) {
        return 1;
    }
    if (car->shift_lock != 0) {
        car->shift_lock--;
        if (car->shift_lock != 0) {
            return -1;
        }
        if (ctrl[2] != 0) {
            car->shift_lock = 1;
        }
        return -1;
    }
    if (ctrl[2] > 0 && gear < cfg->gear_count) {
        car->shift_lock = 1;
        return car->gear + 1;
    }
    if (ctrl[2] < 0 && gear >= 2) {
        car->shift_lock = 1;
        return car->gear - 1;
    }
    return -1;
}

/* ctrl is the car's control bytes in the scratchpad: [0] asks for reverse
 * (gear 0), [2] is the shift input, positive up and negative down. Returns
 * the gear to select, or -1 to keep the current one. */
#if GT_LOCALE_EU
int car_select_gear(CarPhys *car, signed char *ctrl, int hold_shift)
#else
int car_select_gear(CarPhys *car, signed char *ctrl)
#endif
{
    CarCfg *cfg = &car->cfg;
    int mode;

    if (car->pit_stop_timer != 0) {
        if (car->gear == 1) {
            return -1;
        }
        return 1;
    }

    if (car->drive_mode != DRIVE_RACE) {
        mode = 0;
    } else {
        mode = cfg->transmission;
    }
    switch (mode) {
    case 0:
#if GT_LOCALE_EU
        return auto_shift(car, ctrl, hold_shift);
#else
        return auto_shift(car, ctrl);
#endif
    case 1:
        return manual_shift(car, ctrl);
    }
    return -1;
}
