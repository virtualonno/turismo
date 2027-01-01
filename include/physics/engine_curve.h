#ifndef ENGINE_CURVE_H
#define ENGINE_CURVE_H

/* The car spec record: rpm bytes are in hundreds of rpm except min_rpm (in tens);
   boost bytes are in tenths. */
typedef struct {
    unsigned char rpm;
    unsigned char peak;
    unsigned char spool_rate;
} CarSpecBoost;

typedef struct CarSpec {
    char code[8];
    short front_len_mm;
    short rear_len_mm;
    short width_mm;
    short height_mm;
    short wheelbase_mm;
    unsigned char front_weight_pct;
    unsigned char min_rpm;
    short front_track_mm;
    short rear_track_mm;
    short reverse_ratio;
    unsigned short gear_ratios[8]; /* 1st to 7th, then the final drive */
    unsigned char num_gears;
    unsigned char flywheel_inertia;
    unsigned char engine_brake_torque;
    unsigned char boost_limit;
    unsigned char brake_f;
    unsigned char brake_r;
    unsigned char torque_scale;
    unsigned char shift_rpm_hi;
    unsigned char max_rpm;
    unsigned char pad_9[1];
    unsigned char curve_rpm[16];
    unsigned char steer_curve_count;
    unsigned char steer_curve_x[6];
    unsigned char steer_curve_y[6];
    unsigned char awd_type;
    unsigned char pad_1[4];
    unsigned char curve_points;
    unsigned char yaw_inertia;
    unsigned char pitch_inertia;
    unsigned char roll_inertia;
    short mass_4kg;
    unsigned char cg_height;
    unsigned char shift_rpm_lo;
    unsigned char steer_angle_deg;
    unsigned char steer_limit_deg;
    unsigned char front_brake_torque;
    unsigned char rear_brake_torque;
    unsigned char drag_coefficient;
    unsigned char handbrake_torque;
    unsigned char wheel_inertia_raw[2];
    unsigned char rim_inch[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char camber_f;
    unsigned char camber_r;
    unsigned char spring_f;
    unsigned char stabilizer_f;
    unsigned char k_bump_f;
    unsigned char unsprung_mass_f;
    unsigned char damper_f_bump_speed1;
    unsigned char damper_f_f1_bump;
    unsigned char damper_f_bump_speed2;
    unsigned char damper_f_f2_bump;
    unsigned char damper_f_rev_speed1;
    unsigned char damper_f_f1_rev;
    unsigned char damper_f_rev_speed2;
    unsigned char damper_f_f2_rev;
    unsigned char spring_r;
    unsigned char stabilizer_r;
    unsigned char k_bump_r;
    unsigned char unsprung_mass_r;
    unsigned char damper_r_bump_speed1;
    unsigned char damper_r_f1_bump;
    unsigned char damper_r_bump_speed2;
    unsigned char damper_r_f2_bump;
    unsigned char damper_r_rev_speed1;
    unsigned char damper_r_f1_rev;
    unsigned char damper_r_rev_speed2;
    unsigned char damper_r_f2_rev;
    unsigned char tire_grip_f;
    unsigned char tire_grip_r;
    unsigned char downforce_f;
    unsigned char downforce_r;
    unsigned char drivetrain;
    unsigned char drivetrain_drag_torque;
    unsigned char front_lateral_grip;
    unsigned char rear_lateral_grip;
    unsigned char front_slip_angle_count;
    unsigned char front_slip_angle_x[8];
    unsigned char front_slip_angle_grip[8];
    unsigned char rear_slip_angle_count;
    unsigned char rear_slip_angle_x[8];
    unsigned char rear_slip_angle_grip[8];
    unsigned char front_drive_slip_count;
    unsigned char front_drive_slip_x[6];
    unsigned char front_drive_grip_y[6];
    unsigned char front_drive_slip_z[6];
    unsigned char front_brake_slip_count;
    unsigned char front_brake_slip_x[6];
    unsigned char front_brake_grip_y[6];
    unsigned char front_brake_slip_z[6];
    unsigned char rear_drive_slip_count;
    unsigned char rear_drive_slip_x[6];
    unsigned char rear_drive_grip_y[6];
    unsigned char rear_drive_slip_z[6];
    unsigned char rear_brake_slip_count;
    unsigned char rear_brake_slip_x[6];
    unsigned char rear_brake_grip_y[6];
    unsigned char rear_brake_slip_z[6];
    unsigned char front_lateral_count;
    unsigned char front_lateral_speed[6];
    unsigned char front_lateral_force[6];
    unsigned char rear_lateral_count;
    unsigned char rear_lateral_speed[6];
    unsigned char rear_lateral_force[6];
    unsigned char ride_height_f;
    unsigned char ride_height_r;
    unsigned char steer_rate;
    unsigned char front_torque_split;
    unsigned char front_load_count;
    unsigned char front_load_x[4];
    unsigned char front_load_grip[4];
    unsigned char rear_load_count;
    unsigned char rear_load_x[4];
    unsigned char rear_load_grip[4];
    unsigned char front_camber_count;
    unsigned char front_camber_x[4];
    unsigned char front_camber_grip[4];
    unsigned char rear_camber_count;
    unsigned char rear_camber_x[4];
    unsigned char rear_camber_grip[4];
    unsigned short curve_torque[16];
    unsigned char front_drive_slip_w[6];
    unsigned char front_brake_slip_w[6];
    unsigned char rear_drive_slip_w[6];
    unsigned char rear_brake_slip_w[6];
    unsigned short engine_bank_id;
    CarSpecBoost boost[2];
    unsigned char tire_grip_mult_f;
    unsigned char tire_grip_mult_r;
    short exhaust_bank_id;
} CarSpec;

/* The torque curve and turbo boost: xs are revolutions per second in q12, ys torque.
   Each boost stage peaks at boost_rpm with boost_peak (q12) and falls off by boost_falloff
   times the square of the distance; boost_limit caps the total. */
typedef struct EngineCurve {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    int *x_ptr;
    int *y_ptr;
    int xs[16];
    int ys[16];
    unsigned short max_rpm;
    unsigned short min_rpm;
    int engine_brake_slope;
    short boost_rpm[2];
    short boost_peak[2];
    int boost_spool_rate[2];
    int boost_falloff[2];
    short boost_limit;
} EngineCurve;

/* Compact CarSpec layout view used when building transmission tables. */
typedef struct TransmissionCarSpec {
    unsigned char pad_2[0x18];
    short gear_ratios[8];
    short final_drive;
    unsigned char num_gears;
    unsigned char flywheel_inertia;
    unsigned char pad_3[5];
    unsigned char shift_rpm_hi;
    unsigned char pad_4[0x1f];
    unsigned char awd_type;
    unsigned char pad_5[0x0b];
    unsigned char shift_rpm_lo;
    unsigned char pad_6[6];
    unsigned char wheel_inertia_raw[2];
    unsigned char rim_inch[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char pad_7[0x1e];
    unsigned char drivetrain;
    unsigned char drivetrain_drag_torque;
    unsigned char pad_8[0x8d];
    unsigned char front_torque_split;
} TransmissionCarSpec;

void init_turbo_boost_curve(CarSpec *car, EngineCurve *eng, void *extra);
void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra);


typedef struct Damper {
    unsigned char f1_bump;
    unsigned char f1_rev;
    unsigned char f2_bump;
    unsigned char f2_rev;
} Damper;

extern void apply_game_mode_settings(void);
extern void compute_car_spec_summary(void *garage_car);
extern int engine_calc_boost_clamped(EngineCurve *eng, short rpm0, short rpm1);
extern void step_race_physics(void);

static __inline__ int *engine_turbo_scale_slot(int *slot)
{
    return slot;
}

#if GT_LOCALE_US
#define DYNO_CONVERT_TORQUE(tq_val) ((tq_val) = ((tq_val) * 72329) / 10000)
#else
#define DYNO_CONVERT_TORQUE(tq_val) ((void)(tq_val))
#endif

#endif
