#include <abs.h>
#include "car_physics.h"
#include "gtmain_internal.h"
#include "angle_delta.h"
#include "gt_phys_math.h"
/* Per-axle side speeds from the car's side speed and yaw rate, and each axle's slip angle. */


void car_calc_slip_angles(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    int yaw_rate = (car->yaw_vel * 25736) / 4096;   /* 25736: 2 pi in 4.12 fixed point */
    car->axle_side_speed[0] = car->side_speed - (yaw_rate * cfg->c0c) / 4096;
    car->axle_side_speed[1] = car->side_speed + (yaw_rate * cfg->c0e) / 4096;
    car->slip_angle[0] = calc_slip_angle(&car->slip_weight[0], car->axle_fwd_speed[0], car->axle_side_speed[0]);
    car->slip_angle[1] = calc_slip_angle(&car->slip_weight[1], car->axle_fwd_speed[1], car->axle_side_speed[1]);
}


void update_car_slip_angles(char *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        car_calc_slip_angles(cars + i * 3380 + 40);
    }
}


typedef struct {
    unsigned char lead_padding[0x18];
    int f18;
    unsigned char pad1c[6];
    short f22;
    unsigned char before_max_slip_padding[0x0e];
    short f32;
    unsigned char tail_padding[0x10];
} CorneringWheel;

typedef struct {
    unsigned char before_tire_curves_padding[0x1c0];
    unsigned char front_tire_curve[0x2c];
    unsigned char f1ec[0x2c];
} CorneringTireCurves;

typedef struct {
    unsigned char before_steer_padding[0x0e];
    short f0e;
    unsigned char before_wheels_padding[0x74];
    CorneringWheel wheels[4];
    CorneringTireCurves sub;
    unsigned char pad3ac[0x318];
    int front_fwd_speed;
    int rear_fwd_speed;
    short f6cc;
    short f6ce;
    int front_cornering_force;
    int rear_cornering_force;
    unsigned char before_slip_weight_padding[0x18];
    short front_slip_weight;
    short rear_slip_weight;
} CorneringCar;

void car_calc_cornering_forces(CorneringCar *car)
{
    int slip[4];
    int i;
    int val;
    CorneringTireCurves *sub = &car->sub;

    if (car->front_slip_weight == 0) {
        car->front_cornering_force = 0;
        car->wheels[0].f22 = 0;
        car->wheels[1].f22 = 0;
    } else {
        int ang = car->f6cc;
        if (car->front_fwd_speed > 0) {
            val = FMUL(car->front_slip_weight, tire_curve_eval_angle((int)sub->front_tire_curve, angle_delta(car->f0e, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->front_cornering_force = slip[0] + slip[1];
        } else {
            val = FMUL(car->front_slip_weight, tire_curve_eval_angle((int)sub->front_tire_curve, angle_delta(car->f0e + 2048, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->front_cornering_force = -(slip[0] + slip[1]);
        }
    }

    if (car->rear_slip_weight == 0) {
        car->rear_cornering_force = 0;
        car->wheels[2].f22 = 0;
        car->wheels[3].f22 = 0;
    } else {
        int ang = car->f6ce;
        if (car->rear_fwd_speed > 0) {
            val = FMUL(car->rear_slip_weight, tire_curve_eval_angle((int)sub->f1ec, angle_delta(0, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->rear_cornering_force = slip[2] + slip[3];
        } else {
            val = FMUL(car->rear_slip_weight, tire_curve_eval_angle((int)sub->f1ec, angle_delta(2048, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->rear_cornering_force = -(slip[2] + slip[3]);
        }
    }
}

int calc_low_speed_lateral_damping(int fwd_speed, int lat_speed)
{
    int damping;
    int f;
    if (lat_speed > 0) {
        if (lat_speed < 2276) {
            damping = (lat_speed * 14742) / 4096;
        } else {
            damping = 8192;
        }
    } else if (lat_speed < 0) {
        if (lat_speed < -2275) {
            damping = -8192;
        } else {
            damping = (lat_speed * 14742) / 4096;
        }
    } else {
        return 0;
    }
    if (fwd_speed < 0) {
        fwd_speed = -fwd_speed;
    }
    fwd_speed = (5690 - fwd_speed) * 2948;
    if (fwd_speed < 0) {
        fwd_speed += 4095;
    }
    f = fwd_speed >> 12;
    return (short)((f * damping) / 4096);
}

/* Computes each tyre's lateral force from its axle's side speed, scaled by
 * wheel slip, surface grip and load, and sums it per axle. */


int curve_table_lookup();

void car_calc_lateral_forces(CarPhys *car, int idx)
{
    int force[4];
    CarCfg *cfg;
    int steer_cos;
    int steer_sin;
    int speed;
    int axle_speed;
    int side_speed;
    int slip;
    short scale;
    int v;
    int k;

    steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    speed = car->fwd_speed;
    axle_speed = car->axle_fwd_speed[0];
    cfg = &car->cfg;
    steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    slip = speed - axle_speed;
    side_speed = FMUL(steer_cos, car->axle_side_speed[0]) + FMUL(steer_sin, speed);

    scale = FMUL(steer_cos, (short)curve_table_lookup(cfg->lat_scale_curve_f, car->w[0].slip));
    v = FMUL32(scale, tire_curve_eval_signed(cfg->lat_curve_f, side_speed));
    force[0] = force[1] = v;

    if (axle_speed >= -5689 && axle_speed <= 5689 && slip >= -1137 && slip <= 1137) {
        force[0] += (short)calc_low_speed_lateral_damping(axle_speed, side_speed);
        force[1] = force[0];
    }

    {
        int r_axle_speed = car->axle_fwd_speed[1];
        int r_slip = car->fwd_speed - r_axle_speed;
        int r_side_speed = car->axle_side_speed[1];
        short r_scale = curve_table_lookup(cfg->lat_scale_curve_r, car->w[2].slip);
        int rv = FMUL32(r_scale, tire_curve_eval_signed(cfg->lat_curve_r, r_side_speed));
        force[2] = force[3] = rv;

        if (r_axle_speed >= -5689 && r_axle_speed <= 5689 && r_slip >= -1137 && r_slip <= 1137) {
            force[2] += (short)calc_low_speed_lateral_damping(r_axle_speed, r_side_speed);
            force[3] = force[2];
        }
    }

    for (k = 0; k < 4; k++) {
        force[k] = (((short *)g_gtmain_surface_grip_scale_q12)[car->w[k].surface] * force[k]) / 4096;
        force[k] = FMUL(car->w[k].f1c, force[k]);
    }

    car->lat_force[0] = force[0] + force[1];
    car->lat_force[1] = force[2] + force[3];

    for (k = 0; k < 4; k++) {
        int sum = car->w[k].f22 + abs(force[k]);
        if (sum > 32767) {
            sum = 32767;
        }
        car->w[k].f22 = sum;
    }
}

/* Integrates a car's yaw rate from the moment of its axles' side forces and
 * sets its lateral acceleration. */

void car_integrate_yaw_and_lateral(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int front, rear;

    front = car->lat_force[0] + car->front_cornering_force;
    rear = car->lat_force[1] + car->rear_cornering_force;
    front = FMUL(PHYS_SCRATCH->car[idx].steer_cos, front);
    front += FMUL(PHYS_SCRATCH->car[idx].steer_sin, car->front_drive_force + car->front_resist_force);
    if (car->airborne != 0) {
        car->f788 = 0;
        return;
    }
    car->yaw_vel = FMUL_16(FMUL(FMUL(front, cfg->c0c) - FMUL(rear, cfg->c0e), cfg->c60), SCRATCH_STEP_TIME) + car->yaw_vel;
    if (car->yaw_vel > 4096) {
        car->yaw_vel = 4096;
    } else if (car->yaw_vel < -4096) {
        car->yaw_vel = -4096;
    }
    car->f788 = -front - rear - car->f798;
    car->f788 = FMUL(car->f788, cfg->inv_mass);
}

typedef struct {
    char lead_padding[12];
    unsigned short f0c;
    char pad0e[72 - 14];
    short f48[2];
    char pad4c[80 - 76];
    short f50[2];
    char before_inv_mass_padding[448 - 84];
    int inv_mass;
    char before_pause_flag_padding[1688 - 452];
    unsigned char f698;
    char before_airborne_padding;
    signed char f69a;
    char pad69b[5];
    unsigned char drive_mode;
    char before_world_vel_padding[15];
    int world_vel[2];
    int vertical_vel;
    int f6bc[2];
    char before_slip_weights_padding[1776 - 1732];
    int slip_weights;
    int between_slip_and_axle_reserved;
    int axle_flags_pair;
    int f6fc;
    int f700;
    char before_local_accel_padding[1924 - 1796];
    int f784[2];
    char pad78c[1948 - 1932];
    int f79c;
    char before_external_force_padding[1976 - 1952];
    int external_force[2];
} CarVel;

#define SPAD_DT (*(int *)0x1f800000)
#define DIV4096(x) ({ int _t = (x); if (_t < 0) _t += 4095; _t >> 12; })
#define MUL_FX12(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define MUL_FX16(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 65535; (int)(_p >> 16); })

void car_integrate_world_velocity(CarVel *car)
{
    if (car->f698 != 0 || car->f0c != 0 || car->drive_mode == 7) {
        car->f79c = 0;
        car->f700 = 0;
        car->world_vel[0] = 0;
        car->world_vel[1] = 0;
        return;
    }
    if (car->f69a == 0) {
        if (car->slip_weights == 0 && (unsigned int)(car->f6bc[0] + 1137) < 2275 && (car->axle_flags_pair & 0x202) != 0) {
            car->f700 = 0;
            car->world_vel[0] = 0;
            car->world_vel[1] = 0;
            car->f79c = 0;
            car->f784[0] = 0;
            car->f784[1] = 0;
            car->f6bc[0] = 0;
            car->f6bc[1] = 0;
        } else {
            int dx = MUL_FX16(car->f784[0], SPAD_DT);
            int dy = MUL_FX16(car->f784[1], SPAD_DT);
            int i;
            for (i = 0; i < 2; i++) {
                car->world_vel[i] += DIV4096(dx * car->f48[i]) + DIV4096(dy * car->f50[i]);
            }
        }
    }
    if (car->external_force[0] != 0 || car->external_force[1] != 0) {
        int i;
        for (i = 0; i < 2; i++) {
            car->world_vel[i] += MUL_FX16(MUL_FX12(car->external_force[i], car->inv_mass), SPAD_DT);
        }
    }
}
