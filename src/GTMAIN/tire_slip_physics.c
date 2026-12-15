#include "gt_config.h"
#include <abs.h>
#include "angle_delta.h"
#include "car_physics.h"
#include "dyno_format.h"
#include "gt_phys_math.h"
#include "linear_curve.h"
#include "race_setup.h"
#include "gtmain_internal.h"

/* Builds a car spec's engine and gearbox and its gear chart into chart. */
struct CarSpec;
struct EngineCurve;
struct SignedDynoCurve;
void engine_build_torque_curve(struct CarSpec *car, struct EngineCurve *eng, void *ctx);
struct TransmissionCarSpec;
struct Transmission;
void car_build_transmission(struct TransmissionCarSpec *, struct Transmission *, struct EngineCurve *, int);
void build_gear_chart(void *, void *, void *);

void car_calc_gear_chart(void *spec, void *chart)
{
    char trans[160];
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    car_build_transmission(spec, trans, engine, 0);
    build_gear_chart(trans, engine, chart);
}

/* Builds a car spec's engine and gearbox, samples its dyno curve into curve and its gear
 * chart into chart, and returns the curve's peak power. */

void engine_sample_dyno(struct EngineCurve *eng, struct SignedDynoCurve *out);

int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve)
{
    char trans[160];
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    car_build_transmission(spec, trans, engine, 0);
    engine_sample_dyno(engine, curve);
    build_gear_chart(trans, engine, chart);
    return curve->peak_power;
}

extern short g_gtmain_throttle_rise_rate[2];
extern short g_gtmain_throttle_fall_rate[2];
extern short g_gtmain_brake_rise_rate[2];
extern short g_gtmain_brake_fall_rate[2];
extern short g_gtmain_handbrake_rise_rate[2];
extern short g_gtmain_handbrake_fall_rate[2];

static void physics_unpack_constants(void);

int curve_eval_i32(LinearCurve *c, int x)
{
    unsigned short idx;
    unsigned short lo;
    unsigned short hi;
    int x0;
    int x1;
    int y0;
    int y1;

    idx = c->count - 1;
    x0 = c->xs[0];
    x1 = c->xs[idx];

    if (x <= x0) {
        x1 = c->xs[1];
        y0 = c->ys[0];
        y1 = c->ys[1];
        if (x != x0) {
            if (c->extrap_lo != 0) {
                return y1 + (int)(((long long)FMUL(y0 - y1, x - x1) << 12) / (x0 - x1));
            }
        }
        return y0;
    }

    hi = idx;
    if (x >= x1) {
        x0 = c->xs[idx - 1];
        y0 = c->ys[idx - 1];
        y1 = c->ys[idx];
        if (x1 != x) {
            if (c->extrap_hi != 0) {
                return y0 + (int)(((long long)FMUL(y1 - y0, x - x0) << 12) / (x1 - x0));
            }
        }
        return y1;
    }

    lo = 0;
    if (hi - lo >= 4) {
        do {
            idx = (hi + lo) >> 1;
            if (x < c->xs[idx]) {
                hi = idx;
            } else if (x == c->xs[idx]) {
                return c->ys[idx];
            } else {
                lo = idx;
            }
        } while (hi - lo >= 4);
    }

    if (lo == hi) {
        return c->ys[lo];
    }

    for (idx = lo; idx < hi; idx++) {
        if (x < c->xs[idx]) {
            break;
        }
    }
    x0 = c->xs[idx - 1];
    x1 = c->xs[idx];
    y0 = c->ys[idx - 1];
    y1 = c->ys[idx];

    if (x != x0) {
        return (int)(((long long)(FMUL(x - x0, y1) + FMUL(x1 - x, y0)) << 12) / (x1 - x0));
    }
    return y0;
}

int g_gtmain_air_density_q12 = 0x0ccd;
int g_gtmain_slipstream_min_drag_q12 = 0x0400;
static int g_gtmain_rolling_drag_speed_xs[8] = { 0, 4552, 22760, 66004, 132008, 227600, 350504, 455200 };
static int g_gtmain_rolling_drag_coeff_ys[8] = { 0, 0, 41, 61, 131, 295, 590, 1044 };
static int g_gtmain_rolling_drag_point_count = 8;
int g_gtmain_tcs_base_scale_q12 = 0x1000;
int g_gtmain_tcs_slip_gain_q12 = 0x800;
int g_gtmain_abs_front_base_scale_q12 = 0xccc;
int g_gtmain_abs_rear_base_scale_q12 = 0xccc;
int g_gtmain_steer_spring_gain_q12 = 0x64000;
int g_gtmain_steer_damper_gain_q12 = 0x5000;
int g_gtmain_steer_return_gain_q12 = 0x32000;

/* Consecutive byte tables packed without inter-array word alignment; the final two bytes read
 * past assist_gains[4] overlap the low bytes of g_gtmain_ai_rank_pace_table[0]. */
static struct {
    unsigned char aero_density[2];
    unsigned char rolling_drag_count;
    unsigned char rolling_drag_xs[8];
    unsigned char rolling_drag_ys[8];
    unsigned char surface_ripple_pct[8];
    unsigned char surface_grip_pct[8];
    unsigned char surface_drag_tenths[8];
    unsigned char assist_gains[5];
} drag_setup = {
    { 8, 2 },
    8,
    { 0, 2, 10, 29, 58, 100, 154, 200 },
    { 0, 0, 10, 15, 32, 72, 144, 255 },
    { 0, 0, 50, 50, 100, 100, 0, 0 },
    { 100, 90, 80, 80, 80, 80, 80, 100 },
    { 1, 2, 128, 255, 255, 128, 128, 10 },
    { 100, 5, 80, 80, 100 }
};

int g_gtmain_ai_rank_pace_table[7] = { 12805, 4096, 4096, 4096, 4096, 4096, 4096 };
int g_gtmain_tire_temp_max = 0;
static int g_gtmain_tire_hot_grip_loss_q12 = 0;
static int g_gtmain_tire_pit_grip_thresh_q12 = 4096;
int g_gtmain_tire_temp_cold_min = 0;
unsigned short g_gtmain_tire_cold_grip_loss_q12[2] = { 0, 0 };
static int g_gtmain_tire_temp_warn_thresh = 0;
static int g_gtmain_tire_warn_grip_loss_q12 = 0;
char g_gtmain_surface_grip_scale_q12[16] = { 0, 16, 0, 16, 170, 10, 170, 10, 170, 10, 170, 10, 170, 10, 0, 16 };
int g_gtmain_surface_drag_scale_q12[8] = { 409, 4096, 2730, 6144, 6144, 6144, 2730, 4096 };
int g_gtmain_oval_frame_origin[3] = { 0, 0, 0 };
unsigned short g_gtmain_oval_frame_axis_x[4] = { 0, 0, 4096, 0 };
unsigned short g_gtmain_oval_frame_axis_y[4] = { 4096, 0, 0, 0 };
short surface_ripple_scale[8] = { 0, 0, 2048, 2048, 4096, 4096, 0, 0 };
extern LinearCurve g_gtmain_aero_drag_curve;

static void physics_unpack_constants(void)
{
    int i;

    g_gtmain_air_density_q12 = (drag_setup.aero_density[0] << 12) / 10;
    if (drag_setup.aero_density[0] != 0) {
        g_gtmain_slipstream_min_drag_q12 = (drag_setup.aero_density[1] << 12) / drag_setup.aero_density[0];
    } else {
        g_gtmain_slipstream_min_drag_q12 = 0;
    }

    g_gtmain_rolling_drag_point_count = drag_setup.rolling_drag_count;
    for (i = 0; i < g_gtmain_rolling_drag_point_count; i++) {
        g_gtmain_rolling_drag_speed_xs[i] = drag_setup.rolling_drag_xs[i] * 2276;
        g_gtmain_rolling_drag_coeff_ys[i] = (drag_setup.rolling_drag_ys[i] << 12) / 1000;
    }

    for (i = 0; i < 8; i++) {
        surface_ripple_scale[i] = (drag_setup.surface_ripple_pct[i] << 12) / 100;
    }

    for (i = 0; i < 8; i++) {
        ((short *)g_gtmain_surface_grip_scale_q12)[i] = (drag_setup.surface_grip_pct[i] << 12) / 100;
    }

    for (i = 0; i < 8; i++) {
        g_gtmain_surface_drag_scale_q12[i] = (drag_setup.surface_drag_tenths[i] << 12) / 10;
    }

    g_gtmain_tcs_base_scale_q12 = (drag_setup.assist_gains[0] << 12) / 100;
    g_gtmain_tcs_slip_gain_q12 = (drag_setup.assist_gains[1] << 12) / 10;
    g_gtmain_abs_front_base_scale_q12 = (drag_setup.assist_gains[2] << 12) / 100;
    g_gtmain_abs_rear_base_scale_q12 = (drag_setup.assist_gains[3] << 12) / 100;
    g_gtmain_steer_spring_gain_q12 = drag_setup.assist_gains[4] << 12;
    g_gtmain_steer_damper_gain_q12 = drag_setup.assist_gains[5] << 12;
    g_gtmain_steer_return_gain_q12 = drag_setup.assist_gains[6] << 12;

    g_gtmain_aero_drag_curve.count = g_gtmain_rolling_drag_point_count;
    g_gtmain_aero_drag_curve.extrap_lo = 0;
    g_gtmain_aero_drag_curve.extrap_hi = 0;
    g_gtmain_aero_drag_curve.xs = g_gtmain_rolling_drag_speed_xs;
    g_gtmain_aero_drag_curve.ys = g_gtmain_rolling_drag_coeff_ys;
}

void physics_init_tables(int unused)
{
    int i;

    physics_unpack_constants();

    for (i = 0; i < 4; i++) {
        g_gtmain_race_setup_block.ai_drive[i].steer_gain = (g_gtmain_race_setup_block.ai_drive_src[i].steer_gain << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_from = g_gtmain_race_setup_block.ai_drive_src[i].lookahead_from << 16;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_to = g_gtmain_race_setup_block.ai_drive_src[i].lookahead_to << 16;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_rate = 0x1000000LL / (g_gtmain_race_setup_block.ai_drive_src[i].lookahead_rate * 2276);
        g_gtmain_race_setup_block.ai_drive[i].brake_grip = (g_gtmain_race_setup_block.ai_drive_src[i].brake_grip << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain = (g_gtmain_race_setup_block.ai_drive_src[i].corner_speed_gain << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset = (g_gtmain_race_setup_block.ai_drive_src[i].corner_speed_offset - 100) * 1138;
        g_gtmain_race_setup_block.ai_drive[i].oversteer_throttle_cut = (g_gtmain_race_setup_block.ai_drive_src[i].oversteer_throttle_cut << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].oversteer_brake = (g_gtmain_race_setup_block.ai_drive_src[i].oversteer_brake << 12) / 100;
    }

    for (i = 0; i < 4; i++) {
        if (g_gtmain_race_setup_block.event.corner_speed_mult_adds == 0) {
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain = (g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain * g_gtmain_race_setup_block.event.corner_speed_mult[i]) / 100;
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset = (g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset * g_gtmain_race_setup_block.event.corner_speed_mult[i]) / 100;
        } else {
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset += (g_gtmain_race_setup_block.event.corner_speed_mult[i] - 100) * 1138;
        }
        g_gtmain_race_setup_block.ai_drive[i].brake_grip = (g_gtmain_race_setup_block.ai_drive[i].brake_grip * g_gtmain_race_setup_block.event.brake_grip_mult[i]) / 100;
    }

    if (g_gtmain_race_setup_block.event.tire_temperature.max_temperature != 0 && g_gtmain_race_setup_block.event.tire_temperature.warn_temperature < g_gtmain_race_setup_block.event.tire_temperature.max_temperature &&
        g_gtmain_race_setup_block.event.tire_temperature.warn_grip_loss < g_gtmain_race_setup_block.event.tire_temperature.hot_grip_loss && g_gtmain_race_setup_block.event.tire_temperature.pit_grip_thresh < g_gtmain_race_setup_block.event.tire_temperature.hot_grip_loss) {
        g_gtmain_tire_temp_max = g_gtmain_race_setup_block.event.tire_temperature.max_temperature * 10000;
        g_gtmain_tire_hot_grip_loss_q12 = (g_gtmain_race_setup_block.event.tire_temperature.hot_grip_loss << 12) / 100;
        g_gtmain_tire_pit_grip_thresh_q12 = ((100 - g_gtmain_race_setup_block.event.tire_temperature.pit_grip_thresh) << 12) / 100;
        g_gtmain_tire_temp_cold_min = (-g_gtmain_race_setup_block.event.tire_temperature.min_temperature) * 10000;
        *(int *)g_gtmain_tire_cold_grip_loss_q12 = (g_gtmain_race_setup_block.event.tire_temperature.cold_grip_loss << 12) / 100;
        g_gtmain_tire_temp_warn_thresh = g_gtmain_race_setup_block.event.tire_temperature.warn_temperature * 10000;
        g_gtmain_tire_warn_grip_loss_q12 = (g_gtmain_race_setup_block.event.tire_temperature.warn_grip_loss << 12) / 100;
    } else {
        g_gtmain_tire_temp_max = 0;
        g_gtmain_tire_hot_grip_loss_q12 = 0;
        g_gtmain_tire_pit_grip_thresh_q12 = 0;
        g_gtmain_tire_temp_cold_min = 0;
        *(int *)g_gtmain_tire_cold_grip_loss_q12 = 0;
        g_gtmain_tire_temp_warn_thresh = 0;
        g_gtmain_tire_warn_grip_loss_q12 = 0;
    }

    for (i = 0; i < 2; i++) {
        struct PlayerControls *controls = g_gtmain_race_setup_block.controls;
        g_gtmain_throttle_rise_rate[i] = 409600 / (controls[i].throttle_rise * frame_rate);
        g_gtmain_throttle_fall_rate[i] = 409600 / (controls[i].throttle_fall * frame_rate);
        g_gtmain_brake_rise_rate[i] = 409600 / (controls[i].brake_rise * frame_rate);
        g_gtmain_brake_fall_rate[i] = 409600 / (controls[i].brake_fall * frame_rate);
        g_gtmain_handbrake_rise_rate[i] = 409600 / (controls[i].handbrake_rise * frame_rate);
        g_gtmain_handbrake_fall_rate[i] = 409600 / (controls[i].handbrake_fall * frame_rate);

        if (g_gtmain_throttle_rise_rate[i] > 4096) g_gtmain_throttle_rise_rate[i] = 4096;
        if (g_gtmain_throttle_fall_rate[i] > 4096) g_gtmain_throttle_fall_rate[i] = 4096;
        if (g_gtmain_brake_rise_rate[i] > 4096) g_gtmain_brake_rise_rate[i] = 4096;
        if (g_gtmain_brake_fall_rate[i] > 4096) g_gtmain_brake_fall_rate[i] = 4096;
        if (g_gtmain_handbrake_rise_rate[i] > 4096) g_gtmain_handbrake_rise_rate[i] = 4096;
        if (g_gtmain_handbrake_fall_rate[i] > 4096) g_gtmain_handbrake_fall_rate[i] = 4096;
    }
}

enum {
    CLUTCH_DISENGAGED = 0,
    CLUTCH_ENGAGED = 1,
    CLUTCH_ENGAGING = 2,
    CLUTCH_SHIFTING = 3
};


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

static void car_calc_drivetrain(CarPhys *car, int idx)
{
    CarCfg *spec;
    int vcd_torque;
    int torque;
    int inertia;

    PHYS_SCRATCH->car[idx].gear_rpm = 0;
    PHYS_SCRATCH->car[idx].rpm_copy = 0;
    spec = &car->cfg;

    switch (car->clutch_state) {
        case CLUTCH_DISENGAGED:
            if ((signed char)PHYS_SCRATCH->ctrl[idx].clutch_cmd == 1) {
#if GT_LOCALE_WEST
                if (car->fwd_speed < -11380 || car->fwd_speed > 11380) {
                    car->clutch_state = CLUTCH_SHIFTING;
                } else {
                    car->clutch_state = CLUTCH_ENGAGING;
                }
#else
                car->clutch_state = CLUTCH_ENGAGING;
#endif
            }
            break;
        case CLUTCH_ENGAGED:
            if ((signed char)PHYS_SCRATCH->ctrl[idx].clutch_cmd == 0) {
                car->clutch_state = CLUTCH_DISENGAGED;
            }
            break;
    }

    /* 32-bit Q12 (unity 4096, truncating toward zero) brake products; not 64-bit FMUL. */
    PHYS_SCRATCH->car[idx].axle[0].brake = FMUL32(car->brake_front, spec->brake_torque_f);
    PHYS_SCRATCH->car[idx].axle[1].brake = FMUL32(car->brake_rear, spec->brake_torque_r) + FMUL32(car->handbrake, spec->handbrake_torque_r);

    if (car->clutch_state == CLUTCH_DISENGAGED) {
        PHYS_SCRATCH->car[idx].axle[0].drive = 0;
        PHYS_SCRATCH->car[idx].axle[1].drive = 0;
        car->axle_flags[0] = 0;
        car->axle_flags[1] = 0;
    } else {
        if (spec->drivetrain == DRIVETRAIN_4WD_FRONT) {
            int k = FMUL32(spec->tire_radius[1], spec->inv_tire_radius[0]);
            vcd_torque = FMUL(FMUL_INNER(k, car->axle_fwd_speed[0]) - car->axle_fwd_speed[1], spec->vcd_ratio);
        } else {
            vcd_torque = 0;
        }

        switch (spec->drivetrain) {
            case DRIVETRAIN_REAR:
            case DRIVETRAIN_4WD_REAR:
                car->axle_flags[0] = 0;
                car->axle_flags[1] = 8;
                break;
            case DRIVETRAIN_FRONT:
                car->axle_flags[0] = 8;
                car->axle_flags[1] = 0;
                break;
            case DRIVETRAIN_4WD_FRONT:
                car->axle_flags[0] = 8;
                car->axle_flags[1] = 4;
                break;
            case DRIVETRAIN_4WD:
                car->axle_flags[0] = 4;
                car->axle_flags[1] = 8;
                break;
        }

        if (car->clutch_state == CLUTCH_ENGAGED) {
            torque = FMUL32(car_engine_torque(car), spec->total_ratio[car->gear]);
            if (car->gear == 0) {
                torque = -torque;
            }
            switch (spec->drivetrain) {
                case DRIVETRAIN_FRONT:
                    PHYS_SCRATCH->car[idx].axle[0].drive = torque;
                    PHYS_SCRATCH->car[idx].axle[1].drive = 0;
                    break;
                case DRIVETRAIN_4WD_FRONT:
                    PHYS_SCRATCH->car[idx].axle[0].drive = torque - vcd_torque;
                    PHYS_SCRATCH->car[idx].axle[1].drive = vcd_torque;
                    break;
                case DRIVETRAIN_REAR:
                    PHYS_SCRATCH->car[idx].axle[0].drive = 0;
                    PHYS_SCRATCH->car[idx].axle[1].drive = torque;
                    break;
                case DRIVETRAIN_4WD:
                    PHYS_SCRATCH->car[idx].axle[0].drive = FMUL(torque, spec->vcd_ratio);
                    PHYS_SCRATCH->car[idx].axle[1].drive = torque - PHYS_SCRATCH->car[idx].axle[0].drive;
                    break;
                case DRIVETRAIN_4WD_REAR: {
                    int diff = car->axle_fwd_speed[1] - car->axle_fwd_speed[0];
                    int sr = car->axle_fwd_speed[1];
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
                        lat = car->lat_accel;
                        if (lat < 0) {
                            lat = -lat;
                        }
                        if (lat > 0) {
                            PHYS_SCRATCH->car[idx].axle[0].drive = FMUL(diff, torque);
                            PHYS_SCRATCH->car[idx].axle[1].drive = torque - PHYS_SCRATCH->car[idx].axle[0].drive;
                            car->axle_flags[0] = 4;
                        } else {
                            PHYS_SCRATCH->car[idx].axle[0].drive = FMUL(diff, torque);
                            PHYS_SCRATCH->car[idx].axle[1].drive = torque - PHYS_SCRATCH->car[idx].axle[0].drive;
                            car->axle_flags[0] = 4;
                        }
                    } else {
                        PHYS_SCRATCH->car[idx].axle[0].drive = 0;
                        PHYS_SCRATCH->car[idx].axle[1].drive = torque;
                    }
                    break;
                }
            }
        } else if (car->clutch_state == CLUTCH_ENGAGING || car->clutch_state == CLUTCH_SHIFTING) {
            int eng_t;
            int cl_t;

            PHYS_SCRATCH->car[idx].rpm_copy = car->engine_speed;

            switch (spec->drivetrain) {
                case DRIVETRAIN_REAR:
                case DRIVETRAIN_4WD:
                case DRIVETRAIN_4WD_REAR:
                    PHYS_SCRATCH->car[idx].gear_rpm = FMUL(spec->gear_ratio[car->gear], car->axle_fwd_speed[1]);
                    break;
                case DRIVETRAIN_FRONT:
                case DRIVETRAIN_4WD_FRONT:
                    PHYS_SCRATCH->car[idx].gear_rpm = FMUL(spec->gear_ratio[car->gear], car->axle_fwd_speed[0]);
                    break;
            }

            if (car->gear == 0) {
                PHYS_SCRATCH->car[idx].gear_rpm = -PHYS_SCRATCH->car[idx].gear_rpm;
            }

            if (car->clutch_state == CLUTCH_SHIFTING) {
                if (PHYS_SCRATCH->car[idx].rpm_copy > PHYS_SCRATCH->car[idx].gear_rpm) {
                    car->throttle = 0;
                } else {
                    car->throttle = 4096;
                }
            }

            eng_t = car_engine_torque(car);
            if (car->clutch_state == CLUTCH_SHIFTING) {
                cl_t = spec->clutch_t3;
            } else {
                cl_t = spec->clutch_t2;
            }

            if (PHYS_SCRATCH->car[idx].rpm_copy < PHYS_SCRATCH->car[idx].gear_rpm) {
                cl_t = -cl_t;
            }

            /* Outer step time is Q16 (FMUL_16, bias 65535); inner torque*clutch_k is Q12 (FMUL, bias 4095). */
            car->engine_speed += FMUL_16(PHYS_SCRATCH->step_time, FMUL(eng_t - cl_t, spec->clutch_k));

            if (car->gear == 0) {
                cl_t = -cl_t;
            }
            torque = FMUL(cl_t, spec->total_ratio[car->gear]);

            switch (spec->drivetrain) {
                case DRIVETRAIN_FRONT:
                    PHYS_SCRATCH->car[idx].axle[0].drive = torque;
                    PHYS_SCRATCH->car[idx].axle[1].drive = 0;
                    break;
                case DRIVETRAIN_4WD_FRONT:
                    PHYS_SCRATCH->car[idx].axle[0].drive = torque - vcd_torque;
                    PHYS_SCRATCH->car[idx].axle[1].drive = vcd_torque;
                    break;
                case DRIVETRAIN_REAR:
                case DRIVETRAIN_4WD_REAR:
                    PHYS_SCRATCH->car[idx].axle[0].drive = 0;
                    PHYS_SCRATCH->car[idx].axle[1].drive = torque;
                    break;
                case DRIVETRAIN_4WD:
                    PHYS_SCRATCH->car[idx].axle[0].drive = FMUL(torque, spec->vcd_ratio);
                    PHYS_SCRATCH->car[idx].axle[1].drive = torque - PHYS_SCRATCH->car[idx].axle[0].drive;
                    break;
            }
        }
    }

    if (PHYS_SCRATCH->car[idx].axle[0].brake != 0) {
        car->axle_flags[0] |= 2;
    }
    if (PHYS_SCRATCH->car[idx].axle[1].brake != 0) {
        car->axle_flags[1] |= 2;
    }
    if (car->w[0].force_total == 0 && car->w[1].force_total == 0) {
        car->axle_flags[0] |= 1;
    }
    if (car->w[2].force_total == 0 && car->w[3].force_total == 0) {
        car->axle_flags[1] |= 1;
    }

    inertia = *(unsigned short *)&spec->mass;
    if ((car->axle_flags[0] & 1) == 0) {
        int a;
        if (car->axle_flags[0] & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_f;
        }
        inertia += a;
    }
    if ((car->axle_flags[1] & 1) == 0) {
        int a;
        if (car->axle_flags[1] & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_r;
        }
        inertia += a;
    }
    PHYS_SCRATCH->car[idx].inv_inertia = 0x1000000 / (short)inertia;
}

int curve_table_lookup(void *curve, short x);

static void car_calc_longitudinal_forces(CarPhys *sub, int car_idx)
{
    PHYS_SCRATCH->car[car_idx].ref_speed = PHYS_SCRATCH->car[car_idx].saved_speed;
    calc_wheel_slip_ratio(&PHYS_SCRATCH->car[car_idx].axle[0], PHYS_SCRATCH->car[car_idx].saved_speed, sub->axle_fwd_speed[0]);
    calc_wheel_slip_ratio(&PHYS_SCRATCH->car[car_idx].axle[1], PHYS_SCRATCH->car[car_idx].saved_speed, sub->axle_fwd_speed[1]);

    sub->w[0].slip = sub->w[1].slip = PHYS_SCRATCH->car[car_idx].axle[0].slip;
    sub->w[2].slip = sub->w[3].slip = PHYS_SCRATCH->car[car_idx].axle[1].slip;

    PHYS_SCRATCH->car[car_idx].axle[0].grip_coeff = curve_table_lookup(sub->cfg.long_slip_curve_f, PHYS_SCRATCH->car[car_idx].axle[0].slip);
    PHYS_SCRATCH->car[car_idx].axle[1].grip_coeff = curve_table_lookup(sub->cfg.long_slip_curve_r, PHYS_SCRATCH->car[car_idx].axle[1].slip);

    if (PHYS_SCRATCH->car[car_idx].axle[0].dir > 0) {
        PHYS_SCRATCH->car[car_idx].axle[0].drive_force = FMUL((long long)PHYS_SCRATCH->car[car_idx].axle[0].grip_coeff,
            (long long)(sub->w[0].grip_load + sub->w[1].grip_load));
        if (PHYS_SCRATCH->car[car_idx].axle[0].sign == -1) {
            PHYS_SCRATCH->car[car_idx].axle[0].drive_force = -PHYS_SCRATCH->car[car_idx].axle[0].drive_force;
        }
        PHYS_SCRATCH->car[car_idx].axle[0].brake_force = 0;
    } else {
        PHYS_SCRATCH->car[car_idx].axle[0].drive_force = 0;
        PHYS_SCRATCH->car[car_idx].axle[0].brake_force = FMUL((long long)PHYS_SCRATCH->car[car_idx].axle[0].grip_coeff,
            (long long)(sub->w[0].grip_load + sub->w[1].grip_load));
        if (PHYS_SCRATCH->car[car_idx].axle[0].sign == -1) {
            PHYS_SCRATCH->car[car_idx].axle[0].brake_force = -PHYS_SCRATCH->car[car_idx].axle[0].brake_force;
        }
    }

    if (PHYS_SCRATCH->car[car_idx].axle[1].dir > 0) {
        PHYS_SCRATCH->car[car_idx].axle[1].drive_force = FMUL((long long)PHYS_SCRATCH->car[car_idx].axle[1].grip_coeff,
            (long long)(sub->w[2].grip_load + sub->w[3].grip_load));
        if (PHYS_SCRATCH->car[car_idx].axle[1].sign == -1) {
            PHYS_SCRATCH->car[car_idx].axle[1].drive_force = -PHYS_SCRATCH->car[car_idx].axle[1].drive_force;
        }
        PHYS_SCRATCH->car[car_idx].axle[1].brake_force = 0;
    } else {
        PHYS_SCRATCH->car[car_idx].axle[1].drive_force = 0;
        PHYS_SCRATCH->car[car_idx].axle[1].brake_force = FMUL((long long)PHYS_SCRATCH->car[car_idx].axle[1].grip_coeff,
            (long long)(sub->w[2].grip_load + sub->w[3].grip_load));
        if (PHYS_SCRATCH->car[car_idx].axle[1].sign == -1) {
            PHYS_SCRATCH->car[car_idx].axle[1].brake_force = -PHYS_SCRATCH->car[car_idx].axle[1].brake_force;
        }
    }

    sub->front_drive_force = PHYS_SCRATCH->car[car_idx].axle[0].drive_force;
    sub->rear_drive_force = PHYS_SCRATCH->car[car_idx].axle[1].drive_force;
    sub->front_resist_force = PHYS_SCRATCH->car[car_idx].axle[0].brake_force;
    sub->rear_resist_force = PHYS_SCRATCH->car[car_idx].axle[1].brake_force;
}

/* Axle wheel speed: integrates each axle's speed from drive and brake torque
 * and copies the axle slip from the scratchpad into the car's wheels. */

static void car_store_wheel_slip(CarPhys *car, int idx)
{
    int v;
    v = PHYS_SCRATCH->car[idx].axle[0].slip;
    if (v < 0) v = -v;
    car->w[1].spin_slip = v;
    car->w[0].spin_slip = v;

    v = PHYS_SCRATCH->car[idx].axle[1].slip;
    if (v < 0) v = -v;
    car->w[3].spin_slip = v;
    car->w[2].spin_slip = v;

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

static void car_integrate_axle_speed(CarPhys *car, int idx, int axle)
{
    CarCfg *cfg = &car->cfg;
    int v;

    if (car->axle_flags[axle] & 8) {
        int gear;
        v = -(PHYS_SCRATCH->car[idx].axle[axle].drive_force + PHYS_SCRATCH->car[idx].axle[axle].brake_force);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].drive;
        gear = car->gear;
        v = ((long long)v << 12) / cfg->total_ratio[gear];
        v = FMUL(v << 10, cfg->inv_inertia[gear]);
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    } else if (car->axle_flags[axle] & 4) {
        v = -(PHYS_SCRATCH->car[idx].axle[axle].drive_force + PHYS_SCRATCH->car[idx].axle[axle].brake_force);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].drive;
        v = ((long long)v << 12) / cfg->total_ratio[car->gear];
        v = ((long long)v << 12) / cfg->wheel_inertia[axle];
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    }

    if (car->axle_flags[axle] & 2) {
        v = PHYS_SCRATCH->car[idx].axle[axle].brake;
        v = ((long long)v << 12) / cfg->total_ratio[car->gear];
        v = ((long long)v << 12) / cfg->wheel_inertia[axle];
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

static void car_update_gearbox(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int wheel_rpm;
    int gear;
#if GT_LOCALE_EU
    int hold_shift = 0;
#endif

    if (car->clutch_state == CLUTCH_DISENGAGED) {
#if GT_LOCALE_WEST
        wheel_rpm = FMUL(car_engine_torque(car), cfg->clutch_k);
        car->engine_speed += FMUL_16(wheel_rpm, SCRATCH_STEP_TIME);
#else
        car->engine_speed += FMUL(FMUL32_16(car_engine_torque(car), SCRATCH_STEP_TIME), cfg->clutch_k);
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
            if ((PHYS_SCRATCH->car[idx].gear_rpm >= PHYS_SCRATCH->car[idx].rpm_copy && car->engine_speed >= wheel_rpm)
             || (PHYS_SCRATCH->car[idx].gear_rpm <= PHYS_SCRATCH->car[idx].rpm_copy && wheel_rpm >= car->engine_speed)) {
#if GT_LOCALE_EU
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
#if GT_LOCALE_EU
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

static void car_apply_collision_force(CarPhys *car, int idx)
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

    fwd_force = car->rear_drive_force + car->rear_resist_force;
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
        car->collision_lon_force += g2;
        car->lon_force_total += g2;
#if GT_LOCALE_WEST
        car->collision_lat_force -= q;
#else
        car->collision_lat_force += q;
#endif
    }
}

/* Integrates a car's forward speed from the step's longitudinal forces and its scratchpad values. */

static void car_integrate_longitudinal(CarPhys *car, int idx)
{
    int steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    int steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    int force;

    force = DIV4096(steer_cos * car->front_drive_force) + car->rear_drive_force + car->lon_force_total;
    car->lon_force_total = force;
    force += PHYS_SCRATCH->car[idx].drag;
    car->lon_force_total = force;
    force += car->collision_lon_force;
    force += car->drag_force;
    car->lon_accel += MUL_FX12(force, PHYS_SCRATCH->car[idx].inv_inertia);
    car->fwd_speed = MUL_FX16(car->lon_accel, PHYS_SCRATCH->step_time) + car->fwd_speed;
    if (car->fwd_speed != 0) {
        int resist = DIV4096(steer_cos * car->front_resist_force) + car->rear_resist_force;
        int resist_accel;
        resist -= DIV4096(steer_sin * (car->front_cornering_force + car->lat_force[0]));
        resist_accel = DIV4096(resist * PHYS_SCRATCH->car[idx].inv_inertia);
        {
            int next = MUL_FX16(resist_accel, PHYS_SCRATCH->step_time) + car->fwd_speed;
            if ((car->fwd_speed > 0 && next > 0) || (car->fwd_speed < 0 && next < 0)) {
                car->lon_force_total = resist + car->lon_force_total;
                car->lon_accel = resist_accel + car->lon_accel;
            } else {
                car->lon_accel += MUL_FX12(-car->fwd_speed, car->dt);
                next = 0;
            }
            car->fwd_speed = next;
        }
    }
}

/* Looks up each axle's lateral_slip_limit from its first wheel's slip through the car's
 * front and rear curves, and sets it on both wheels of the axle. */

static void car_update_wheel_grip(CarPhys *car)
{
    int front_slip;
    int front;
    int rear_slip;
    int rear;

    front_slip = car->w[0].slip;
    front = curve_table_lookup(car->cfg.lateral_slip_limit_curve_f, front_slip);
    rear_slip = car->w[2].slip;
    car->w[1].lateral_slip_limit = front;
    car->w[0].lateral_slip_limit = front;
    rear = curve_table_lookup(car->cfg.lateral_slip_limit_curve_r, rear_slip);
    car->w[3].lateral_slip_limit = rear;
    car->w[2].lateral_slip_limit = rear;
}

int tire_curve_eval_angle(int curve, int angle)
{
    int ang = wrap_angle(angle);
    short sign;
    int a;
    if (ang < -1024) {
        a = ang + 2048;
        sign = -1;
    } else if (ang < 0) {
        a = -ang;
        sign = -1;
    } else if (ang < 1024) {
        a = ang;
        sign = 1;
    } else {
        a = 2048 - ang;
        sign = 1;
    }
    return sign * (short)curve_table_lookup(curve, (short)a);
}

struct Curve;

int tire_curve_eval_signed(struct Curve *curve, int value)
{
    if (value > 0) {
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return (short)curve_table_lookup(curve, (short)value);
    }
    if (value < 0) {
        value = -(unsigned int)value;
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return -(short)curve_table_lookup(curve, (short)value);
    }
    return 0;
}

/* Finds the slip angle, from -45 to 45 degrees, at which a configuration's
 * tyre curve gives the most force along the wheel. */

int car_find_peak_slip_angle(CarCfg *cfg)
{
    int ofs;
    int max;
    int best;
    int deg;
    int angle;
    int force;

    ofs = 0;
    max = 0;
    best = 90;
    for (deg = -45; deg < 46; deg++) {
        angle = (deg << 12) / 360;
        force = tire_curve_eval_angle((int)cfg->slip_angle_curve_f, angle - ofs);
        force = FMUL(gt_cos_tbl[angle & 0xfff], force);
        if (max < force) {
            max = force;
            best = deg;
        }
    }
    return (best << 12) / 360;
}

/* Works out each wheel's load for the step: its force through the car's
 * front and rear load curves, scaled by the roll factor and the surface grip. */

static void car_calc_wheel_loads(CarPhys *car)
{
    CarCfg *cfg;
    short roll;
    int tilt;
    /* [0..3]: each wheel's load; [4..7]: its roll factor */
    int load[8];
    int i, j, k;

    cfg = &car->cfg;
    roll = car->roll;
    tilt = roll - car->ground_roll;
    load[4] = car->cfg.camber_f - tilt;
    if (load[4] < 0) {
        load[4] = -load[4];
    }
    load[5] = cfg->camber_f + tilt;
    if (load[5] < 0) {
        load[5] = -load[5];
    }
    load[6] = cfg->camber_r - tilt;
    if (load[6] < 0) {
        load[6] = -load[6];
    }
    load[7] = cfg->camber_r + tilt;
    if (load[7] < 0) {
        load[7] = -load[7];
    }
    load[4] = (short)curve_table_lookup(cfg->camber_grip_curve_f, (short)load[4]);
    load[5] = (short)curve_table_lookup(cfg->camber_grip_curve_f, (short)load[5]);
    load[6] = (short)curve_table_lookup(cfg->camber_grip_curve_r, (short)load[6]);
    load[7] = (short)curve_table_lookup(cfg->camber_grip_curve_r, (short)load[7]);
    load[0] = car->w[0].force_total;
    load[1] = car->w[1].force_total;
    load[2] = car->w[2].force_total;
    load[3] = car->w[3].force_total;
    if (g_gtmain_tire_temp_max != 0 && (car->flags_3a & 0x10) == 0) {
        for (i = 0; i < 4; i++) {
            load[i] = (car->w[i].grip * load[i]) / 4096;
        }
    }
    for (i = 0; i < 4; i++) {
        car->w[i].effective_load = load[i];
    }
    load[0] = curve_eval_i32((LinearCurve *)cfg->load_grip_curve_f, load[0]);
    load[1] = curve_eval_i32((LinearCurve *)cfg->load_grip_curve_f, load[1]);
    load[2] = curve_eval_i32((LinearCurve *)cfg->load_grip_curve_r, load[2]);
    load[3] = curve_eval_i32((LinearCurve *)cfg->load_grip_curve_r, load[3]);
    for (j = 0; j < 4; j++) {
        load[j] = load[j] * load[j + 4] / 4096;
    }
    for (k = 0; k < 4; k++) {
        car->w[k].grip_load = ((short *)g_gtmain_surface_grip_scale_q12)[car->w[k].surface] * load[k] / 4096;
    }
}

void update_car_wheel_loads(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        car_calc_wheel_loads(&cars[i].phys);
    }
}

/* A slip angle from a velocity's two components, with its weight: 0 below
   1138, 4096 from 11380, linear between (4096 = 1.0). */

int fixed_sqrt(unsigned int value, int fraction);

short calc_slip_angle(short *weight_out, int x, int y)
{
    int weight;
    int len;

    if (x < -11380 || x > 11380 || y < -11380 || y > 11380) {
        weight = 4096;
    } else {
        len = fixed_sqrt((y * y) / 4096 + (x * x) / 4096, 6);
        if (len >= 11380) {
            weight = 4096;
        } else if (len <= 1138) {
            weight = 0;
        } else {
            len -= 1138;
            len *= 1638;
            if (len < 0) {
                len += 4095;
            }
            weight = len >> 12;
        }
    }
    *weight_out = weight;
    return (weight != 0) ? atan2_long(-y, x) : 0;
}

/* Per-axle side speeds from the car's side speed and yaw rate, and each axle's slip angle. */

static void car_calc_slip_angles(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    int yaw_rate = (car->yaw_vel * 25736) / 4096;   /* 25736: 2 pi in 4.12 fixed point */
    car->axle_side_speed[0] = car->side_speed - (yaw_rate * cfg->front_axle_arm) / 4096;
    car->axle_side_speed[1] = car->side_speed + (yaw_rate * cfg->rear_axle_arm) / 4096;
    car->slip_angle[0] = calc_slip_angle(&car->slip_weight[0], car->axle_fwd_speed[0], car->axle_side_speed[0]);
    car->slip_angle[1] = calc_slip_angle(&car->slip_weight[1], car->axle_fwd_speed[1], car->axle_side_speed[1]);
}

void update_car_slip_angles(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        car_calc_slip_angles(&cars[i].phys);
    }
}

static void car_calc_cornering_forces(CarPhys *car)
{
    int slip[4];
    int i;
    int val;
    CarCfg *cfg = &car->cfg;

    if (car->slip_weight[0] == 0) {
        car->front_cornering_force = 0;
        car->w[0].lat_slip = 0;
        car->w[1].lat_slip = 0;
    } else {
        int ang = car->slip_angle[0];
        if (car->axle_fwd_speed[0] > 0) {
            val = FMUL(car->slip_weight[0], tire_curve_eval_angle((int)cfg->slip_angle_curve_f, angle_delta(car->steer_angle, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->w[i].lateral_slip_limit;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->w[i].lat_slip = abs(slip[i]);
                slip[i] = (car->w[i].grip_load * slip[i]) / 4096;
            }
            car->front_cornering_force = slip[0] + slip[1];
        } else {
            val = FMUL(car->slip_weight[0], tire_curve_eval_angle((int)cfg->slip_angle_curve_f, angle_delta(car->steer_angle + 2048, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->w[i].lateral_slip_limit;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->w[i].lat_slip = abs(slip[i]);
                slip[i] = (car->w[i].grip_load * slip[i]) / 4096;
            }
            car->front_cornering_force = -(slip[0] + slip[1]);
        }
    }

    if (car->slip_weight[1] == 0) {
        car->rear_cornering_force = 0;
        car->w[2].lat_slip = 0;
        car->w[3].lat_slip = 0;
    } else {
        int ang = car->slip_angle[1];
        if (car->axle_fwd_speed[1] > 0) {
            val = FMUL(car->slip_weight[1], tire_curve_eval_angle((int)cfg->slip_angle_curve_r, angle_delta(0, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->w[i].lateral_slip_limit;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->w[i].lat_slip = abs(slip[i]);
                slip[i] = (car->w[i].grip_load * slip[i]) / 4096;
            }
            car->rear_cornering_force = slip[2] + slip[3];
        } else {
            val = FMUL(car->slip_weight[1], tire_curve_eval_angle((int)cfg->slip_angle_curve_r, angle_delta(2048, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->w[i].lateral_slip_limit;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->w[i].lat_slip = abs(slip[i]);
                slip[i] = (car->w[i].grip_load * slip[i]) / 4096;
            }
            car->rear_cornering_force = -(slip[2] + slip[3]);
        }
    }
}

static int calc_low_speed_lateral_damping(int fwd_speed, int lat_speed)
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

static void car_calc_lateral_forces(CarPhys *car, int idx)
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
        force[k] = FMUL(car->w[k].effective_load, force[k]);
    }

    car->lat_force[0] = force[0] + force[1];
    car->lat_force[1] = force[2] + force[3];

    for (k = 0; k < 4; k++) {
        int sum = car->w[k].lat_slip + abs(force[k]);
        if (sum > 32767) {
            sum = 32767;
        }
        car->w[k].lat_slip = sum;
    }
}

/* Integrates a car's yaw rate from the moment of its axles' side forces and
 * sets its lateral acceleration. */

static void car_integrate_yaw_and_lateral(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int front, rear;

    front = car->lat_force[0] + car->front_cornering_force;
    rear = car->lat_force[1] + car->rear_cornering_force;
    front = FMUL(PHYS_SCRATCH->car[idx].steer_cos, front);
    front += FMUL(PHYS_SCRATCH->car[idx].steer_sin, car->front_drive_force + car->front_resist_force);
    if (car->airborne != 0) {
        car->lat_accel = 0;
        return;
    }
    car->yaw_vel = FMUL_16(FMUL(FMUL_INNER(front, cfg->front_axle_arm) - FMUL_INNER(rear, cfg->rear_axle_arm), cfg->inv_yaw_inertia), SCRATCH_STEP_TIME) + car->yaw_vel;
    if (car->yaw_vel > 4096) {
        car->yaw_vel = 4096;
    } else if (car->yaw_vel < -4096) {
        car->yaw_vel = -4096;
    }
    car->lat_accel = -front - rear - car->collision_lat_force;
    car->lat_accel = FMUL(car->lat_accel, cfg->inv_mass);
}

static void car_integrate_world_velocity(CarPhys *car)
{
    if (car->start_countdown_active != 0 || car->pit_stop_timer != 0 || car->drive_mode == DRIVE_STOPPED) {
        car->lon_force_total = 0;
        car->yaw_vel = 0;
        car->vel[0] = 0;
        car->vel[1] = 0;
        return;
    }
    if (car->airborne == 0) {
        if (*(int *)car->slip_weight == 0 && (unsigned int)(car->fwd_speed + 1137) < 2275 && (*(int *)car->axle_flags & 0x202) != 0) {
            car->yaw_vel = 0;
            car->vel[0] = 0;
            car->vel[1] = 0;
            car->lon_force_total = 0;
            car->lon_accel = 0;
            car->lat_accel = 0;
            car->fwd_speed = 0;
            car->side_speed = 0;
        } else {
            int dx = MUL_FX16(car->lon_accel, SCRATCH_STEP_TIME);
            int dy = MUL_FX16(car->lat_accel, SCRATCH_STEP_TIME);
            int i;
            for (i = 0; i < 2; i++) {
                car->vel[i] += DIV4096(dx * car->axis_x[i]) + DIV4096(dy * car->axis_y[i]);
            }
        }
    }
    if (car->external_force[0] != 0 || car->external_force[1] != 0) {
        int i;
        for (i = 0; i < 2; i++) {
            car->vel[i] += MUL_FX16(MUL_FX12(car->external_force[i], car->cfg.inv_mass), SCRATCH_STEP_TIME);
        }
    }
}

static void car_update_tire_wear(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    int i;

    for (i = 0; i < 2; i++) {
        WheelPhys *w = &car->w[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                load = (load + cfg->rear_sprung_weight) / 3;
                heat = FMUL32(w->spin_slip, cfg->front_spin_heat_gain) + FMUL32(w->lat_slip, cfg->front_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), PHYS_SCRATCH->step_time);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 2; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                load = (load + cfg->rear_sprung_weight) / 3;
                heat = FMUL32(w->spin_slip, cfg->rear_spin_heat_gain) + FMUL32(w->lat_slip, cfg->rear_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), PHYS_SCRATCH->step_time);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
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

    if ((*(int *)&car->lap & 0xc0000) == 0) {
        for (i = 0; i < 4; i++) {
            WheelPhys *w = &car->w[i];
            if (w->temperature >= 0 && w->grip < g_gtmain_tire_pit_grip_thresh_q12) {
                car->flags_3a |= 4;
                if (car->state != 0) {
                    car->flags_3a |= 8;
                }
                break;
            }
        }
    }
}

/* Advances all cars through drivetrain, half-step axle speed integration, longitudinal/lateral tire forces, yaw/world velocity, and tire wear. */
void step_car_dynamics(CarSlot *cars, int count)
{
    int i, j, k;

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        int sum_load;
        int drag_c;

        PHYS_SCRATCH->car[i].steer_sin = gt_sin_tbl[cars[i].phys.steer_angle & 0xfff];
        PHYS_SCRATCH->car[i].steer_cos = gt_cos_tbl[cars[i].phys.steer_angle & 0xfff];
        PHYS_SCRATCH->step_time = cars[i].phys.dt;
        car_calc_drivetrain(sub, i);
        cars[i].phys.collision_lon_force = 0;
        cars[i].phys.lon_force_total = 0;
        cars[i].phys.collision_lat_force = 0;
        cars[i].phys.lon_accel = 0;
        car_apply_collision_force(sub, i);

        sum_load = 0;
        for (k = 0; k < 4; k++) {
            sum_load += MUL_FX12((int)sub->w[k].force_total, (int)g_gtmain_surface_drag_scale_q12[sub->w[k].surface]);
        }

        if (sub->fwd_speed > 0) {
            drag_c = -curve_eval_i32(&g_gtmain_aero_drag_curve, sub->fwd_speed);
        } else if (sub->fwd_speed < 0) {
            drag_c = curve_eval_i32(&g_gtmain_aero_drag_curve, -sub->fwd_speed);
        } else {
            drag_c = 0;
        }
        PHYS_SCRATCH->car[i].drag = MUL_FX12(drag_c, sum_load);
    }

    for (i = 0; i < count; i++) {
        CarScratch *sp = &PHYS_SCRATCH->car[i];
        CarPhys *sub = &cars[i].phys;
        sp->saved_speed = sub->fwd_speed;
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].phys, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        volatile PhysScratch *scratch = PHYS_SCRATCH;
        scratch->step_time = sub->dt >> 1;
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        int j2;
        int d;
        PHYS_SCRATCH->step_time = sub->dt >> 1;
        d = 0;
        for (j2 = 0; j2 < 2; j2++) {
            if (sub->axle_flags[j2] == 0) {
                sub->axle_fwd_speed[j2] += d;
            } else {
                if (PHYS_SCRATCH->car[i].axle[j2].wheel_speed < PHYS_SCRATCH->car[i].ref_speed && sub->axle_fwd_speed[j2] > PHYS_SCRATCH->car[i].saved_speed) {
                    sub->axle_fwd_speed[j2] = PHYS_SCRATCH->car[i].saved_speed;
                } else if (PHYS_SCRATCH->car[i].axle[j2].wheel_speed > PHYS_SCRATCH->car[i].ref_speed && sub->axle_fwd_speed[j2] < PHYS_SCRATCH->car[i].saved_speed) {
                    sub->axle_fwd_speed[j2] = PHYS_SCRATCH->car[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].phys, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_store_wheel_slip(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_update_wheel_grip(sub);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_calc_cornering_forces(sub);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_calc_lateral_forces(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_integrate_longitudinal(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        volatile PhysScratch *scratch = PHYS_SCRATCH;
        scratch->step_time = sub->dt - (sub->dt >> 1);
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
        for (j = 0; j < 2; j++) {
            if (sub->axle_flags[j] != 0) {
                if (PHYS_SCRATCH->car[i].axle[j].wheel_speed < PHYS_SCRATCH->car[i].ref_speed && sub->axle_fwd_speed[j] > PHYS_SCRATCH->car[i].saved_speed) {
                    sub->axle_fwd_speed[j] = PHYS_SCRATCH->car[i].saved_speed;
                } else if (PHYS_SCRATCH->car[i].axle[j].wheel_speed > PHYS_SCRATCH->car[i].ref_speed && sub->axle_fwd_speed[j] < PHYS_SCRATCH->car[i].saved_speed) {
                    sub->axle_fwd_speed[j] = PHYS_SCRATCH->car[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_update_gearbox(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_integrate_yaw_and_lateral(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_integrate_world_velocity(sub);
    }

    if (g_gtmain_tire_temp_max != 0) {
        for (i = 0; i < count; i++) {
            CarPhys *sub = &cars[i].phys;
            if ((sub->flags_3a & 0x10) == 0) {
                PHYS_SCRATCH->step_time = sub->dt;
                car_update_tire_wear(sub);
            }
        }
    }
}
