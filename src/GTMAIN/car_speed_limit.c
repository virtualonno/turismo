#include "gtmain_internal.h"
#include "car_physics.h"

/* A car's top speed: the gearing's limit at the rev limit and, when asked, the highest speed at
   which the drive force still beats rolling and aerodynamic drag. */
#include "gt_phys_math.h"

#include "linear_curve.h"
#include "car_speed_limit.h"

extern LinearCurve g_gtmain_aero_drag_curve;
int curve_eval_i32(LinearCurve *c, int x);

/* Speeds are m/s in q12: 14745 is 3.6 (to km/h) and 1138 its inverse; 25736 is 2 pi. */
static void car_calc_top_speed(CarCfg *cfg)
{
    int kmh_limit, gear, kmh;
    int revs, rpm, torque, force, speed, drag, downforce_f, downforce_r;

    kmh_limit = FMUL(cfg->top_speed, 14745) >> 12;
    gear = 1;
    for (kmh = 0; kmh < kmh_limit; kmh++) {
        revs = FMUL(kmh * 1138, cfg->gear_ratio[gear]);
        rpm = FMUL32(revs, 60);
        torque = curve_eval_i32(&cfg->torque_curve, revs);
        force = FMUL(torque, FMUL_INNER(cfg->gear_ratio[gear], 25736));
        speed = kmh * 1138;
        calc_downforce(cfg, speed, &downforce_f, &downforce_r);
        drag = FMUL(curve_eval_i32(&g_gtmain_aero_drag_curve, speed), g_gtmain_surface_drag_scale_q12[0]);
        drag = FMUL(cfg->total_weight + downforce_f + downforce_r, drag);
        drag -= calc_drag(cfg, speed);
        if (drag < force)
            cfg->top_speed = speed;
        if (gear < cfg->gear_count && cfg->gear_shift_up[gear - 1] < rpm)
            gear++;
    }
}

void car_init_speed_limit(CarCfg *cfg, int update)
{
    int x;
    int d;

    cfg->top_speed = ((long long)((cfg->rev_limit << 12) / 60) << 12) / cfg->gear_ratio[cfg->gear_count];
    x = cfg->mass;
    switch (cfg->drivetrain) {
    case 0:
        x += cfg->inertia_f;
        break;
    case 1:
        x += cfg->inertia_r;
        break;
    }
    d = (FMUL(cfg->brake_torque_f, cfg->inv_tire_radius[0]) + FMUL(cfg->brake_torque_r, cfg->inv_tire_radius[1])) * 2;
    cfg->inv_brake_decel = ((long long)x << 12) / d;
    if (update) {
        car_calc_top_speed(cfg);
    }
}

void car_build_tire_curves(unsigned char *x0, unsigned char *y0,
                  unsigned char *z0, unsigned char *w0, int n,
                  unsigned char *x1, unsigned char *y1,
                  unsigned char *z1, unsigned char *w1, int m,
                  CurveSamples *y, CurveSamples *z, CurveSamples *w,
                  short *axis, short *ys, short *zs, short *ws,
                  short *peak0, short *peak1)
{
    int i, j, reverseOffset, forwardOffset;
    int max;
    short value;

    max = 0;
    x0[0] = 0;
    y0[0] = 0;
    x1[0] = 0;
    y1[0] = 0;
    *peak0 = 0;
    for (i = 0; i < n; i++) {
        reverseOffset = i + 1;
        j = n - reverseOffset;
        axis[j] = (-x0[i] * 4096) / 255;
        value = ys[j] = (y0[i] << 12) / 200;
        if (max < value) {
            max = value;
            *peak0 = axis[j];
        }
        zs[j] = (z0[i] << 12) / 200;
        ws[j] = (w0[i] << 12) / 200;
    }

    max = 0;
    *peak1 = 0;
    for (i = 0; i < m; i++) {
        forwardOffset = i - 1;
        j = n + forwardOffset;
        axis[j] = (x1[i] << 12) / 255;
        value = ys[j] = (y1[i] << 12) / 200;
        if (max < value) {
            max = value;
            *peak1 = axis[j];
        }
        zs[j] = (z1[i] << 12) / 200;
        ws[j] = (w1[i] << 12) / 200;
    }

    y->count = n + m - 1;
    y->flags = 0;
    y->mode = 0;
    y->axis = axis;
    y->values = ys;
    z->count = n + m - 1;
    z->flags = 0;
    z->mode = 0;
    z->axis = axis;
    z->values = zs;
    w->count = n + m - 1;
    w->flags = 0;
    w->mode = 0;
    w->axis = axis;
    w->values = ws;
}

/* Stores a car configuration's physics mode. */

void car_set_physics_mode(CarCfg *cfg, int mode)
{
    cfg->physics_mode = mode;
}

/* Sets a car's control mode and the drive mode it starts in. */

enum {
    CTRL_MODE_PLAYER = 0,
    CTRL_MODE_AI_LINE = 2,
    CTRL_MODE_PARKED = 4
};

void car_set_control_mode(CarPhys *car, int mode)
{
    car->state = mode;
    switch ((signed char)mode) {
    case CTRL_MODE_PLAYER: case CTRL_MODE_AI_LINE:
        car->drive_mode = DRIVE_RACE;
        break;
    case CTRL_MODE_PARKED:
        car->drive_mode = DRIVE_STOPPED;
        break;
    }
}

/* Stores a car's transmission setting; in states 2 and 4 it is cleared instead. */

enum {
    TRANS_CAR_STATE_PLAYER = 0,
    TRANS_CAR_STATE_AI_LINE = 2,
    TRANS_CAR_STATE_PARKED = 4
};

void car_set_transmission_mode(CarPhys *car, int mode)
{
    CarCfg *cfg;

    cfg = &car->cfg;
    switch (car->state) {
    case TRANS_CAR_STATE_PLAYER:
        cfg->transmission = mode;
        break;
    case TRANS_CAR_STATE_AI_LINE:
    case TRANS_CAR_STATE_PARKED:
        cfg->transmission = 0;
        break;
    }
}
