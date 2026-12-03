#include "car_physics.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"

typedef struct {
    int dt;
} SpadRoot5D;

typedef struct {
    unsigned char lead_padding[0x4e0];
    int tire_load_bias;
    unsigned char before_heat_gains_padding[0x0c];
    short front_lateral_heat_gain;
    short rear_lateral_heat_gain;
    short front_spin_heat_gain;
    short rear_spin_heat_gain;
} CarCfg5D;

typedef struct {
    unsigned char lead_padding[0x38];
    int f38;
    unsigned char pad03c[0x48];
    WheelPhys wheel[4];
    CarCfg5D cfg;
    unsigned char before_state_padding[0x699 - 0x194 - sizeof(CarCfg5D)];
    signed char state_699;
} CarSub5D;

extern int g_gtmain_tire_hot_grip_loss_q12;
extern int g_gtmain_tire_pit_grip_thresh_q12;
extern int g_gtmain_tire_temp_warn_thresh;
extern int g_gtmain_tire_warn_grip_loss_q12;

void car_update_tire_wear(CarSub5D *sub)
{
    CarCfg5D *cfg = &sub->cfg;
    int i;

    for (i = 0; i < 2; i++) {
        WheelPhys *w = &sub->wheel[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                                load = (load + cfg->tire_load_bias) / 3;
                heat = FMUL32(w->f20, cfg->front_spin_heat_gain) + FMUL32(w->f22, cfg->front_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), ((SpadRoot5D *)0x1f800000)->dt);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 2; i < 4; i++) {
        WheelPhys *w = &sub->wheel[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                                load = (load + cfg->tire_load_bias) / 3;
                heat = FMUL32(w->f20, cfg->rear_spin_heat_gain) + FMUL32(w->f22, cfg->rear_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), ((SpadRoot5D *)0x1f800000)->dt);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        WheelPhys *w = &sub->wheel[i];
        if (w->temperature >= g_gtmain_tire_temp_max) {
            w->temperature = g_gtmain_tire_temp_max;
            w->grip = 4096 - g_gtmain_tire_hot_grip_loss_q12;
            w->temperature_index = 127;
        } else if (w->temperature >= g_gtmain_tire_temp_warn_thresh) {
            int r = (int)(((long long)(w->temperature - g_gtmain_tire_temp_warn_thresh) << 12) / (g_gtmain_tire_temp_max - g_gtmain_tire_temp_warn_thresh));
            int g = 4096 - FMUL(r, g_gtmain_tire_hot_grip_loss_q12 - g_gtmain_tire_warn_grip_loss_q12);
            w->grip = g - g_gtmain_tire_warn_grip_loss_q12;
            if (r >= 4096) {
                w->temperature_index = 127;
            } else {
                w->temperature_index = (r >> 6) + 64;
            }
        } else if (w->temperature >= 0) {
            int r = (int)(((long long)w->temperature << 12) / g_gtmain_tire_temp_warn_thresh);
            w->grip = 4096 - FMUL(r, g_gtmain_tire_warn_grip_loss_q12);
            if (r >= 4096) {
                w->temperature_index = 63;
            } else {
                w->temperature_index = r >> 6;
            }
        } else if (w->temperature >= g_gtmain_tire_temp_cold_min) {
            int r = (int)(((long long)(-w->temperature) << 12) / (-g_gtmain_tire_temp_cold_min));
            w->grip = 4096 - FMUL(r, *(int *)g_gtmain_tire_cold_grip_loss_q12);
            if (r >= 4096) {
                w->temperature_index = -63;
            } else {
                w->temperature_index = -(r >> 6);
            }
        } else {
            w->grip = 4096;
            w->temperature_index = -128;
        }
    }

    if ((sub->f38 & 0xc0000) == 0) {
        for (i = 0; i < 4; i++) {
            WheelPhys *w = &sub->wheel[i];
            if (w->temperature >= 0 && w->grip < g_gtmain_tire_pit_grip_thresh_q12) {
                unsigned char *f3a = (unsigned char *)&sub->f38 + 2;
                *f3a |= 4;
                if (sub->state_699 != 0) {
                    *f3a |= 8;
                }
                break;
            }
        }
    }
}

typedef struct {
    int axle_ref_speed;
    int drive;
    int brake;
    int pad[4];
} CarDynamicsScratchAxle;

typedef struct {
    CarDynamicsScratchAxle axle[2];
    int rpm_copy;
    int gear_rpm;
    short sin_hdg;
    short cos_hdg;
    int inv_inertia;
    int saved_speed;
    int ref_speed;
    int drag;
} CarDynamicsScratchCar;

typedef struct {
    int dt;
    CarDynamicsScratchCar cars[6];
} CarDynamicsScratchpad;

typedef struct {
    int load;
    unsigned char before_surface_padding[0x14];
    unsigned char surface;
    unsigned char after_surface_padding[0x2b];
} CarDynamicsWheel;

typedef struct {
    unsigned char lead_padding[4];
    int dt;
    unsigned char before_heading_padding[6];
    short heading;
    unsigned char before_flags_padding[0x2a];
    unsigned char state_flags;
    unsigned char before_wheels_padding[0x5d];
    CarDynamicsWheel wheel[4];
    unsigned char before_speed_padding[0x6bc - 0x98 - sizeof(CarDynamicsWheel) * 4];
    int speed;
    int after_speed_padding;
    int axle_speed[2];
    unsigned char before_axle_flags_padding[0x2c];
    unsigned char flag[2];
    unsigned char before_collision_padding[0x8a];
    int collision_force_accum;
    unsigned char before_wall_force_padding[0x0c];
    int wall_force_front;
    int wall_force_side;
    int wall_force_rear;
} CarDynamicsBody;

typedef struct {
    unsigned char header_padding[40];
    CarDynamicsBody sub;
    unsigned char tail_padding[3380 - 40 - sizeof(CarDynamicsBody)];
} CarDynamicsSlot;

#define SPAD ((CarDynamicsScratchpad *)0x1f800000)

struct DragCurve;
extern struct DragCurve g_gtmain_aero_drag_curve;

void car_calc_drivetrain(void *car, int idx);
void car_apply_collision_force(CarPhys *car, int idx);
int curve_eval_i32(void *c, int x);
void car_calc_longitudinal_forces(void *sub, int car_idx);
void car_integrate_axle_speed(CarPhys *car, int idx, int axle);
void car_store_wheel_slip(CarPhys *car, int idx);
void car_update_wheel_grip(CarPhys *car);
void car_calc_cornering_forces(void *car);
void car_calc_lateral_forces(CarPhys *car, int idx);
void car_integrate_longitudinal(CarPhys *car, int idx);
void car_update_gearbox(CarPhys *car, int idx);
void car_integrate_yaw_and_lateral(CarPhys *car, int idx);
void car_integrate_world_velocity(void *car);

void step_car_dynamics(CarDynamicsSlot *cars, int count)
{
    int i, j, k;

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        int sum_load;
        int drag_c;

        SPAD->cars[i].sin_hdg = gt_sin_tbl[cars[i].sub.heading & 0xfff];
        SPAD->cars[i].cos_hdg = gt_cos_tbl[cars[i].sub.heading & 0xfff];
        SPAD->dt = cars[i].sub.dt;
        car_calc_drivetrain(sub, i);
        cars[i].sub.wall_force_front = 0;
        cars[i].sub.wall_force_rear = 0;
        cars[i].sub.wall_force_side = 0;
        cars[i].sub.collision_force_accum = 0;
        car_apply_collision_force(sub, i);

        sum_load = 0;
        for (k = 0; k < 4; k++) {
            sum_load += ({
                long long _p = (long long)(int)sub->wheel[k].load * (long long)(int)g_gtmain_surface_drag_scale_q12[sub->wheel[k].surface];
                if (_p < 0) _p += 4095;
                (int)(_p >> 12);
            });
        }

        if (sub->speed > 0) {
            drag_c = -curve_eval_i32(&g_gtmain_aero_drag_curve, sub->speed);
        } else if (sub->speed < 0) {
            drag_c = curve_eval_i32(&g_gtmain_aero_drag_curve, -sub->speed);
        } else {
            drag_c = 0;
        }
        SPAD->cars[i].drag = ({
            long long _p = (long long)(int)drag_c * (long long)(int)sum_load;
            if (_p < 0) _p += 4095;
            (int)(_p >> 12);
        });
    }

    for (i = 0; i < count; i++) {
        CarDynamicsScratchCar *sp = &SPAD->cars[i];
        CarDynamicsBody *sub = &cars[i].sub;
        sp->saved_speed = sub->speed;
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        *(volatile int *)0x1f800000 = sub->dt >> 1;
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        int j2;
        int d;
        SPAD->dt = sub->dt >> 1;
        d = 0;
        for (j2 = 0; j2 < 2; j2++) {
            if (sub->flag[j2] == 0) {
                sub->axle_speed[j2] += d;
            } else {
                if (SPAD->cars[i].axle[j2].axle_ref_speed < SPAD->cars[i].ref_speed && sub->axle_speed[j2] > SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j2] = SPAD->cars[i].saved_speed;
                } else if (SPAD->cars[i].axle[j2].axle_ref_speed > SPAD->cars[i].ref_speed && sub->axle_speed[j2] < SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j2] = SPAD->cars[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_store_wheel_slip(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_update_wheel_grip(sub);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_calc_cornering_forces(sub);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_calc_lateral_forces(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_longitudinal(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        *(volatile int *)0x1f800000 = sub->dt - (sub->dt >> 1);
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
        for (j = 0; j < 2; j++) {
            if (sub->flag[j] != 0) {
                if (SPAD->cars[i].axle[j].axle_ref_speed < SPAD->cars[i].ref_speed && sub->axle_speed[j] > SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j] = SPAD->cars[i].saved_speed;
                } else if (SPAD->cars[i].axle[j].axle_ref_speed > SPAD->cars[i].ref_speed && sub->axle_speed[j] < SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j] = SPAD->cars[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_update_gearbox(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_yaw_and_lateral(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_world_velocity(sub);
    }

    if (g_gtmain_tire_temp_max != 0) {
        for (i = 0; i < count; i++) {
            CarDynamicsBody *sub = &cars[i].sub;
            if ((sub->state_flags & 0x10) == 0) {
                SPAD->dt = sub->dt;
                car_update_tire_wear(sub);
            }
        }
    }
}
