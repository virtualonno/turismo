#include "gt_config.h"
#include "car_physics.h"
#include "engine_curve.h"
#include "gt_phys_math.h"
#include "gt_render.h"
#include "gtmain_internal.h"

void car_set_physics_mode(CarCfg *cfg, int mode);
void car_set_control_mode(CarPhys *car, int mode);
void car_set_transmission_mode(CarPhys *car, int mode);

enum {
    PHYS_INIT_MODE_UNCHANGED = -1,
    PHYS_INIT_CAR_STATE_PARKED = 4
};

void car_set_drive_modes(CarPhys *car, int physics_mode, int control_mode, int trans_mode)
{
    CarCfg *cfg = &car->cfg;
    if (physics_mode != -1) {
        car_set_physics_mode(cfg, physics_mode);
    }
    if (control_mode != PHYS_INIT_MODE_UNCHANGED) {
        int cur = car->state;
        if (control_mode != cur && cur != PHYS_INIT_CAR_STATE_PARKED && control_mode != PHYS_INIT_CAR_STATE_PARKED) {
            car_set_control_mode(car, control_mode);
        }
    }
    if (trans_mode != -1) {
        car_set_transmission_mode(car, trans_mode);
    }
}

#define FMUL_I(a, b) ({ long long _p_fmi = (long long)(int)(a) * (int)(b); if (_p_fmi < 0) _p_fmi += 4095; (int)(_p_fmi >> 12); })
#define FMUL_I_INNER(a, b) ({ long long _p_fmi_in = (long long)(int)(a) * (int)(b); if (_p_fmi_in < 0) _p_fmi_in += 4095; (int)(_p_fmi_in >> 12); })

typedef struct {
    CurveSamples hdr;
    short xs[12];
    short ys[12];
    short drive_peak_slip;
    short brake_peak_slip;
} CarPhysLongSlipCurve;

typedef struct {
    CurveSamples hdr;
    short ys[12];
} CarPhysLatScaleCurve;

typedef struct {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    short *x_ptr;
    short *y_ptr;
    short xs[6];
    short ys[6];
} CarPhysSteerCurve;

typedef struct {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    short *x_ptr;
    short *y_ptr;
    short xs[8];
    short ys[8];
} CarPhysShortOctCurve;

typedef struct {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    short *x_ptr;
    short *y_ptr;
    short xs[4];
    short ys[4];
} CarPhysShortQuadCurve;

typedef struct {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    int *x_ptr;
    int *y_ptr;
    int xs[4];
    int ys[4];
} CarPhysIntQuadCurve;

typedef struct CarParam {
    int front_len;
    int rear_len;
    short width;
    short height;
    short front_axle_arm;
    short rear_axle_arm;
    short wheelbase;
    short mean_track;
    short rear_weight_ratio;
    short front_weight_ratio;
    short half_track_f;
    short half_track_r;
    unsigned char physics_mode;
    short cg_track_ratio;
    short cg_wheelbase_ratio;
    short ride_height;
    short ride_height_f;
    short ride_height_r;
    int mass;
    int inv_mass;
    int inv_sprung;
    short steer_angle;
    short steer_rate_limit;
    CarPhysSteerCurve steer_curve;
    short peak_slip_angle;
    short steer_rate;
    int inv_yaw_inertia;
    int pitch_lever_inv_inertia_f;
    int pitch_lever_inv_inertia_r;
    int roll_lever_inv_inertia_f;
    int roll_lever_inv_inertia_r;
    EngineCurve eng;
    SuspSpec front;
    SuspSpec rear;
    int top_speed;
    CarPhysShortOctCurve front_slip_angle_curve;
    CarPhysShortOctCurve rear_slip_angle_curve;
    CarPhysLongSlipCurve front_long_slip_curve;
    CarPhysLongSlipCurve rear_long_slip_curve;
    CarPhysLatScaleCurve front_lat_z_curve;
    CarPhysLatScaleCurve rear_lat_z_curve;
    CarPhysLatScaleCurve front_lat_w_curve;
    CarPhysLatScaleCurve rear_lat_w_curve;
    int peak_grip_accel;
    int peak_lat_grip_accel;
    CarPhysShortOctCurve front_lateral_force_curve;
    CarPhysShortOctCurve rear_lateral_force_curve;
    CarPhysIntQuadCurve front_load_grip_curve;
    CarPhysIntQuadCurve rear_load_grip_curve;
    CarPhysShortQuadCurve front_camber_grip_curve;
    CarPhysShortQuadCurve rear_camber_grip_curve;
    int axle_midpoint_offset;
    short camber_f;
    short camber_r;
    Transmission gear;
    int front_brake_torque;
    int rear_brake_torque;
    int handbrake_torque;
    int inv_brake_decel;
    int front_abs_gain;
    int rear_abs_gain;
    int total_weight;
    int front_sprung_weight;
    int rear_sprung_weight;
    int drag_k;
    int downforce_k_f;
    int downforce_k_r;
    short front_tire_roll_heat;
    short rear_tire_roll_heat;
    short front_tire_slip_heat;
    short rear_tire_slip_heat;
} CarParam;

extern unsigned char g_gtmain_front_tire_grip_mult[4];
static unsigned char g_gtmain_rear_tire_grip_mult[12] = { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100 };

/* Boost and tuning bytes share this 16-byte record: byte +2 is AI rubberband mode,
   bytes +9..+15 are tire temperature tuning presets. */
unsigned char g_gtmain_boost_and_tire_tune_bytes[16] = {
    100, 0, 0, 10, 10, 5, 10, 50, 10,
    0, 0, 100, 0, 0, 0, 0
};

extern int g_gtmain_air_density_q12;
struct TransmissionCarSpec;
struct Transmission;
struct EngineCurve;
void engine_build_torque_curve(struct CarSpec *, struct EngineCurve *, void *);
void car_build_transmission(struct TransmissionCarSpec *, struct Transmission *, struct EngineCurve *, int);
int car_find_peak_slip_angle(CarCfg *cfg);
void car_build_tire_curves(unsigned char *x0, unsigned char *y0, unsigned char *z0, unsigned char *w0, int n, unsigned char *x1, unsigned char *y1, unsigned char *z1, unsigned char *w1, int m, CurveSamples *y, CurveSamples *z, CurveSamples *w, short *axis, short *ys, short *zs, short *ws, short *peak0, short *peak1);
int fixed_sqrt(unsigned int value, int fraction);
void car_init_speed_limit(CarCfg *cfg, int update);

static inline int percent_to_fixed(int x) { return (x << 12) / 100; }
static inline int fiftieths_to_fixed(int x) { return (x << 12) / 50; }
static inline int per_six_hundred_to_fixed(int x) { return (x << 12) / 600; }

/* Converts millimeter car specs and lookup tables into Q12 chassis geometry, axle weight ratios, tire slip curves, and aero constants. */
void car_build_physics_params(CarParam *p, CarSpec *s, int mode, int update_speed_limit, int physics_mode)
{
    int i;
    int front_grip;
    int rear_grip;
    int w;
    int u;
    int area;
    int v;
    int sprung;
    int ratio;

    car_set_physics_mode((CarCfg *)p, physics_mode);

    if (mode != 4) {
        p->front_len = (s->front_len_mm << 12) / 1000;
        p->rear_len = (s->rear_len_mm << 12) / 1000;
        p->wheelbase = (s->wheelbase_mm << 12) / 1000;
        p->rear_axle_arm = (p->wheelbase * s->front_weight_pct) / 100;
        p->front_axle_arm = p->wheelbase - p->rear_axle_arm;
        p->front_weight_ratio = (s->front_weight_pct << 12) / 100;
        p->rear_weight_ratio = 4096 - p->front_weight_ratio;
        p->axle_midpoint_offset = (p->rear_axle_arm - p->front_axle_arm) / 2;
        p->front_len -= p->axle_midpoint_offset;
        p->rear_len += p->axle_midpoint_offset;
        p->width = (s->width_mm << 12) / 1000;
        p->half_track_f = (s->front_track_mm << 12) / 2000;
        p->half_track_r = (s->rear_track_mm << 12) / 2000;
        p->mean_track = p->half_track_f + p->half_track_r;
        p->height = (s->height_mm << 12) / 1000;
    } else {
        p->front_len = 40960;
        p->rear_len = 40960;
        p->wheelbase = 16384;
        p->rear_axle_arm = p->wheelbase / 2;
        p->front_axle_arm = p->wheelbase / 2;
        p->front_weight_ratio = 2048;
        p->rear_weight_ratio = 4096 - p->front_weight_ratio;
        p->width = 14745;
        p->half_track_f = 7372;
        p->half_track_r = 7372;
        p->mean_track = p->half_track_f + p->half_track_r;
        p->axle_midpoint_offset = 0;
        p->height = 8192;
    }

    engine_build_torque_curve(s, &p->eng, (void *)(long)update_speed_limit);
    car_build_transmission((TransmissionCarSpec *)s, &p->gear, &p->eng, update_speed_limit);

    s->front_slip_angle_x[0] = 0;
    s->front_slip_angle_grip[0] = 0;
    for (i = 0; i < s->front_slip_angle_count; i++) {
        p->front_slip_angle_curve.xs[i] = (s->front_slip_angle_x[i] << 10) / 255;
        p->front_slip_angle_curve.ys[i] = (s->front_slip_angle_grip[i] << 12) / 200;
    }
    p->front_slip_angle_curve.count = s->front_slip_angle_count;
    p->front_slip_angle_curve.extrap_lo = 0;
    p->front_slip_angle_curve.extrap_hi = 0;
    p->front_slip_angle_curve.x_ptr = p->front_slip_angle_curve.xs;
    p->front_slip_angle_curve.y_ptr = p->front_slip_angle_curve.ys;

    s->rear_slip_angle_x[0] = 0;
    s->rear_slip_angle_grip[0] = 0;
    for (i = 0; i < s->rear_slip_angle_count; i++) {
        p->rear_slip_angle_curve.xs[i] = (s->rear_slip_angle_x[i] << 10) / 255;
        p->rear_slip_angle_curve.ys[i] = (s->rear_slip_angle_grip[i] << 12) / 200;
    }
    p->rear_slip_angle_curve.count = s->rear_slip_angle_count;
    p->rear_slip_angle_curve.extrap_lo = 0;
    p->rear_slip_angle_curve.extrap_hi = 0;
    p->rear_slip_angle_curve.x_ptr = p->rear_slip_angle_curve.xs;
    p->rear_slip_angle_curve.y_ptr = p->rear_slip_angle_curve.ys;

    p->peak_slip_angle = car_find_peak_slip_angle((CarCfg *)p);
    if (p->peak_slip_angle > 341) {
        p->peak_slip_angle = 341;
    }

    car_build_tire_curves(
        s->front_drive_slip_x, s->front_drive_grip_y, s->front_drive_slip_z, s->front_drive_slip_w, s->front_drive_slip_count,
        s->front_brake_slip_x, s->front_brake_grip_y, s->front_brake_slip_z, s->front_brake_slip_w, s->front_brake_slip_count,
        &p->front_long_slip_curve.hdr, &p->front_lat_z_curve.hdr, &p->front_lat_w_curve.hdr,
        p->front_long_slip_curve.xs, p->front_long_slip_curve.ys, p->front_lat_z_curve.ys,
        p->front_lat_w_curve.ys, &p->front_long_slip_curve.drive_peak_slip, &p->front_long_slip_curve.brake_peak_slip
    );
    car_build_tire_curves(
        s->rear_drive_slip_x, s->rear_drive_grip_y, s->rear_drive_slip_z, s->rear_drive_slip_w, s->rear_drive_slip_count,
        s->rear_brake_slip_x, s->rear_brake_grip_y, s->rear_brake_slip_z, s->rear_brake_slip_w, s->rear_brake_slip_count,
        &p->rear_long_slip_curve.hdr, &p->rear_lat_z_curve.hdr, &p->rear_lat_w_curve.hdr,
        p->rear_long_slip_curve.xs, p->rear_long_slip_curve.ys, p->rear_lat_z_curve.ys,
        p->rear_lat_w_curve.ys, &p->rear_long_slip_curve.drive_peak_slip, &p->rear_long_slip_curve.brake_peak_slip
    );

    s->front_lateral_speed[0] = 0;
    s->front_lateral_force[0] = 0;
    for (i = 0; i < s->front_lateral_count; i++) {
        int spd = (s->front_lateral_speed[i] * 1138) / 8;
        if (spd > 32767) {
            spd = 32767;
        }
        p->front_lateral_force_curve.xs[i] = spd;
        p->front_lateral_force_curve.ys[i] = ((s->front_lateral_grip * s->front_lateral_force[i]) << 12) / 76500;
    }
    p->front_lateral_force_curve.count = s->front_lateral_count;
    p->front_lateral_force_curve.extrap_lo = 0;
    p->front_lateral_force_curve.extrap_hi = 0;
    p->front_lateral_force_curve.x_ptr = p->front_lateral_force_curve.xs;
    p->front_lateral_force_curve.y_ptr = p->front_lateral_force_curve.ys;

    s->rear_lateral_speed[0] = 0;
    s->rear_lateral_force[0] = 0;
    for (i = 0; i < s->rear_lateral_count; i++) {
        int spd = (s->rear_lateral_speed[i] * 1138) / 8;
        if (spd > 32767) {
            spd = 32767;
        }
        p->rear_lateral_force_curve.xs[i] = spd;
        p->rear_lateral_force_curve.ys[i] = ((s->rear_lateral_grip * s->rear_lateral_force[i]) << 12) / 76500;
    }
    p->rear_lateral_force_curve.count = s->rear_lateral_count;
    p->rear_lateral_force_curve.extrap_lo = 0;
    p->rear_lateral_force_curve.extrap_hi = 0;
    p->rear_lateral_force_curve.x_ptr = p->rear_lateral_force_curve.xs;
    p->rear_lateral_force_curve.y_ptr = p->rear_lateral_force_curve.ys;

    front_grip = s->tire_grip_f;
    rear_grip = s->tire_grip_r;
    front_grip = percent_to_fixed(front_grip);
    rear_grip = percent_to_fixed(rear_grip);

    if (s->tire_grip_f < 175) {
        w = s->tire_grip_f - 175;
        w = percent_to_fixed(w);
    } else {
        w = s->tire_grip_f - 175;
        w = fiftieths_to_fixed(w);
    }
    w += 4096;
    if (w < 512) {
        w = 512;
    }
    p->front_tire_roll_heat = (w * 8) / 100;
    p->front_tire_slip_heat = (w * 35) / 100;

    if (s->tire_grip_r < 175) {
        w = s->tire_grip_r - 175;
        w = percent_to_fixed(w);
    } else {
        w = s->tire_grip_r - 175;
        w = fiftieths_to_fixed(w);
    }
    w += 4096;
    if (w < 512) {
        w = 512;
    }
    p->rear_tire_roll_heat = (w * 8) / 100;
    p->rear_tire_slip_heat = (w * 35) / 100;

    {
        int m1 = s->tire_grip_mult_f;
        int m2 = s->tire_grip_mult_r;
        if (m1 == 0) m1 = 100;
        if (m2 == 0) m2 = 100;
        front_grip = (front_grip * m1) / 100;
        rear_grip = (rear_grip * m2) / 100;
    }
    if (mode == 2) {
        front_grip = (front_grip * g_gtmain_front_tire_grip_mult[s->drivetrain]) / 100;
        rear_grip = (rear_grip * g_gtmain_rear_tire_grip_mult[s->drivetrain]) / 100;
    }

    u = (front_grip + rear_grip) / 2;
    p->peak_grip_accel = FMUL_I(u, 40141);
    u = s->front_lateral_grip + s->rear_lateral_grip;
    p->peak_lat_grip_accel = FMUL_I(per_six_hundred_to_fixed(u), 40141);

    s->front_load_x[0] = 0;
    for (i = 0; i < s->front_load_count; i++) {
        int x = s->front_load_x[i];
        int y;
        x = (x * 1605640) / 4096;
        p->front_load_grip_curve.xs[i] = x;
        y = FMUL_I(front_grip, x);
        p->front_load_grip_curve.ys[i] = FMUL_I((s->front_load_grip[i] << 12) / 200, y);
    }
    p->front_load_grip_curve.count = s->front_load_count;
    p->front_load_grip_curve.extrap_lo = 0;
    p->front_load_grip_curve.extrap_hi = 0;
    p->front_load_grip_curve.x_ptr = p->front_load_grip_curve.xs;
    p->front_load_grip_curve.y_ptr = p->front_load_grip_curve.ys;

    s->rear_load_x[0] = 0;
    for (i = 0; i < s->rear_load_count; i++) {
        int x = s->rear_load_x[i];
        int y;
        x = (x * 1605640) / 4096;
        p->rear_load_grip_curve.xs[i] = x;
        y = FMUL_I(rear_grip, x);
        p->rear_load_grip_curve.ys[i] = FMUL_I((s->rear_load_grip[i] << 12) / 200, y);
    }
    p->rear_load_grip_curve.count = s->rear_load_count;
    p->rear_load_grip_curve.extrap_lo = 0;
    p->rear_load_grip_curve.extrap_hi = 0;
    p->rear_load_grip_curve.x_ptr = p->rear_load_grip_curve.xs;
    p->rear_load_grip_curve.y_ptr = p->rear_load_grip_curve.ys;

    s->front_camber_x[0] = 0;
    for (i = 0; i < s->front_camber_count; i++) {
        p->front_camber_grip_curve.xs[i] = (s->front_camber_x[i] * 227) / 255;
        p->front_camber_grip_curve.ys[i] = (s->front_camber_grip[i] << 12) / 200;
    }
    p->front_camber_grip_curve.count = s->front_camber_count;
    p->front_camber_grip_curve.extrap_lo = 0;
    p->front_camber_grip_curve.extrap_hi = 0;
    p->front_camber_grip_curve.x_ptr = p->front_camber_grip_curve.xs;
    p->front_camber_grip_curve.y_ptr = p->front_camber_grip_curve.ys;

    s->rear_camber_x[0] = 0;
    for (i = 0; i < s->rear_camber_count; i++) {
        p->rear_camber_grip_curve.xs[i] = (s->rear_camber_x[i] * 227) / 255;
        p->rear_camber_grip_curve.ys[i] = (s->rear_camber_grip[i] << 12) / 200;
    }
    p->rear_camber_grip_curve.count = s->rear_camber_count;
    p->rear_camber_grip_curve.extrap_lo = 0;
    p->rear_camber_grip_curve.extrap_hi = 0;
    p->rear_camber_grip_curve.x_ptr = p->rear_camber_grip_curve.xs;
    p->rear_camber_grip_curve.y_ptr = p->rear_camber_grip_curve.ys;

    area = FMUL(p->width, p->height);
    p->drag_k = FMUL_I(area, FMUL_I_INNER(g_gtmain_air_density_q12 / 2, (s->drag_coefficient << 12) / 100));
    p->downforce_k_f = FMUL_I(area, FMUL_I_INNER(g_gtmain_air_density_q12 / 2, (s->downforce_f << 12) / 100));
    p->downforce_k_r = FMUL_I(area, FMUL_I_INNER(g_gtmain_air_density_q12 / 2, (s->downforce_r << 12) / 100));
    p->drag_k += (p->downforce_k_r + p->downforce_k_f) / 10;

    p->front_brake_torque = (s->front_brake_torque * 1605640) / 4096;
    p->rear_brake_torque = (s->rear_brake_torque * 1605640) / 4096;
    p->handbrake_torque = (s->handbrake_torque * 1605640) / 4096;

    v = s->brake_f;
    if (v == 0) {
        v = 70;
    } else {
        v = 160 - v;
    }
    p->front_abs_gain = (v << 12) / 10;

    v = s->brake_r;
    if (v == 0) {
        v = 70;
    } else {
        v = 160 - v;
    }
    p->rear_abs_gain = (v << 12) / 10;

    p->steer_angle = (s->steer_angle_deg << 12) / 360;
    p->steer_rate_limit = (s->steer_limit_deg << 12) / 360;
    p->steer_rate = (s->steer_rate * 40960) / 360;

    for (i = 0; i < s->steer_curve_count; i++) {
        p->steer_curve.xs[i] = s->steer_curve_x[i] << 7;
        p->steer_curve.ys[i] = (s->steer_curve_y[i] << 12) / 1800;
    }
    p->steer_curve.count = s->steer_curve_count;
    p->steer_curve.extrap_lo = 0;
    p->steer_curve.extrap_hi = 0;
    p->steer_curve.x_ptr = p->steer_curve.xs;
    p->steer_curve.y_ptr = p->steer_curve.ys;

    p->camber_f = -((s->camber_f << 12) / 360) / 10;
    p->camber_r = -((s->camber_r << 12) / 360) / 10;

    p->inv_yaw_inertia = ((long long)652 << 12) / (s->yaw_inertia * 400);
    p->pitch_lever_inv_inertia_f = ((long long)p->front_axle_arm << 12) / (s->pitch_inertia * 400);
    p->pitch_lever_inv_inertia_r = ((long long)p->rear_axle_arm << 12) / (s->pitch_inertia * 400);
    p->roll_lever_inv_inertia_f = ((long long)p->half_track_f << 12) / (s->roll_inertia * 400);
    p->roll_lever_inv_inertia_r = ((long long)p->half_track_r << 12) / (s->roll_inertia * 400);

    p->front.k_spring = FMUL_I(s->spring_f * 400, 40141);
    p->front.d_neg_speed1 = (s->damper_f_bump_speed1 << 12) / 100;
    p->front.d_pos_speed1 = (s->damper_f_rev_speed1 << 12) / 100;
    p->front.d_neg_speed2 = (s->damper_f_bump_speed2 << 12) / 100;
    p->front.d_pos_speed2 = (s->damper_f_rev_speed2 << 12) / 100;
    p->front.d_neg_force1 = (s->damper_f_f1_bump * 802820) / 4096;
    p->front.d_pos_force1 = (s->damper_f_f1_rev * 802820) / 4096;
    p->front.d_neg_force2 = (s->damper_f_f2_bump * 802820) / 4096;
    p->front.d_pos_force2 = (s->damper_f_f2_rev * 802820) / 4096;
    p->front.d_neg_slope1 = ((long long)p->front.d_neg_force1 << 12) / p->front.d_neg_speed1;
    p->front.d_pos_slope1 = ((long long)p->front.d_pos_force1 << 12) / p->front.d_pos_speed1;
    p->front.d_neg_force1 = FMUL_I(p->front.d_neg_slope1, p->front.d_neg_speed1);
    p->front.d_pos_force1 = FMUL_I(p->front.d_pos_slope1, p->front.d_pos_speed1);
    p->front.d_neg_slope2 = ((long long)(p->front.d_neg_force2 - p->front.d_neg_force1) << 12) / (p->front.d_neg_speed2 - p->front.d_neg_speed1);
    p->front.d_pos_slope2 = ((long long)(p->front.d_pos_force2 - p->front.d_pos_force1) << 12) / (p->front.d_pos_speed2 - p->front.d_pos_speed1);
    p->front.d_neg_force2 = p->front.d_neg_force1 + FMUL_I(p->front.d_neg_speed2 - p->front.d_neg_speed1, p->front.d_neg_slope2);
    p->front.d_pos_force2 = p->front.d_pos_force1 + FMUL_I(p->front.d_pos_speed2 - p->front.d_pos_speed1, p->front.d_pos_slope2);
    p->front.arb_k = (s->stabilizer_f * 1605640) / 4096;
    p->front.k_bump = (s->k_bump_f * 16056400) / 4096;
    p->front.unsprung_mass = s->unsprung_mass_f;
    p->front.preload = (s->unsprung_mass_f * 160564) / 16384;

    p->rear.k_spring = FMUL_I(s->spring_r * 400, 40141);
    p->rear.d_neg_speed1 = (s->damper_r_bump_speed1 << 12) / 100;
    p->rear.d_pos_speed1 = (s->damper_r_rev_speed1 << 12) / 100;
    p->rear.d_neg_speed2 = (s->damper_r_bump_speed2 << 12) / 100;
    p->rear.d_pos_speed2 = (s->damper_r_rev_speed2 << 12) / 100;
    p->rear.d_neg_force1 = (s->damper_r_f1_bump * 802820) / 4096;
    p->rear.d_pos_force1 = (s->damper_r_f1_rev * 802820) / 4096;
    p->rear.d_neg_force2 = (s->damper_r_f2_bump * 802820) / 4096;
    p->rear.d_pos_force2 = (s->damper_r_f2_rev * 802820) / 4096;
    p->rear.d_neg_slope1 = ((long long)p->rear.d_neg_force1 << 12) / p->rear.d_neg_speed1;
    p->rear.d_pos_slope1 = ((long long)p->rear.d_pos_force1 << 12) / p->rear.d_pos_speed1;
    p->rear.d_neg_force1 = FMUL_I(p->rear.d_neg_slope1, p->rear.d_neg_speed1);
    p->rear.d_pos_force1 = FMUL_I(p->rear.d_pos_slope1, p->rear.d_pos_speed1);
    p->rear.d_neg_slope2 = ((long long)(p->rear.d_neg_force2 - p->rear.d_neg_force1) << 12) / (p->rear.d_neg_speed2 - p->rear.d_neg_speed1);
    p->rear.d_pos_slope2 = ((long long)(p->rear.d_pos_force2 - p->rear.d_pos_force1) << 12) / (p->rear.d_pos_speed2 - p->rear.d_pos_speed1);
    p->rear.d_neg_force2 = p->rear.d_neg_force1 + FMUL_I(p->rear.d_neg_speed2 - p->rear.d_neg_speed1, p->rear.d_neg_slope2);
    p->rear.d_pos_force2 = p->rear.d_pos_force1 + FMUL_I(p->rear.d_pos_speed2 - p->rear.d_pos_speed1, p->rear.d_pos_slope2);
    p->rear.arb_k = (s->stabilizer_r * 1605640) / 4096;
    p->rear.k_bump = (s->k_bump_r * 16056400) / 4096;
    p->rear.unsprung_mass = s->unsprung_mass_r;
    p->rear.preload = (s->unsprung_mass_r * 160564) / 16384;

    p->ride_height_f = (s->ride_height_f << 12) / 1000;
    p->ride_height_r = (s->ride_height_r << 12) / 1000;
    p->ride_height = FMUL32(p->ride_height_f, p->front_weight_ratio) + FMUL32(p->ride_height_r, p->rear_weight_ratio);

    {
        short cg = ((s->cg_height * 5 - 150) << 12) / 1000;
        short sum;
        if (cg < 0) {
            cg = 0;
        }
        sum = cg + p->ride_height;
        p->cg_track_ratio = ((sum << 12) / p->mean_track) / 2;
        p->cg_wheelbase_ratio = ((sum << 12) / p->wheelbase) / 2;
    }

    p->mass = s->mass_4kg * 4;
    p->inv_mass = ((long long)0x1000000) / p->mass;
    p->total_weight = FMUL_I(p->mass, 40141);
    sprung = p->mass - (p->front.unsprung_mass + p->rear.unsprung_mass) * 2;
    p->inv_sprung = ((long long)0x1000000) / sprung;
    p->front_sprung_weight = FMUL(FMUL_I(sprung, 40141), p->front_weight_ratio);
    p->rear_sprung_weight = FMUL(FMUL_I(sprung, 40141), p->rear_weight_ratio);
    ratio = (sprung << 12) / p->mass;
    p->cg_track_ratio = (ratio * p->cg_track_ratio) / 4096;
    p->cg_wheelbase_ratio = (ratio * p->cg_wheelbase_ratio) / 4096;

    p->front.static_comp = -(((long long)(p->front_sprung_weight / 2) << 12) / p->front.k_spring);
    p->rear.static_comp = -(((long long)(p->rear_sprung_weight / 2) << 12) / p->rear.k_spring);
    if (p->front.k_bump != 0) {
        int k2 = p->front.k_bump;
        int k1 = p->front.k_spring;
        int c = -p->front_sprung_weight / 2;
        unsigned int disc = fixed_sqrt(FMUL_I(k1, k1) - FMUL_I(k2, c) * 4, 6);
        p->front.static_comp = -(((long long)(disc - k1) << 12) / (k2 * 2));
    }
    if (p->rear.k_bump != 0) {
        int k2 = p->rear.k_bump;
        int k1 = p->rear.k_spring;
        int c = -p->rear_sprung_weight / 2;
        unsigned int disc = fixed_sqrt(FMUL_I(k1, k1) - FMUL_I(k2, c) * 4, 6);
        p->rear.static_comp = -(((long long)(disc - k1) << 12) / (k2 * 2));
    }

    p->front.ride_offset = p->gear.tire_radius[0] - p->ride_height_f + p->front.static_comp;
    p->rear.ride_offset = p->gear.tire_radius[1] - p->ride_height_r + p->rear.static_comp;
    p->front.min_comp = p->front.ride_offset - p->gear.tire_radius[0];
    p->rear.min_comp = p->rear.ride_offset - p->gear.tire_radius[1];
    p->front.max_comp = ((long long)p->front.preload << 12) / p->front.k_spring;
    p->rear.max_comp = ((long long)p->rear.preload << 12) / p->rear.k_spring;

    car_init_speed_limit((CarCfg *)p, update_speed_limit);
}
#undef FMUL_I

/* Resets each wheel's tire temperature, grip and heat. */

void car_reset_tires(CarPhys *car)
{
    int i;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        w->spin_slip = 0;
        w->lat_slip = 0;
        if (g_gtmain_tire_temp_max != 0) {
            int v = g_gtmain_tire_temp_cold_min;
            w->temperature = v;
            if (v < 0) {
                w->temperature_index = -63;
            } else {
                w->temperature_index = 0;
            }
            w->grip = 4096 - g_gtmain_tire_cold_grip_loss_q12[0];
        } else {
            w->temperature = 0;
            w->temperature_index = 0;
            w->grip = 4096;
        }
        w->heat = 0;
    }
}

/* Clears each wheel's suspension and ground-contact state. */

void car_reset_wheels(CarPhys *car)
{
    int i;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        w->grounded = 1;
        w->smoke = 0;
        w->smoke_timer = 4096;
        w->skid_volume = 0;
        w->long_slip = 0;
        w->spin_angle = 0;
        w->ripple_amp = 0;
        w->slip = 0;
        w->lateral_slip_limit = 0;
        w->ripple_height = 0;
        w->comp_vel = 0;
        w->spring_f = 0;
        w->damper_f = 0;
    }
}

/* Places a car on the course: position, heading, ground contact and suspension at rest. */

enum {
    CAR_PLACE_STATE_PARKED = 4
};

void car_update_corners(CarPhys *car);
void car_copy_corners(CarPhys *car);
void car_update_body_pose(CarPhys *car);

int car_place(CarPhys *car, int sector, int x, int z, int sin, int cos)
{
    int pos[3];
    struct SurfaceQuery query;
    int h;
    int i;
    int flag;
    CarCfg *cfg;

    car->course_sector = sector;
    h = probe_course_surface(x, z, 0x64000, (unsigned int *)&car->course_sector);
    car->pos[0] = x;
    car->pos[1] = z;
    car->pos[2] = h + car->cfg.ride_height;
    car->pitch = 0;
    car->roll = 0;
    car->yaw = atan2_long(-sin, cos);

    pos[0] = x << 4;
    pos[1] = h << 4;
    pos[2] = z << 4;
    car->course_dist = course_distance(car->course_sector, pos);

    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
    cfg = &car->cfg;
    if (car->state == CAR_PLACE_STATE_PARKED) {
        oval_track_frame_set(car->pos, (unsigned short *)car->axis_x, (unsigned short *)car->axis_y);
    }
    update_wheel_offsets(car);

    flag = 0;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        query.pos[0] = (w->offset_x + car->pos[0]) << 4;
        query.pos[1] = (w->offset_z + car->pos[2]) << 4;
        query.pos[2] = (w->offset_y + car->pos[1]) << 4;
        query.sector = car->course_sector;
        query_course_surface(&query);
        if (query.height != 0x7fffffff) {
            w->ground_height = query.height >> 4;
            w->surface = query.surface.bytes[0];
            w->surface_detail = query.surface.bytes[1];
            flag += query.surface.bytes[2] & 2;
        } else {
            w->surface = 0;
            w->surface_detail = 0;
            w->ground_height = h + w->offset_z;
        }
    }

    if (flag != 0) {
        car->flags_3a |= 0x10;
    } else {
        car->flags_3a &= 0xef;
    }

    for (i = 0; i < 2; i++) {
        WheelPhys *w = &car->w[i];
        int v = cfg->front_sprung_weight / 2 + cfg->susp_f.preload;
        w->force_total = v;
        w->grip_load = v;
        w->effective_load = w->force_total;
        w->ride_offset = cfg->susp_f.ride_offset;
        w->comp = cfg->susp_f.static_comp;
    }
    for (i = 2; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        int v = cfg->rear_sprung_weight / 2 + cfg->susp_r.preload;
        w->force_total = v;
        w->grip_load = v;
        w->effective_load = w->force_total;
        w->ride_offset = cfg->susp_r.ride_offset;
        w->comp = cfg->susp_r.static_comp;
    }

    car->edge_side = 1;
    car_update_corners(car);
    car_copy_corners(car);
    car_update_body_pose(car);

    car->pitch = car->ground_pitch;
    car->roll = car->ground_roll;
    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
    update_wheel_offsets(car);
    return 0;
}

void car_reset_heading(CarPhys *car)
{
    unsigned short yaw;

    yaw = car->yaw;
    car->body_yaw_vel = 0;
    car->body_yaw_delta = 0;
    car->body_yaw = yaw;
}

enum {
    CAR_RESET_CLUTCH_ENGAGED = 0
};

/* Defined in car_physics_init.c; byte +2 is aliased as g_gtmain_ai_rubberband_mode. */
extern int g_gtmain_ai_handicap_global_scale;

#define TUNE_BYTE_AI_RUBBERBAND_MODE 2

void car_reset(CarPhys *car)
{
    CarCfg *cfg;
    int i;
    int inv_brake_decel;
    int brake_limit;
    int j;
    int k;

#if GT_LOCALE_WEST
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
    car->rear_resist_force = 0;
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
    /* cfg->inv_brake_decel is effective_mass / max_brake_force (Q12 inverse brake decel,
     * positive from car_init_speed_limit); brake_limit converts it to max decel. */
    inv_brake_decel = cfg->inv_brake_decel;
    car->vel[0] = 0;
    car->vel[1] = 0;
    car->vel[2] = 0;
    car->throttle_pedal = 0;
    car->throttle = 0;
    car->brake_pedal = 0;
    car->brake_front = 0;
    car->brake_rear = 0;
    car->pedal_levels = 0;
    car->pit_speed_limited = 0;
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
    car->full_throttle_torque = 0;
    car->engine_brake_torque = 0;
    car->rev_limiter_active = 0;
    car->unused_input_word = 0;
    car->speedometer = 0;
    car->gear = 1;
    car->rpm = 0;
    car->track_hit = 0;
    car->impact_timer = 0;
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
    car->lon_accel = 0;
    car->lat_accel = 0;
    car->axle_side_speed[0] = 0;
    car->axle_side_speed[1] = 0;
    car->collision_lon_force = 0;
    car->collision_lat_force = 0;
    car->lon_force_total = 0;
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
