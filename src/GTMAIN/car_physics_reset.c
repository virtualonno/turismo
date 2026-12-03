#include "car_physics.h"
#include "gt_phys_math.h"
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

#define FMUL_I(a, b) ({ long long _p = (long long)(int)(a) * (int)(b); if (_p < 0) _p += 4095; (int)(_p >> 12); })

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
    short f00a;
    short f00c;
    short f00e;
    short f010;
    short f012;
    short f014;
    short f016;
    short f018;
    short f01a;
    short f01c;
    short f01e;
    short f020;
    short f022;
    short f024;
    short f026;
    int mass;
    int inv_mass;
    int inv_sprung;
    short f034;
    short f036;
    CarPhysSteerCurve steer_curve;
    short peak_slip_angle;
    short f05e;
    int f060;
    int f064;
    int f068;
    int f06c;
    int f070;
    unsigned char eng[176];
    SuspSpec front;
    SuspSpec rear;
    unsigned char pad1bc[4];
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
    int f418;
    short f41c;
    short f41e;
    unsigned char gear[100];
    short front_tire_radius;
    short rear_tire_radius;
    unsigned char before_brake_padding[56];
    int front_brake_torque;
    int rear_brake_torque;
    int handbrake_torque;
    int f4cc;
    int front_abs_gain;
    int rear_abs_gain;
    int total_weight;
    int f4dc;
    int rear_sprung_weight;
    int drag_k;
    int downforce_k_f;
    int downforce_k_r;
    short front_tire_roll_heat;
    short rear_tire_roll_heat;
    short front_tire_slip_heat;
    short rear_tire_slip_heat;
} CarParam;

typedef struct CarPhysicsSpec {
    unsigned char lead_header_padding[8];
    short f008;
    short f00a;
    short f00c;
    short f00e;
    short f010;
    unsigned char f012;
    unsigned char before_chassis_dims_padding;
    short f014;
    short f016;
    unsigned char before_abs_params_gap[22];
    unsigned char f02e;
    unsigned char f02f;
    unsigned char before_steer_curve_gap[20];
    unsigned char f044;
    unsigned char f045[6];
    unsigned char f04b[6];
    unsigned char after_steer_curve_gap[6];
    unsigned char f057;
    unsigned char f058;
    unsigned char f059;
    short f05a;
    unsigned char f05c;
    unsigned char pad5d;
    unsigned char f05e;
    unsigned char f05f;
    unsigned char f060;
    unsigned char f061;
    unsigned char f062;
    unsigned char f063;
    unsigned char before_camber_params_gap[8];
    unsigned char f06c;
    unsigned char f06d;
    unsigned char f06e;
    unsigned char f06f;
    unsigned char f070;
    unsigned char f071;
    unsigned char f072;
    unsigned char f073;
    unsigned char f074;
    unsigned char f075;
    unsigned char f076;
    unsigned char f077;
    unsigned char f078;
    unsigned char f079;
    unsigned char f07a;
    unsigned char f07b;
    unsigned char f07c;
    unsigned char f07d;
    unsigned char f07e;
    unsigned char f07f;
    unsigned char f080;
    unsigned char f081;
    unsigned char f082;
    unsigned char f083;
    unsigned char f084;
    unsigned char f085;
    unsigned char f086;
    unsigned char f087;
    unsigned char f088;
    unsigned char f089;
    unsigned char f08a;
    unsigned char pad8b;
    unsigned char f08c;
    unsigned char f08d;
    unsigned char f08e;
    unsigned char f08f[8];
    unsigned char f097[8];
    unsigned char f09f;
    unsigned char rear_slip_angle_x[8];
    unsigned char rear_slip_angle_grip[8];
    unsigned char front_drive_slip_count;
    unsigned char front_drive_slip_x[6];
    unsigned char front_drive_grip_y[6];
    unsigned char f0bd[6];
    unsigned char front_brake_slip_count;
    unsigned char front_brake_slip_x[6];
    unsigned char f0ca[6];
    unsigned char front_brake_slip_z[6];
    unsigned char rear_drive_slip_count;
    unsigned char rear_drive_slip_x[6];
    unsigned char f0dd[6];
    unsigned char rear_drive_slip_z[6];
    unsigned char rear_brake_slip_count;
    unsigned char f0ea[6];
    unsigned char rear_brake_grip_y[6];
    unsigned char rear_brake_slip_z[6];
    unsigned char f0fc;
    unsigned char f0fd[6];
    unsigned char f103[6];
    unsigned char f109;
    unsigned char f10a[6];
    unsigned char f110[6];
    unsigned char f116;
    unsigned char f117;
    unsigned char f118;
    unsigned char before_load_curve_padding;
    unsigned char f11a;
    unsigned char f11b[4];
    unsigned char f11f[4];
    unsigned char f123;
    unsigned char f124[4];
    unsigned char f128[4];
    unsigned char f12c;
    unsigned char f12d[4];
    unsigned char f131[4];
    unsigned char f135;
    unsigned char f136[4];
    unsigned char f13a[4];
    unsigned char pad13e[32];
    unsigned char f15e[6];
    unsigned char f164[6];
    unsigned char f16a[6];
    unsigned char f170[6];
    unsigned char before_grip_mult_gap[8];
    unsigned char f17e;
    unsigned char f17f;
} CarPhysicsSpec;

extern unsigned char g_gtmain_front_tire_grip_mult[];
static unsigned char g_gtmain_rear_tire_grip_mult[12] = { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100 };

/* Boost and tuning bytes share this record; some readers address a field directly. */
unsigned char g_gtmain_boost_and_tire_tune_bytes[16] = {
    100, 0, 0, 10, 10, 5, 10, 50, 10,
    0, 0, 100, 0, 0, 0, 0
};
asm("\t.globl g_gtmain_ai_rubberband_mode\ng_gtmain_ai_rubberband_mode = g_gtmain_boost_and_tire_tune_bytes + 2\n"
    "\t.globl g_gtmain_tire_temp_tune_bytes\ng_gtmain_tire_temp_tune_bytes = g_gtmain_boost_and_tire_tune_bytes + 9\n");

extern int g_gtmain_air_density_q12;
struct CarSpec;
struct EnginePhys;
struct TransmissionCarSpec;
struct Transmission;
struct EngineCurve;
void engine_build_torque_curve(struct CarSpec *, struct EnginePhys *, void *);
void car_build_transmission(struct TransmissionCarSpec *, struct Transmission *, struct EngineCurve *, int);
int car_find_peak_slip_angle(CarCfg *cfg);
void car_build_tire_curves(unsigned char *x0, unsigned char *y0, unsigned char *z0, unsigned char *w0, int n, unsigned char *x1, unsigned char *y1, unsigned char *z1, unsigned char *w1, int m, CurveSamples *y, CurveSamples *z, CurveSamples *w, short *axis, short *ys, short *zs, short *ws, short *peak0, short *peak1);
int fixed_sqrt(unsigned int value, int fraction);
void car_init_speed_limit(CarCfg *cfg, int update);

static inline int percent_to_fixed(int x) { return (x << 12) / 100; }
static inline int fiftieths_to_fixed(int x) { return (x << 12) / 50; }
static inline int per_six_hundred_to_fixed(int x) { return (x << 12) / 600; }

void car_build_physics_params(CarParam *p, CarPhysicsSpec *s, int mode, int update_speed_limit, int physics_mode)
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
        p->front_len = (s->f008 << 12) / 1000;
        p->rear_len = (s->f00a << 12) / 1000;
        p->f010 = (s->f010 << 12) / 1000;
        p->f00e = (p->f010 * s->f012) / 100;
        p->f00c = p->f010 - p->f00e;
        p->f016 = (s->f012 << 12) / 100;
        p->f014 = 4096 - p->f016;
        p->f418 = (p->f00e - p->f00c) / 2;
        p->front_len -= p->f418;
        p->rear_len += p->f418;
        p->width = (s->f00c << 12) / 1000;
        p->f018 = (s->f014 << 12) / 2000;
        p->f01a = (s->f016 << 12) / 2000;
        p->f012 = p->f018 + p->f01a;
        p->f00a = (s->f00e << 12) / 1000;
    } else {
        p->front_len = 40960;
        p->rear_len = 40960;
        p->f010 = 16384;
        p->f00e = p->f010 / 2;
        p->f00c = p->f010 / 2;
        p->f016 = 2048;
        p->f014 = 4096 - p->f016;
        p->width = 14745;
        p->f018 = 7372;
        p->f01a = 7372;
        p->f012 = p->f018 + p->f01a;
        p->f418 = 0;
        p->f00a = 8192;
    }

    engine_build_torque_curve(s, p->eng, (void *)update_speed_limit);
    car_build_transmission(s, p->gear, p->eng, update_speed_limit);

    s->f08f[0] = 0;
    s->f097[0] = 0;
    for (i = 0; i < s->f08e; i++) {
        p->front_slip_angle_curve.xs[i] = (s->f08f[i] << 10) / 255;
        p->front_slip_angle_curve.ys[i] = (s->f097[i] << 12) / 200;
    }
    p->front_slip_angle_curve.count = s->f08e;
    p->front_slip_angle_curve.extrap_lo = 0;
    p->front_slip_angle_curve.extrap_hi = 0;
    p->front_slip_angle_curve.x_ptr = p->front_slip_angle_curve.xs;
    p->front_slip_angle_curve.y_ptr = p->front_slip_angle_curve.ys;

    s->rear_slip_angle_x[0] = 0;
    s->rear_slip_angle_grip[0] = 0;
    for (i = 0; i < s->f09f; i++) {
        p->rear_slip_angle_curve.xs[i] = (s->rear_slip_angle_x[i] << 10) / 255;
        p->rear_slip_angle_curve.ys[i] = (s->rear_slip_angle_grip[i] << 12) / 200;
    }
    p->rear_slip_angle_curve.count = s->f09f;
    p->rear_slip_angle_curve.extrap_lo = 0;
    p->rear_slip_angle_curve.extrap_hi = 0;
    p->rear_slip_angle_curve.x_ptr = p->rear_slip_angle_curve.xs;
    p->rear_slip_angle_curve.y_ptr = p->rear_slip_angle_curve.ys;

    p->peak_slip_angle = car_find_peak_slip_angle((CarCfg *)p);
    if (p->peak_slip_angle > 341) {
        p->peak_slip_angle = 341;
    }

    car_build_tire_curves(
        s->front_drive_slip_x, s->front_drive_grip_y, s->f0bd, s->f15e, s->front_drive_slip_count,
        s->front_brake_slip_x, s->f0ca, s->front_brake_slip_z, s->f164, s->front_brake_slip_count,
        &p->front_long_slip_curve.hdr, &p->front_lat_z_curve.hdr, &p->front_lat_w_curve.hdr,
        p->front_long_slip_curve.xs, p->front_long_slip_curve.ys, p->front_lat_z_curve.ys,
        p->front_lat_w_curve.ys, &p->front_long_slip_curve.drive_peak_slip, &p->front_long_slip_curve.brake_peak_slip
    );
    car_build_tire_curves(
        s->rear_drive_slip_x, s->f0dd, s->rear_drive_slip_z, s->f16a, s->rear_drive_slip_count,
        s->f0ea, s->rear_brake_grip_y, s->rear_brake_slip_z, s->f170, s->rear_brake_slip_count,
        &p->rear_long_slip_curve.hdr, &p->rear_lat_z_curve.hdr, &p->rear_lat_w_curve.hdr,
        p->rear_long_slip_curve.xs, p->rear_long_slip_curve.ys, p->rear_lat_z_curve.ys,
        p->rear_lat_w_curve.ys, &p->rear_long_slip_curve.drive_peak_slip, &p->rear_long_slip_curve.brake_peak_slip
    );

    s->f0fd[0] = 0;
    s->f103[0] = 0;
    for (i = 0; i < s->f0fc; i++) {
        int spd = (s->f0fd[i] * 1138) / 8;
        if (spd > 32767) {
            spd = 32767;
        }
        p->front_lateral_force_curve.xs[i] = spd;
        p->front_lateral_force_curve.ys[i] = ((s->f08c * s->f103[i]) << 12) / 76500;
    }
    p->front_lateral_force_curve.count = s->f0fc;
    p->front_lateral_force_curve.extrap_lo = 0;
    p->front_lateral_force_curve.extrap_hi = 0;
    p->front_lateral_force_curve.x_ptr = p->front_lateral_force_curve.xs;
    p->front_lateral_force_curve.y_ptr = p->front_lateral_force_curve.ys;

    s->f10a[0] = 0;
    s->f110[0] = 0;
    for (i = 0; i < s->f109; i++) {
        int spd = (s->f10a[i] * 1138) / 8;
        if (spd > 32767) {
            spd = 32767;
        }
        p->rear_lateral_force_curve.xs[i] = spd;
        p->rear_lateral_force_curve.ys[i] = ((s->f08d * s->f110[i]) << 12) / 76500;
    }
    p->rear_lateral_force_curve.count = s->f109;
    p->rear_lateral_force_curve.extrap_lo = 0;
    p->rear_lateral_force_curve.extrap_hi = 0;
    p->rear_lateral_force_curve.x_ptr = p->rear_lateral_force_curve.xs;
    p->rear_lateral_force_curve.y_ptr = p->rear_lateral_force_curve.ys;

    front_grip = s->f086;
    rear_grip = s->f087;
    front_grip = percent_to_fixed(front_grip);
    rear_grip = percent_to_fixed(rear_grip);

    if (s->f086 < 175) {
        w = s->f086 - 175;
        w = percent_to_fixed(w);
    } else {
        w = s->f086 - 175;
        w = fiftieths_to_fixed(w);
    }
    w += 4096;
    if (w < 512) {
        w = 512;
    }
    p->front_tire_roll_heat = (w * 8) / 100;
    p->front_tire_slip_heat = (w * 35) / 100;

    if (s->f087 < 175) {
        w = s->f087 - 175;
        w = percent_to_fixed(w);
    } else {
        w = s->f087 - 175;
        w = fiftieths_to_fixed(w);
    }
    w += 4096;
    if (w < 512) {
        w = 512;
    }
    p->rear_tire_roll_heat = (w * 8) / 100;
    p->rear_tire_slip_heat = (w * 35) / 100;

    {
        int m1 = s->f17e;
        int m2 = s->f17f;
        if (m1 == 0) m1 = 100;
        if (m2 == 0) m2 = 100;
        front_grip = (front_grip * m1) / 100;
        rear_grip = (rear_grip * m2) / 100;
    }
    if (mode == 2) {
        front_grip = (front_grip * g_gtmain_front_tire_grip_mult[s->f08a]) / 100;
        rear_grip = (rear_grip * g_gtmain_rear_tire_grip_mult[s->f08a]) / 100;
    }

    u = (front_grip + rear_grip) / 2;
    p->peak_grip_accel = FMUL_I(u, 40141);
    u = s->f08c + s->f08d;
    p->peak_lat_grip_accel = FMUL_I(per_six_hundred_to_fixed(u), 40141);

    s->f11b[0] = 0;
    for (i = 0; i < s->f11a; i++) {
        int x = s->f11b[i];
        int y;
        x = (x * 1605640) / 4096;
        p->front_load_grip_curve.xs[i] = x;
        y = FMUL_I(front_grip, x);
        p->front_load_grip_curve.ys[i] = FMUL_I((s->f11f[i] << 12) / 200, y);
    }
    p->front_load_grip_curve.count = s->f11a;
    p->front_load_grip_curve.extrap_lo = 0;
    p->front_load_grip_curve.extrap_hi = 0;
    p->front_load_grip_curve.x_ptr = p->front_load_grip_curve.xs;
    p->front_load_grip_curve.y_ptr = p->front_load_grip_curve.ys;

    s->f124[0] = 0;
    for (i = 0; i < s->f123; i++) {
        int x = s->f124[i];
        int y;
        x = (x * 1605640) / 4096;
        p->rear_load_grip_curve.xs[i] = x;
        y = FMUL_I(rear_grip, x);
        p->rear_load_grip_curve.ys[i] = FMUL_I((s->f128[i] << 12) / 200, y);
    }
    p->rear_load_grip_curve.count = s->f123;
    p->rear_load_grip_curve.extrap_lo = 0;
    p->rear_load_grip_curve.extrap_hi = 0;
    p->rear_load_grip_curve.x_ptr = p->rear_load_grip_curve.xs;
    p->rear_load_grip_curve.y_ptr = p->rear_load_grip_curve.ys;

    s->f12d[0] = 0;
    for (i = 0; i < s->f12c; i++) {
        p->front_camber_grip_curve.xs[i] = (s->f12d[i] * 227) / 255;
        p->front_camber_grip_curve.ys[i] = (s->f131[i] << 12) / 200;
    }
    p->front_camber_grip_curve.count = s->f12c;
    p->front_camber_grip_curve.extrap_lo = 0;
    p->front_camber_grip_curve.extrap_hi = 0;
    p->front_camber_grip_curve.x_ptr = p->front_camber_grip_curve.xs;
    p->front_camber_grip_curve.y_ptr = p->front_camber_grip_curve.ys;

    s->f136[0] = 0;
    for (i = 0; i < s->f135; i++) {
        p->rear_camber_grip_curve.xs[i] = (s->f136[i] * 227) / 255;
        p->rear_camber_grip_curve.ys[i] = (s->f13a[i] << 12) / 200;
    }
    p->rear_camber_grip_curve.count = s->f135;
    p->rear_camber_grip_curve.extrap_lo = 0;
    p->rear_camber_grip_curve.extrap_hi = 0;
    p->rear_camber_grip_curve.x_ptr = p->rear_camber_grip_curve.xs;
    p->rear_camber_grip_curve.y_ptr = p->rear_camber_grip_curve.ys;

    area = FMUL(p->width, p->f00a);
    p->drag_k = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (s->f062 << 12) / 100));
    p->downforce_k_f = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (s->f088 << 12) / 100));
    p->downforce_k_r = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (s->f089 << 12) / 100));
    p->drag_k += (p->downforce_k_r + p->downforce_k_f) / 10;

    p->front_brake_torque = (s->f060 * 1605640) / 4096;
    p->rear_brake_torque = (s->f061 * 1605640) / 4096;
    p->handbrake_torque = (s->f063 * 1605640) / 4096;

    v = s->f02e;
    if (v == 0) {
        v = 70;
    } else {
        v = 160 - v;
    }
    p->front_abs_gain = (v << 12) / 10;

    v = s->f02f;
    if (v == 0) {
        v = 70;
    } else {
        v = 160 - v;
    }
    p->rear_abs_gain = (v << 12) / 10;

    p->f034 = (s->f05e << 12) / 360;
    p->f036 = (s->f05f << 12) / 360;
    p->f05e = (s->f118 * 40960) / 360;

    for (i = 0; i < s->f044; i++) {
        p->steer_curve.xs[i] = s->f045[i] << 7;
        p->steer_curve.ys[i] = (s->f04b[i] << 12) / 1800;
    }
    p->steer_curve.count = s->f044;
    p->steer_curve.extrap_lo = 0;
    p->steer_curve.extrap_hi = 0;
    p->steer_curve.x_ptr = p->steer_curve.xs;
    p->steer_curve.y_ptr = p->steer_curve.ys;

    p->f41c = -((s->f06c << 12) / 360) / 10;
    p->f41e = -((s->f06d << 12) / 360) / 10;

    p->f060 = ((long long)652 << 12) / (s->f057 * 400);
    p->f064 = ((long long)p->f00c << 12) / (s->f058 * 400);
    p->f068 = ((long long)p->f00e << 12) / (s->f058 * 400);
    p->f06c = ((long long)p->f018 << 12) / (s->f059 * 400);
    p->f070 = ((long long)p->f01a << 12) / (s->f059 * 400);

    p->front.k_spring = FMUL_I(s->f06e * 400, 40141);
    p->front.d_neg_speed1 = (s->f072 << 12) / 100;
    p->front.d_pos_speed1 = (s->f076 << 12) / 100;
    p->front.d_neg_speed2 = (s->f074 << 12) / 100;
    p->front.d_pos_speed2 = (s->f078 << 12) / 100;
    p->front.d_neg_force1 = (s->f073 * 802820) / 4096;
    p->front.d_pos_force1 = (s->f077 * 802820) / 4096;
    p->front.d_neg_force2 = (s->f075 * 802820) / 4096;
    p->front.d_pos_force2 = (s->f079 * 802820) / 4096;
    p->front.d_neg_slope1 = ((long long)p->front.d_neg_force1 << 12) / p->front.d_neg_speed1;
    p->front.d_pos_slope1 = ((long long)p->front.d_pos_force1 << 12) / p->front.d_pos_speed1;
    p->front.d_neg_force1 = FMUL_I(p->front.d_neg_slope1, p->front.d_neg_speed1);
    p->front.d_pos_force1 = FMUL_I(p->front.d_pos_slope1, p->front.d_pos_speed1);
    p->front.d_neg_slope2 = ((long long)(p->front.d_neg_force2 - p->front.d_neg_force1) << 12) / (p->front.d_neg_speed2 - p->front.d_neg_speed1);
    p->front.d_pos_slope2 = ((long long)(p->front.d_pos_force2 - p->front.d_pos_force1) << 12) / (p->front.d_pos_speed2 - p->front.d_pos_speed1);
    p->front.d_neg_force2 = p->front.d_neg_force1 + FMUL_I(p->front.d_neg_speed2 - p->front.d_neg_speed1, p->front.d_neg_slope2);
    p->front.d_pos_force2 = p->front.d_pos_force1 + FMUL_I(p->front.d_pos_speed2 - p->front.d_pos_speed1, p->front.d_pos_slope2);
    p->front.arb_k = (s->f06f * 1605640) / 4096;
    p->front.k_bump = (s->f070 * 16056400) / 4096;
    p->front.unsprung_mass = s->f071;
    p->front.preload = (s->f071 * 160564) / 16384;

    p->rear.k_spring = FMUL_I(s->f07a * 400, 40141);
    p->rear.d_neg_speed1 = (s->f07e << 12) / 100;
    p->rear.d_pos_speed1 = (s->f082 << 12) / 100;
    p->rear.d_neg_speed2 = (s->f080 << 12) / 100;
    p->rear.d_pos_speed2 = (s->f084 << 12) / 100;
    p->rear.d_neg_force1 = (s->f07f * 802820) / 4096;
    p->rear.d_pos_force1 = (s->f083 * 802820) / 4096;
    p->rear.d_neg_force2 = (s->f081 * 802820) / 4096;
    p->rear.d_pos_force2 = (s->f085 * 802820) / 4096;
    p->rear.d_neg_slope1 = ((long long)p->rear.d_neg_force1 << 12) / p->rear.d_neg_speed1;
    p->rear.d_pos_slope1 = ((long long)p->rear.d_pos_force1 << 12) / p->rear.d_pos_speed1;
    p->rear.d_neg_force1 = FMUL_I(p->rear.d_neg_slope1, p->rear.d_neg_speed1);
    p->rear.d_pos_force1 = FMUL_I(p->rear.d_pos_slope1, p->rear.d_pos_speed1);
    p->rear.d_neg_slope2 = ((long long)(p->rear.d_neg_force2 - p->rear.d_neg_force1) << 12) / (p->rear.d_neg_speed2 - p->rear.d_neg_speed1);
    p->rear.d_pos_slope2 = ((long long)(p->rear.d_pos_force2 - p->rear.d_pos_force1) << 12) / (p->rear.d_pos_speed2 - p->rear.d_pos_speed1);
    p->rear.d_neg_force2 = p->rear.d_neg_force1 + FMUL_I(p->rear.d_neg_speed2 - p->rear.d_neg_speed1, p->rear.d_neg_slope2);
    p->rear.d_pos_force2 = p->rear.d_pos_force1 + FMUL_I(p->rear.d_pos_speed2 - p->rear.d_pos_speed1, p->rear.d_pos_slope2);
    p->rear.arb_k = (s->f07b * 1605640) / 4096;
    p->rear.k_bump = (s->f07c * 16056400) / 4096;
    p->rear.unsprung_mass = s->f07d;
    p->rear.preload = (s->f07d * 160564) / 16384;

    p->f024 = (s->f116 << 12) / 1000;
    p->f026 = (s->f117 << 12) / 1000;
    p->f022 = FMUL32(p->f024, p->f016) + FMUL32(p->f026, p->f014);

    {
        short cg = ((s->f05c * 5 - 150) << 12) / 1000;
        short sum;
        if (cg < 0) {
            cg = 0;
        }
        sum = cg + p->f022;
        p->f01e = ((sum << 12) / p->f012) / 2;
        p->f020 = ((sum << 12) / p->f010) / 2;
    }

    p->mass = s->f05a * 4;
    p->inv_mass = ((long long)0x1000000) / p->mass;
    p->total_weight = FMUL_I(p->mass, 40141);
    sprung = p->mass - (p->front.unsprung_mass + p->rear.unsprung_mass) * 2;
    p->inv_sprung = ((long long)0x1000000) / sprung;
    p->f4dc = FMUL(FMUL_I(sprung, 40141), p->f016);
    p->rear_sprung_weight = FMUL(FMUL_I(sprung, 40141), p->f014);
    ratio = (sprung << 12) / p->mass;
    p->f01e = (ratio * p->f01e) / 4096;
    p->f020 = (ratio * p->f020) / 4096;

    p->front.static_comp = -(((long long)(p->f4dc / 2) << 12) / p->front.k_spring);
    p->rear.static_comp = -(((long long)(p->rear_sprung_weight / 2) << 12) / p->rear.k_spring);
    if (p->front.k_bump != 0) {
        int k2 = p->front.k_bump;
        int k1 = p->front.k_spring;
        int c = -p->f4dc / 2;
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

    p->front.ride_offset = p->front_tire_radius - p->f024 + p->front.static_comp;
    p->rear.ride_offset = p->rear_tire_radius - p->f026 + p->rear.static_comp;
    p->front.min_comp = p->front.ride_offset - p->front_tire_radius;
    p->rear.min_comp = p->rear.ride_offset - p->rear_tire_radius;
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
        w->w32 = 0;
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

void car_update_corners(CarPhys *);
void car_copy_corners(CarPhys *);
void car_update_body_pose(CarPhys *);

int car_place(CarPhys *car, int sector, int x, int z, int sin, int cos)
{
    int pos[3];
    struct SurfaceQuery query;
    int h;
    int i;
    int flag;
    CarCfg *cfg;

    car->course_sector = sector;
    h = probe_course_surface(x, z, 0x64000, &car->course_sector);
    car->pos[0] = x;
    car->pos[1] = z;
    car->pos[2] = h + car->cfg.c22;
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
        oval_track_frame_set(car->pos, car->axis_x, car->axis_y);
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
        int v = cfg->c4dc / 2 + cfg->susp_f.preload;
        w->force_total = v;
        w->grip_load = v;
        w->effective_load = w->force_total;
        w->w0e = cfg->susp_f.ride_offset;
        w->comp = cfg->susp_f.static_comp;
    }
    for (i = 2; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        int v = cfg->rear_sprung_weight / 2 + cfg->susp_r.preload;
        w->force_total = v;
        w->grip_load = v;
        w->effective_load = w->force_total;
        w->w0e = cfg->susp_r.ride_offset;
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
    car->f28 = 0;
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
    car->f7af = 0;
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
