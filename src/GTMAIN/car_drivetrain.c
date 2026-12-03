#include "gt_phys_math.h"
#include "car_physics.h"

enum {
    CLUTCH_DISENGAGED = 0,
    CLUTCH_ENGAGED = 1,
    CLUTCH_ENGAGING = 2,
    CLUTCH_SHIFTING = 3
};
#include "gtmain_internal.h"

long long __divdi3(long long, long long);

/* Q12 (unity 4096) longitudinal wheel-slip ratio for one axle.
 * Near-zero wheel speed ([-568, 568] inclusive) stores magnitude 4096 (or 0 if
 * equal to car_speed) with separate sign (-1/+1/0) and dir=-1; otherwise divides
 * (car_speed - wheel_speed) << 12 (32-bit two's-complement signed shift) by
 * wheel_speed (driving) or car_speed (braking), narrows to short before clamping
 * to [-4096, 4096], and tapers linearly below 22760 via integer /4096. */
static void calc_wheel_slip_ratio(CarScratchAxle *axle, int car_speed, int wheel_speed)
{
    axle->wheel_speed = wheel_speed;
    axle->dir = 0;
    if (wheel_speed >= -568 && wheel_speed <= 568) {
        if (wheel_speed < car_speed) {
            axle->slip = 4096;
            axle->sign = -1;
        } else if (car_speed < wheel_speed) {
            axle->slip = 4096;
            axle->sign = 1;
        } else {
            axle->slip = 0;
            axle->sign = 0;
        }
        axle->dir = -1;
    } else if (wheel_speed > 0) {
        if (wheel_speed >= car_speed) {
            axle->slip = __divdi3((long long)(car_speed - wheel_speed) << 12, (long long)wheel_speed);
            axle->sign = 1;
            axle->dir = 1;
        } else {
            if (car_speed >= -568 && car_speed <= 568) {
                axle->slip = 0;
            } else {
                axle->slip = __divdi3((long long)(car_speed - wheel_speed) << 12, (long long)car_speed);
            }
            axle->sign = -1;
            axle->dir = -1;
        }
    } else {
        if (car_speed >= wheel_speed) {
            axle->slip = __divdi3((long long)(car_speed - wheel_speed) << 12, (long long)wheel_speed);
            axle->sign = -1;
            axle->dir = 1;
        } else {
            if (car_speed >= -568 && car_speed <= 568) {
                axle->slip = 0;
            } else {
                axle->slip = __divdi3((long long)(car_speed - wheel_speed) << 12, (long long)car_speed);
            }
            axle->sign = 1;
            axle->dir = -1;
        }
    }
    if (axle->slip > 4096) {
        axle->slip = 4096;
    } else if (axle->slip < -4096) {
        axle->slip = -4096;
    }
    if (axle->dir == 0) {
        axle->slip = 0;
    } else {
        int v = (axle->dir > 0) ? wheel_speed : car_speed;
        if (v < 0) {
            v = -v;
        }
        if (v < 22760) {
            int scale = __divdi3((long long)v << 12, 22760);
            axle->slip = (scale * axle->slip) / 4096;
        }
    }
}

typedef struct {
    unsigned char before_base_inertia_padding[0x28];
    unsigned short f028;
    unsigned char before_drive_type_padding[0x3f6];
    unsigned char drive_type;
    unsigned char after_drive_type_padding[3];
    int vcd_ratio;
    unsigned char after_vcd_ratio_padding[0x1c];
    int gear_ratio[8];
    int gear_inv[8];
    unsigned char after_gear_inv_padding[2];
    short f486;
    short f488;
    unsigned char before_clutch_k_padding[6];
    int clutch_k;
    short clutch_t3;
    short clutch_t2;
    unsigned char before_inertia_padding[0x24];
    short inertia_f;
    short inertia_r;
    int brake_f;
    int brake_r;
    int handbrake_r;
} DrivetrainCarSpec;

typedef struct {
    unsigned char before_throttle_padding[0x12];
    short f012;
    unsigned char before_brake_input_padding[2];
    short f016;
    short f018;
    unsigned char before_gear_padding[6];
    unsigned char gear;
    unsigned char after_gear_padding[0x77];
    int wheel_fl;
    unsigned char after_wheel_fl_padding[0x40];
    int wheel_fr;
    unsigned char after_wheel_fr_padding[0x40];
    int wheel_rl;
    unsigned char after_wheel_rl_padding[0x40];
    int wheel_rr;
    unsigned char after_wheel_rr_padding[0x2c];
    DrivetrainCarSpec spec;
    unsigned char after_spec_padding[0x69b - 0x194 - sizeof(DrivetrainCarSpec)];
    unsigned char clutch;
    short handbrake;
    unsigned char after_handbrake_padding[0x1e];
    int f6bc;
    int side_speed;
    int speed_f;
    int speed_r;
    unsigned char after_axle_speeds_padding[0x2c];
    unsigned char flag_f;
    unsigned char flag_r;
    unsigned char after_axle_flags_padding[0x66];
    int engine_rpm;
    unsigned char after_engine_rpm_padding[0x24];
    int f788;
} DrivetrainCarState;

typedef struct {
    int front_drive;
    int front_brake;
    int after_front_axle_padding[5];
    int rear_drive;
    int rear_brake;
    int after_rear_axle_padding[4];
    int rpm_copy;
    int gear_rpm;
    int before_inv_inertia_padding;
    int inv_inertia;
    int tail_padding[4];
} DrivetrainScratchCar;

typedef struct {
    unsigned char f00;
    signed char f01;
    unsigned char f02;
    unsigned char f03;
} DrivetrainScratchInput;

typedef struct {
    int dt;
    int after_dt_padding;
    DrivetrainScratchCar cars[6];
} DrivetrainScratchRoot;

#define SPAD ((DrivetrainScratchRoot *)0x1f800000)
#define SPAD_IN ((DrivetrainScratchInput *)0x1f8001fc)

int car_engine_torque(struct EngineCar *);

void car_calc_drivetrain(DrivetrainCarState *car, int idx)
{
    DrivetrainCarSpec *spec;
    int vcd_torque;
    int torque;
    int inertia;

    SPAD->cars[idx].gear_rpm = 0;
    SPAD->cars[idx].rpm_copy = 0;
    spec = &car->spec;

    switch (car->clutch) {
        case CLUTCH_DISENGAGED:
            if (SPAD_IN[idx].f01 == 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
                if (car->f6bc < -11380 || car->f6bc > 11380) {
                    car->clutch = CLUTCH_SHIFTING;
                } else {
                    car->clutch = CLUTCH_ENGAGING;
                }
#else
                car->clutch = CLUTCH_ENGAGING;
#endif
            }
            break;
        case CLUTCH_ENGAGED:
            if (SPAD_IN[idx].f01 == 0) {
                car->clutch = CLUTCH_DISENGAGED;
            }
            break;
    }

    /* 32-bit Q12 (unity 4096, truncating toward zero) brake products; not 64-bit FMUL. */
    SPAD->cars[idx].front_brake = FMUL32(car->f016, spec->brake_f);
    SPAD->cars[idx].rear_brake = FMUL32(car->f018, spec->brake_r) + FMUL32(car->handbrake, spec->handbrake_r);

    if (car->clutch == CLUTCH_DISENGAGED) {
        SPAD->cars[idx].front_drive = 0;
        SPAD->cars[idx].rear_drive = 0;
        car->flag_f = 0;
        car->flag_r = 0;
    } else {
        if (spec->drive_type == DRIVETRAIN_4WD_FRONT) {
            int k = FMUL32(spec->f486, spec->f488);
            vcd_torque = FMUL(FMUL(k, car->speed_f) - car->speed_r, spec->vcd_ratio);
        } else {
            vcd_torque = 0;
        }

        switch (spec->drive_type) {
            case DRIVETRAIN_REAR:
            case DRIVETRAIN_4WD_REAR:
                car->flag_f = 0;
                car->flag_r = 8;
                break;
            case DRIVETRAIN_FRONT:
                car->flag_f = 8;
                car->flag_r = 0;
                break;
            case DRIVETRAIN_4WD_FRONT:
                car->flag_f = 8;
                car->flag_r = 4;
                break;
            case DRIVETRAIN_4WD:
                car->flag_f = 4;
                car->flag_r = 8;
                break;
        }

        if (car->clutch == CLUTCH_ENGAGED) {
            torque = FMUL32(car_engine_torque((struct EngineCar *)car), spec->gear_ratio[car->gear]);
            if (car->gear == 0) {
                torque = -torque;
            }
            switch (spec->drive_type) {
                case DRIVETRAIN_FRONT:
                    SPAD->cars[idx].front_drive = torque;
                    SPAD->cars[idx].rear_drive = 0;
                    break;
                case DRIVETRAIN_4WD_FRONT:
                    SPAD->cars[idx].front_drive = torque - vcd_torque;
                    SPAD->cars[idx].rear_drive = vcd_torque;
                    break;
                case DRIVETRAIN_REAR:
                    SPAD->cars[idx].front_drive = 0;
                    SPAD->cars[idx].rear_drive = torque;
                    break;
                case DRIVETRAIN_4WD:
                    SPAD->cars[idx].front_drive = FMUL(torque, spec->vcd_ratio);
                    SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                    break;
                case DRIVETRAIN_4WD_REAR: {
                    int diff = car->speed_r - car->speed_f;
                    int sr = car->speed_r;
                    int lat;
                    if (sr < 0) {
                        diff = -diff;
                        sr = -sr;
                    }
                    if (diff > 0) {
                        if (sr >= 45520) {
                            sr = 4096;
                        } else {
                            sr = (sr << 12) / 45520;
                        }
                        diff = FMUL(sr, diff) / 16;
                        if (diff > 2048) {
                            diff = 2048;
                        }
                        lat = car->f788;
                        if (lat < 0) {
                            lat = -lat;
                        }
                        if (lat > 0) {
                            SPAD->cars[idx].front_drive = FMUL(diff, torque);
                            SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                            car->flag_f = 4;
                        } else {
                            SPAD->cars[idx].front_drive = FMUL(diff, torque);
                            SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                            car->flag_f = 4;
                        }
                    } else {
                        SPAD->cars[idx].front_drive = 0;
                        SPAD->cars[idx].rear_drive = torque;
                    }
                    break;
                }
            }
        } else if (car->clutch == CLUTCH_ENGAGING || car->clutch == CLUTCH_SHIFTING) {
            int eng_t;
            int cl_t;

            SPAD->cars[idx].rpm_copy = car->engine_rpm;

            switch (spec->drive_type) {
                case DRIVETRAIN_REAR:
                case DRIVETRAIN_4WD:
                case DRIVETRAIN_4WD_REAR:
                    SPAD->cars[idx].gear_rpm = FMUL(spec->gear_inv[car->gear], car->speed_r);
                    break;
                case DRIVETRAIN_FRONT:
                case DRIVETRAIN_4WD_FRONT:
                    SPAD->cars[idx].gear_rpm = FMUL(spec->gear_inv[car->gear], car->speed_f);
                    break;
            }

            if (car->gear == 0) {
                SPAD->cars[idx].gear_rpm = -SPAD->cars[idx].gear_rpm;
            }

            if (car->clutch == CLUTCH_SHIFTING) {
                if (SPAD->cars[idx].rpm_copy > SPAD->cars[idx].gear_rpm) {
                    car->f012 = 0;
                } else {
                    car->f012 = 4096;
                }
            }

            eng_t = car_engine_torque((struct EngineCar *)car);
            if (car->clutch == CLUTCH_SHIFTING) {
                cl_t = spec->clutch_t3;
            } else {
                cl_t = spec->clutch_t2;
            }

            if (SPAD->cars[idx].rpm_copy < SPAD->cars[idx].gear_rpm) {
                cl_t = -cl_t;
            }

            /* Outer step time is Q16 (FMUL_16, bias 65535); inner torque*clutch_k is Q12 (FMUL, bias 4095). */
            car->engine_rpm += FMUL_16(SPAD->dt, FMUL(eng_t - cl_t, spec->clutch_k));

            if (car->gear == 0) {
                cl_t = -cl_t;
            }
            torque = FMUL(cl_t, spec->gear_ratio[car->gear]);

            switch (spec->drive_type) {
                case DRIVETRAIN_FRONT:
                    SPAD->cars[idx].front_drive = torque;
                    SPAD->cars[idx].rear_drive = 0;
                    break;
                case DRIVETRAIN_4WD_FRONT:
                    SPAD->cars[idx].front_drive = torque - vcd_torque;
                    SPAD->cars[idx].rear_drive = vcd_torque;
                    break;
                case DRIVETRAIN_REAR:
                case DRIVETRAIN_4WD_REAR:
                    SPAD->cars[idx].front_drive = 0;
                    SPAD->cars[idx].rear_drive = torque;
                    break;
                case DRIVETRAIN_4WD:
                    SPAD->cars[idx].front_drive = FMUL(torque, spec->vcd_ratio);
                    SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                    break;
            }
        }
    }

    if (SPAD->cars[idx].front_brake != 0) {
        car->flag_f |= 2;
    }
    if (SPAD->cars[idx].rear_brake != 0) {
        car->flag_r |= 2;
    }
    if (car->wheel_fl == 0 && car->wheel_fr == 0) {
        car->flag_f |= 1;
    }
    if (car->wheel_rl == 0 && car->wheel_rr == 0) {
        car->flag_r |= 1;
    }

    inertia = spec->f028;
    if ((car->flag_f & 1) == 0) {
        int a;
        if (car->flag_f & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_f;
        }
        inertia += a;
    }
    if ((car->flag_r & 1) == 0) {
        int a;
        if (car->flag_r & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_r;
        }
        inertia += a;
    }
    SPAD->cars[idx].inv_inertia = 0x1000000 / (short)inertia;
}

typedef struct {
    CarScratchAxle axle[2];
    int rpm_copy;
    int gear_rpm;
    short sin_hdg;
    short cos_hdg;
    int inv_inertia;
    int saved_speed;
    int f50;
    int drag;
} SpadCar5A0;

typedef struct {
    int dt;
    SpadCar5A0 cars[6];
} SpadRoot5A0;

typedef struct {
    unsigned char before_load_padding[0x18];
    int load;
    unsigned char pad1c[0x14];
    short f30;
    unsigned char tail_padding[0x44 - 0x32];
} Wheel5A0;

typedef struct {
    unsigned char before_wheels_padding[0x84];
    Wheel5A0 wheel[4];
    unsigned char after_wheels_padding[0x3ac - 0x194];
    unsigned char curve_f[0x40];
    unsigned char curve_r[0x40];
    unsigned char pad42c[0x6c4 - 0x42c];
    int axle_speed[2];
    unsigned char pad6cc[0x6e0 - 0x6cc];
    int front_drive_force;
    int rear_drive_force;
    int front_brake_force;
    int f6ec;
} CarSub5A0;

int curve_table_lookup();

void car_calc_longitudinal_forces(CarSub5A0 *sub, int car_idx)
{
    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].f50 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed;
    calc_wheel_slip_ratio(&((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0], ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed, sub->axle_speed[0]);
    calc_wheel_slip_ratio(&((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1], ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed, sub->axle_speed[1]);

    sub->wheel[0].f30 = sub->wheel[1].f30 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].slip;
    sub->wheel[2].f30 = sub->wheel[3].f30 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].slip;

    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].grip_coeff = curve_table_lookup(sub->curve_f, ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].slip);
    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].grip_coeff = curve_table_lookup(sub->curve_r, ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].slip);

    if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].dir > 0) {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].drive_force = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].grip_coeff,
            (long long)(sub->wheel[0].load + sub->wheel[1].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].sign == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].drive_force = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].drive_force;
        }
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].brake_force = 0;
    } else {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].drive_force = 0;
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].brake_force = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].grip_coeff,
            (long long)(sub->wheel[0].load + sub->wheel[1].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].sign == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].brake_force = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].brake_force;
        }
    }

    if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].dir > 0) {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].drive_force = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].grip_coeff,
            (long long)(sub->wheel[2].load + sub->wheel[3].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].sign == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].drive_force = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].drive_force;
        }
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].brake_force = 0;
    } else {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].drive_force = 0;
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].brake_force = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].grip_coeff,
            (long long)(sub->wheel[2].load + sub->wheel[3].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].sign == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].brake_force = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].brake_force;
        }
    }

    sub->front_drive_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].drive_force;
    sub->rear_drive_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].drive_force;
    sub->front_brake_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].brake_force;
    sub->f6ec = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].brake_force;
}

/* Axle wheel speed: integrates each axle's speed from drive and brake torque
 * and copies the axle slip from the scratchpad into the car's wheels. */

void car_store_wheel_slip(CarPhys *car, int idx)
{
    int v;
    v = PHYS_SCRATCH->car[idx].axle[0].slip;
    if (v < 0) v = -v;
    car->w[1].f20 = v;
    car->w[0].f20 = v;

    v = PHYS_SCRATCH->car[idx].axle[1].slip;
    if (v < 0) v = -v;
    car->w[3].f20 = v;
    car->w[2].f20 = v;

    v = PHYS_SCRATCH->car[idx].axle[0].slip / 32;
    if (v < -128) v = -128;
    if (v > 127) v = 127;
    car->w[1].long_slip = v;
    car->w[0].long_slip = v;

    v = PHYS_SCRATCH->car[idx].axle[1].slip / 32;
    if (v < -128) v = -128;
    if (v > 127) v = 127;
    /* narrowing local keeps signed-byte truncation ahead of both stores */
    {
        signed char r = v;
        car->w[3].long_slip = r;
        car->w[2].long_slip = r;
    }
}

void car_integrate_axle_speed(CarPhys *car, int idx, int axle)
{
    CarCfg *cfg = &car->cfg;
    int v;

    if (car->axle_flags[axle] & 8) {
        int gear;
        v = -(PHYS_SCRATCH->car[idx].axle[axle].drive_force + PHYS_SCRATCH->car[idx].axle[axle].brake_force);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].drive;
        gear = car->gear;
        v = ((long long)v << 12) / cfg->c444[gear];
        v = FMUL(v << 10, cfg->c49c[gear]);
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    } else if (car->axle_flags[axle] & 4) {
        v = -(PHYS_SCRATCH->car[idx].axle[axle].drive_force + PHYS_SCRATCH->car[idx].axle[axle].brake_force);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].drive;
        v = ((long long)v << 12) / cfg->c444[car->gear];
        v = ((long long)v << 12) / cfg->c498[axle];
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    }

    if (car->axle_flags[axle] & 2) {
        v = PHYS_SCRATCH->car[idx].axle[axle].brake;
        v = ((long long)v << 12) / cfg->c444[car->gear];
        v = ((long long)v << 12) / cfg->c498[axle];
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        v = FMUL(cfg->tire_radius[axle], v);
        if (car->axle_fwd_speed[axle] > 0) {
            car->axle_fwd_speed[axle] -= v;
            if (car->axle_fwd_speed[axle] < 0) {
                car->axle_fwd_speed[axle] = 0;
            }
        } else if (car->axle_fwd_speed[axle] < 0) {
            car->axle_fwd_speed[axle] += v;
            if (car->axle_fwd_speed[axle] > 0) {
                car->axle_fwd_speed[axle] = 0;
            }
        }
    }
}

/* Advances a car's engine speed through its clutch state and applies the
 * gear car_select_gear chooses. */


void car_update_gearbox(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int wheel_rpm;
    int gear;
#ifdef VERSION_EU
    int hold_shift = 0;
#endif

    if (car->clutch_state == CLUTCH_DISENGAGED) {
#if defined(VERSION_US) || defined(VERSION_EU)
        wheel_rpm = FMUL(car_engine_torque((struct EngineCar *)car), cfg->c490);
        car->engine_speed += FMUL_16(wheel_rpm, SCRATCH_STEP_TIME);
#else
        car->engine_speed += FMUL(FMUL32_16(car_engine_torque((struct EngineCar *)car), SCRATCH_STEP_TIME), cfg->c490);
#endif
        if (car->engine_speed < (cfg->idle_rpm << 12) / 60) {
            car->engine_speed = (cfg->idle_rpm << 12) / 60;
        }
    } else {
        switch (cfg->drivetrain) {
        case DRIVETRAIN_REAR:
        case DRIVETRAIN_4WD:
        case DRIVETRAIN_4WD_REAR:
            wheel_rpm = FMUL(cfg->gear_ratio[car->gear], car->axle_fwd_speed[1]);
            break;
        case DRIVETRAIN_FRONT:
        case DRIVETRAIN_4WD_FRONT:
            wheel_rpm = FMUL(cfg->gear_ratio[car->gear], car->axle_fwd_speed[0]);
            break;
        default:
            wheel_rpm = 0;
            break;
        }
        if (car->gear == 0) {
            wheel_rpm = -wheel_rpm;
        }
        if (car->clutch_state == CLUTCH_ENGAGED) {
            car->engine_speed = wheel_rpm;
        } else if (car->clutch_state == CLUTCH_ENGAGING || car->clutch_state == CLUTCH_SHIFTING) {
            if ((PHYS_SCRATCH->car[idx].f3c >= PHYS_SCRATCH->car[idx].f38 && car->engine_speed >= wheel_rpm)
             || (PHYS_SCRATCH->car[idx].f3c <= PHYS_SCRATCH->car[idx].f38 && wheel_rpm >= car->engine_speed)) {
#ifdef VERSION_EU
                hold_shift = 1;
#endif
                car->clutch_state = CLUTCH_ENGAGED;
                car->engine_speed = wheel_rpm;
            }
        }
        if (car->engine_speed < 0) {
            car->engine_speed = 0;
        } else if (car->engine_speed >= ((cfg->rev_limit + 10) << 12) / 60) {
            car->engine_speed = ((cfg->rev_limit + 10) << 12) / 60;
        }
    }
#ifdef VERSION_EU
    gear = car_select_gear(car, (signed char *)&PHYS_SCRATCH->ctrl[idx], hold_shift);
#else
    gear = car_select_gear(car, (signed char *)&PHYS_SCRATCH->ctrl[idx]);
#endif
    if (gear != -1) {
        if (car->clutch_state != CLUTCH_DISENGAGED) {
            car->clutch_state = CLUTCH_SHIFTING;
        }
        car->gear = gear;
    }
}

/* Adds the push of a wall hit, along the wall's normal, to a car's force sums. */

extern int frame_rate;

void car_apply_collision_force(CarPhys *car, int idx)
{
    int steer_sin, steer_cos;
    int lat_f, lat_r;
    int fwd_force, side_force;
    int drive_f;
    int nx, nz;
    int d;
    int s, c;

    if ((car->collision_flags & 1) == 0) {
        return;
    }
    if (car->hit_response == 0) {
        return;
    }
    if (car->flags_3a & 0x10) {
        return;
    }

    steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    lat_f = car->lat_force[0];
    lat_r = car->lat_force[1];
    drive_f = car->front_drive_force + car->front_resist_force;

    fwd_force = car->rear_drive_force + car->f6ec;
    fwd_force += FMUL(steer_cos, drive_f);
    fwd_force -= FMUL(steer_sin, lat_f);
    side_force = lat_r + FMUL(steer_cos, lat_f);
    side_force += FMUL(steer_sin, drive_f);

    c = car->hit_normal[1];
    s = -car->hit_normal[0];
    nx = FMUL32(car->axis_x[0], c) + FMUL32(car->axis_x[1], s);
    nz = FMUL32(car->axis_y[0], c) + FMUL32(car->axis_y[1], s);

    d = FMUL(nx, fwd_force) - FMUL(nz, side_force) + (car->cfg.total_weight >> 1);
    if (d > 0) {
        int hit_nz2, c2;
        int p, q, g2;

        d *= frame_rate;
        d /= 30;
        d *= 8;
        hit_nz2 = car->hit_normal[0];
        c2 = car->hit_normal[1];
        d = -FMUL((int)car->hit_response << 6, d);

        p = FMUL32(hit_nz2, car->axis_x[0]);
        p += FMUL32(c2, car->axis_x[1]);
        q = FMUL32(hit_nz2, car->axis_y[0]) + FMUL32(c2, car->axis_y[1]);

        p = FMUL(p, d);
        q = FMUL(q, d);
        g2 = p / 2;
        car->f794 += g2;
        car->f79c += g2;
#if defined(VERSION_US) || defined(VERSION_EU)
        car->f798 -= q;
#else
        car->f798 += q;
#endif
    }
}

/* Integrates a car's forward speed from the step's longitudinal forces and its scratchpad values. */

#define DIV4096(x) ({ int _t = (x); if (_t < 0) _t += 4095; _t >> 12; })
#define MUL_FX12(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define MUL_FX16(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 65535; (int)(_p >> 16); })

void car_integrate_longitudinal(CarPhys *car, int idx)
{
    int steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    int steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    int force;

    force = DIV4096(steer_cos * car->front_drive_force) + car->rear_drive_force + car->f79c;
    car->f79c = force;
    force += PHYS_SCRATCH->car[idx].f50;
    car->f79c = force;
    force += car->f794;
    force += car->drag_force;
    car->f784 += MUL_FX12(force, PHYS_SCRATCH->car[idx].f44);
    car->fwd_speed = MUL_FX16(car->f784, PHYS_SCRATCH->step_time) + car->fwd_speed;
    if (car->fwd_speed != 0) {
        int resist = DIV4096(steer_cos * car->front_resist_force) + car->f6ec;
        int resist_accel;
        resist -= DIV4096(steer_sin * (car->front_cornering_force + car->lat_force[0]));
        resist_accel = DIV4096(resist * PHYS_SCRATCH->car[idx].f44);
        {
            int next = MUL_FX16(resist_accel, PHYS_SCRATCH->step_time) + car->fwd_speed;
            if ((car->fwd_speed > 0 && next > 0) || (car->fwd_speed < 0 && next < 0)) {
                car->f79c = resist + car->f79c;
                car->f784 = resist_accel + car->f784;
            } else {
                car->f784 += MUL_FX12(-car->fwd_speed, car->dt);
                next = 0;
            }
            car->fwd_speed = next;
        }
    }
}
