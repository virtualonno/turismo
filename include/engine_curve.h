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
    unsigned char lead_header_padding[19];
    unsigned char min_rpm;
    unsigned char after_min_rpm_gap[6];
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
    unsigned char after_max_rpm_padding;
    unsigned char curve_rpm[16];
    unsigned char after_curve_rpm_gap[18];
    unsigned char curve_points;
    unsigned char before_suspension_gap[21];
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
    unsigned char before_ride_height_gap[140];
    unsigned char ride_height_f;
    unsigned char ride_height_r;
    unsigned char before_curve_torque_gap[38];
    unsigned short curve_torque[16];
    unsigned char before_engine_bank_gap[24];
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
    unsigned char pad_00[0x18];
    short gear_ratios[8];
    short final_drive;
    unsigned char num_gears;
    unsigned char flywheel_inertia;
    unsigned char pad_2c[5];
    unsigned char shift_rpm_hi;
    unsigned char pad_32[0x1f];
    unsigned char awd_type;
    unsigned char pad_52[0x0b];
    unsigned char shift_rpm_lo;
    unsigned char pad_5e[6];
    unsigned char wheel_inertia_raw[2];
    unsigned char rim_inch[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char pad_6c[0x1e];
    unsigned char drivetrain;
    unsigned char drivetrain_drag_torque;
    unsigned char pad_8c[0x8d];
    unsigned char front_torque_split;
} TransmissionCarSpec;

void init_turbo_boost_curve(CarSpec *car, EngineCurve *eng, void *extra);
void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra);

#endif
