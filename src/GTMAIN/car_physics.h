/* Per-car physics state and suspension parameters. */
#ifndef GTMAIN_CAR_PHYSICS_H
#define GTMAIN_CAR_PHYSICS_H

#include "gt_config.h"
#include "hw/psx_hw.h"
#include "ai_params.h"
#include "camera_path.h"
#include "car_pose.h"
#include "audio/gt_sound.h"
#include "ctrl_stream.h"
#include "tachometer.h"
#include "math/math_decls.h"


typedef struct {
    unsigned char grounded;
    unsigned char smoke;        /* 0x80 and above puts out a smoke particle */
    unsigned char skid_volume;
    signed char long_slip;      /* the axle's slip / 32, -128..127 */
    short comp;
    short spin_angle;           /* 0..4095 a turn */
    short offset_x;
    short offset_y;
    short offset_z;
    short ride_offset;
    int ground_height;
    int force_total;
    int grip_load;              /* load curve * camber roll * surface grip */
    int effective_load;         /* vertical load scaled by tire temperature grip */
    short spin_slip;            /* longitudinal slip magnitude for tire heat */
    short lat_slip;             /* lateral slip magnitude for tire heat */
    int temperature;
    short grip;
    unsigned char heat;
    signed char temperature_index;
    unsigned char surface;
    unsigned char surface_detail;
    short ripple_amp;
    short slip;
    short lateral_slip_limit;
    short ripple_height;
    short smoke_timer;
    int comp_vel;
    int spring_f;
    int damper_f;
} WheelPhys;

typedef struct {
    short min_comp;
    short max_comp;
    short ride_offset;
    short static_comp;
    int k_spring;
    int d_neg_speed1;
    int d_pos_speed1;
    int d_neg_force1;
    int d_pos_force1;
    int d_neg_slope1;
    int d_pos_slope1;
    int d_neg_speed2;
    int d_pos_speed2;
    int d_neg_force2;
    int d_pos_force2;
    int d_neg_slope2;
    int d_pos_slope2;
    int arb_k;
    int k_bump;
    int unsprung_mass;
    int preload;
} SuspSpec;

/* A piecewise-linear curve of count points, read by curve_eval_i32. */

typedef struct {
    /* the body's footprint: lengths ahead of and behind pos, full width */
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
    short front_half_track;
    short rear_half_track;
    unsigned char physics_mode;
    short cg_track_ratio;       /* lateral load transfer ratio (CG height / track) */
    short cg_wheelbase_ratio;   /* longitudinal load transfer ratio (CG height / wheelbase) */
    short ride_height;
    short ride_height_f;
    short ride_height_r;
    int mass;
    int inv_mass;
    int inv_sprung_mass;
    short steer_angle;
    short steer_rate_limit;
    unsigned char steer_curve[0x24];
    short max_steer;
    short steer_rate;
    int inv_yaw_inertia;
    int pitch_lever_inv_inertia_f; /* front wheelbase arm / pitch inertia */
    int pitch_lever_inv_inertia_r; /* rear wheelbase arm / pitch inertia */
    int roll_lever_inv_inertia_f;  /* front half-track / roll inertia */
    int roll_lever_inv_inertia_r;  /* rear half-track / roll inertia */
    LinearCurve torque_curve;
    int torque_curve_rps[16];
    int torque_curve_values[16];
    unsigned short rev_limit;   /* rpm */
    unsigned short idle_rpm;
    int engine_brake_slope;
    short boost_rpm[2];
    short turbo_center[2];
    int turbo_spool_rate[2];
    int turbo_scale[2];
    short has_turbo;
    SuspSpec susp_f;
    SuspSpec susp_r;
    int top_speed;
    unsigned char slip_angle_curve_f[0x2c];
    unsigned char slip_angle_curve_r[0x2c];
    unsigned char long_slip_curve_f[0x3c];
    /* the slip at which each axle's grip curve peaks, driving (read by
     * car_apply_tcs) and braking (car_apply_abs); from car_build_tire_curves */
    short drive_peak_slip_f;
    short brake_peak_slip_f;
    unsigned char long_slip_curve_r[0x3c];
    short drive_peak_slip_r;
    short brake_peak_slip_r;
    unsigned char lateral_slip_limit_curve_f[0x24];
    unsigned char lateral_slip_limit_curve_r[0x24];
    /* tyre curves per axle: lateral force against side speed, and its
     * scale against wheel slip */
    unsigned char lat_scale_curve_f[0x304 - 0x2e0];
    unsigned char lat_scale_curve_r[0x328 - 0x304];
    int peak_grip_accel;        /* average front/rear tire grip * g (q12) */
    int peak_lat_grip_accel;    /* lateral grip coefficient * g (q12) */
    unsigned char lat_curve_f[0x35c - 0x330];
    unsigned char lat_curve_r[0x388 - 0x35c];
    unsigned char load_grip_curve_f[0x2c];
    unsigned char load_grip_curve_r[0x2c];
    unsigned char camber_grip_curve_f[0x1c];
    unsigned char camber_grip_curve_r[0x1c];
    int axle_midpoint_offset;
    short camber_f;
    short camber_r;
    unsigned char drivetrain;
    unsigned char transmission;
    unsigned char gear_count;
    unsigned char auto_clutch_flag;
    int vcd_ratio;
    unsigned short clutch_rpm;
    unsigned short max_shift_rpm;
    unsigned short gear_shift_up[6];    /* rpm to shift up from gear i + 1 */
    unsigned short gear_shift_down[6];  /* rpm to shift down from gear i + 2 */
    int total_ratio[8];                /* indexed by gear */
    int gear_ratio[8];          /* [0] reverse */
    short tire_radius[2];       /* per axle */
    short inv_tire_radius[2];   /* per axle */
    short tire_width_m[2];
    int clutch_k;
    short clutch_t3;
    short clutch_t2;
    short wheel_inertia[2];              /* per axle */
    int inv_inertia[8];                /* indexed by gear */
    short inertia_f;
    short inertia_r;
    int brake_torque_f;
    int brake_torque_r;
    int handbrake_torque_r;
    int inv_brake_decel;
    int front_abs_gain;
    int rear_abs_gain;
    int total_weight;
    int front_sprung_weight;
    int rear_sprung_weight;     /* also tire wear load bias */
    int drag_k;
    int downforce_k_f;
    int downforce_k_r;
    short front_lateral_heat_gain;
    short rear_lateral_heat_gain;
    short front_spin_heat_gain;
    short rear_spin_heat_gain;
} CarCfg;

/* CarCfg's drive type, built by car_build_transmission from the car's FR,
 * FF or 4WD layout; it picks the driven axle and the wheels watched for spin. */
enum Drivetrain {
    DRIVETRAIN_REAR,            /* FR and MR */
    DRIVETRAIN_FRONT,           /* FF */
    DRIVETRAIN_4WD_FRONT,
    DRIVETRAIN_4WD,
    DRIVETRAIN_4WD_REAR
};

typedef struct {
    int x, z;
} CarEdgePoint;

/* CarPhys.drive_mode: who drives the car and toward which line. */
enum DriveMode {
    DRIVE_RACE,      /* racing: a player's car takes pad input */
    DRIVE_FINISHED,
    DRIVE_PIT_IN,
    DRIVE_PIT_STOP,
    DRIVE_PIT_OUT,
    DRIVE_MODE_5,
    DRIVE_MODE_6,
    DRIVE_STOPPED
};

/* CarPhys.state: simulation control path for a car slot. */
enum {
    CAR_PHYS_PLAYER = 0,
    CAR_PHYS_AI = 2,
    CAR_PHYS_INACTIVE = 4
};

enum {
    CAR_AI_RECOVERY_NONE = 0,
    CAR_BLOWOFF_READY = -1,
    CAR_CLUTCH_ENGAGED = 1
};

/* g_gtmain_ai_rubberband_mode: how AI catch-up adjusts speed or pace scale. */
enum AiRubberbandMode {
    AI_RUBBERBAND_GRIP,
    AI_RUBBERBAND_SPEED_SCALE,
    AI_RUBBERBAND_SPEED_OFFSET
};

typedef struct CarPhys {
    unsigned char idx;
    signed char hit_response;
    unsigned short impact_peak; /* the largest impact while the hit timer runs */
    int dt;
    int inv_dt;
    unsigned short pit_stop_timer;
    short steer_angle;
    short throttle_pedal;
    short throttle;             /* throttle_pedal after traction control */
    short brake_pedal;
    short brake_front;          /* front brake force after ABS (0..4096) */
    short brake_rear;           /* rear brake force after ABS (0..4096) */
    short steer_vel;            /* steering input velocity (car_apply_player_input) */
    int unused_input_word;      /* cleared in car_reset; nothing reads it */
    unsigned char gear;
    unsigned char track_hit;
    short impact_timer;
    short speedometer;          /* km/h, mph in North America */
    short rpm;
    short body_yaw_delta;
    short impact;
    int lap_start_time;
    unsigned short spool_peak;  /* higher of the two turbo spools */
    short blowoff_state;        /* turbo blow-off trigger (-1 ready, 0 armed, >0 boost) */
    short steer_limit_left;     /* dynamic negative steering clamp */
    short steer_limit_right;    /* dynamic positive steering clamp */
    short lap;
    unsigned char flags_3a;
    unsigned char next_gap_point;
    /* Physics coordinates put height in the third component. */
    int pos[3];
    short axis_x[3];
    unsigned char pad_0[2];
    short axis_y[3];
    short axis_y_align;
    short axis_z[3];
    unsigned char pad_1[2];
    int body_pos[3];
    short body_axis_x[3];
    short body_axis_x_align;
    short body_axis_y[3];
    short body_axis_y_align;
    short body_axis_z[3];
    short body_axis_z_align;
    WheelPhys w[4];
    CarCfg cfg;
    short body_yaw;
    short body_yaw_vel;
    int full_throttle_torque;
    int engine_brake_torque;
    unsigned char start_countdown_active;
    signed char state;
    signed char airborne;
    unsigned char clutch_state;
    short handbrake;
    unsigned char ground_mask;
    signed char pit_entry_index;
    unsigned char drive_mode;
    signed char rank;
    unsigned char collision_flags;
    unsigned char shift_lock;
    short ai_pace_scale;
    short mass;
    short ai_speed_catchup;
    unsigned char hit_edge;
    unsigned char start_rev_on; /* grid rev-hold hysteresis flag in car_start_throttle */
    AiParams *ai_params;
    int vel[3];
    int fwd_speed;
    int side_speed;
    int axle_fwd_speed[2];
    short slip_angle[2];        /* per axle, from car_calc_slip_angles */
    int front_cornering_force;
    int rear_cornering_force;
    int lat_force[2];           /* per axle, from car_calc_lateral_forces */
    int front_drive_force;
    int rear_drive_force;
    int front_resist_force;
    int rear_resist_force;
    short slip_weight[2];       /* 0 at low speed .. 4096 */
    unsigned char ai_recovery_state;
    unsigned char next_checkpoint;
    unsigned char vibration_level; /* the pad's vibration strength, 0..255 */
    unsigned char vibration_on;
    unsigned char axle_flags[2];
    short pitch;
    short roll;
    short yaw;
    int yaw_vel;
    int pitch_vel;
    int roll_vel;
    int course_dist;
    int lane_blocked;           /* nonzero when AI should consider changing racing line */
    signed char lane_clear[8];  /* per-sector obstacle flags checked by AI lane logic */
    short slipstream_in;
    short slipstream;
    union {
        CarEdgePoint pt[2][4];
        int xy[2][4][2];
    } edge;
    int engine_speed;           /* revolutions a second, 1/4096 */
    int course_sector;
    short drag_force;
    unsigned short brake_grip_ratio; /* tire grip vs brake decel ratio (q12, max 4096) */
    short ground_pitch;
    short ground_roll;
    int downforce_f;
    int downforce_r;
    unsigned char line;
    unsigned char line_seg;
    unsigned char line_speed_mode;
    unsigned char next_segment_type;
    int segment_speed;
    int next_segment_speed;
    int lon_accel;
    int lat_accel;
    int axle_side_speed[2];     /* side_speed corrected for yaw_vel at each axle */
    int collision_lon_force;
    int collision_lat_force;
    int lon_force_total;
    short boost_ratio;          /* turbo boost ratio (q12) */
    short boost;                /* current turbo boost output */
    short spool[2];             /* per-turbine spool rpm */
    unsigned char finished;
    unsigned char edge_side;
    unsigned char rev_limiter_active;
    unsigned char collision_disabled;
    unsigned char notice;
    unsigned char notice_timer;
    unsigned char pedal_levels;
    unsigned char pit_speed_limited;
    unsigned int travel;        /* speed and dust levels over time, saturating; nothing reads it */
    short hit_normal[2];        /* [0] = z (nz), [1] = x (nx) */
    int external_force[2];      /* world-space external force integrated in car_integrate_world_velocity */
} CarPhys;

/* What drives a car: its own pad's input, recorded into the slot's input
 * stream, or the stream played back. */
enum CarCtrl {
    CAR_CTRL_NONE = 0,          /* no input */
    CAR_CTRL_PLAYER1 = 2,
    CAR_CTRL_PLAYER2 = 3,
    CAR_CTRL_REPLAY = 5,
    CAR_CTRL_REPLAY_ONCE = 6    /* at the stream's end, clears flags bit 0 */
};

typedef struct {
    Vec3i pos;                  /* the wheel's world position */
    SVECTOR offset;             /* suspension offset vector */
    short radius;
    short width_over_radius;    /* Q12 */
} WheelPlacement;

typedef struct CarSlot {
    struct CarSlot *render_next; /* the next car out from the camera, from sort_car_by_camera_distance */
    struct CarSlot *race_next;  /* the race order list, leader first */
    struct CarSlot *next;       /* the championship standings list */
    int flags;
    short entry;                /* index of the car's race entry */
    int track_pos;
    short ctrl_type;
    short driver; /* 0 computer, 1 and 2 the players, 3 the ghost */
    struct InputStream *input;
    unsigned int finish_time;   /* -1 until the car finishes */
    unsigned short race_place;  /* 0 for the winner */
    unsigned short champ_points;
    CarPhys phys;
    WheelPlacement wheel_place[4];
    struct EngineSoundState engine[2]; /* 0x848, 0x870 (two 0x28-byte engine sound states) */
    unsigned int camera_dist;  /* approximate distance from the active camera */
    int camera_scale;          /* 0x80000 (0x18000 for the computer's and the ghost's cars outside
                                  replays) over camera_dist / 0x10000 + 1, at most 0x4000 */
    int camera_delta[3];       /* pose[0].pos less the active camera's position */
    signed char skid_voice_handle;
    signed char turbo_voice_handle;
    unsigned short skid_volume_sum;
    short camera_visibility;
    RenderPose pose[2];        /* [0] chassis pose (0x8b4), [1] body pose (0x8dc) */
    Vec3i old_pos;
    Vec3i delta;               /* 0x910: frame-to-frame render position delta */
    int car_index;
    struct CarSlotData *data;
    unsigned short clut;
    unsigned short tpage;
    Tachometer tach;            /* tachometer state */
} CarSlot;

struct CarSlotPair {
    CarSlot s[2];
};

/* The physics step time, kept in the scratchpad's first word. */
#define SCRATCH_STEP_TIME (*(int *)PSX_SCRATCHPAD_ADDR)

typedef struct {
    int wheel_speed;
    int drive;
    int brake;
    int drive_force;
    int brake_force;
    signed char dir;
    signed char sign;
    short after_sign_align;
    short slip;
    short grip_coeff;
} CarScratchAxle;

/* A car's working values in the scratchpad during a physics step. */
typedef struct {
    CarScratchAxle axle[2];
    int rpm_copy;
    int gear_rpm;
    short steer_sin;            /* of the front wheels' steering angle */
    short steer_cos;
    int inv_inertia;
    int saved_speed;
    int ref_speed;
    int drag;
} CarScratch;

/* Per-car shift and clutch control bytes in the scratchpad. */
typedef struct {
    signed char reverse_cmd;    /* nonzero asks for reverse (gear 0) */
    unsigned char clutch_cmd;   /* 1 engages clutch in car_calc_drivetrain */
    signed char shift_cmd;      /* manual shift input: >0 up, <0 down */
    unsigned char pad_2[1];
} CarCtrlScratch;

/* The scratchpad (0x1f800000) during a physics step. */
typedef struct {
    int step_time;
    CarScratch car[6];
    CarCtrlScratch ctrl[6];     /* each car's control bytes for car_select_gear / car_calc_drivetrain */
} PhysScratch;

#define PHYS_SCRATCH ((PhysScratch *)PSX_SCRATCHPAD_ADDR)

#define DIV4096(x) ({ int _t = (x); if (_t < 0) _t += 4095; _t >> 12; })
#define MUL_FX12(a, b) ({ long long _p_mfx12 = (long long)(a) * (b); if (_p_mfx12 < 0) _p_mfx12 += 4095; (int)(_p_mfx12 >> 12); })
#define MUL_FX16(a, b) ({ long long _p_mfx16 = (long long)(a) * (b); if (_p_mfx16 < 0) _p_mfx16 += 65535; (int)(_p_mfx16 >> 16); })

void car_reset_wheels(CarPhys *car);
void car_reset_tires(CarPhys *car);
int car_place(CarPhys *car, int sector, int x, int z, int sin, int cos);
void car_init(CarPhys *car, const void *spec, int sector, int x, int z,
              int sin, int cos, int control_mode, int transmission_mode,
              int collision_disabled, int physics_mode);
int calc_drag(CarCfg *cfg, int speed);
void calc_downforce(CarCfg *cfg, int speed, int *front, int *rear);
void update_wheel_offsets(CarPhys *car);
int car_apply_body_height_floor(CarPhys *car, int offset);
int solve_wheel_suspension(CarPhys *car, WheelPhys *wheel, int comp,
                          SuspSpec *spec, int *air_count);
void step_car_dynamics(CarSlot *cars, int count);

#if GT_LOCALE_EU
#define CAR_SELECT_GEAR_PARAMS CarPhys *car, signed char *ctrl, int hold_shift
#else
#define CAR_SELECT_GEAR_PARAMS CarPhys *car, signed char *ctrl
#endif
int car_select_gear(CAR_SELECT_GEAR_PARAMS);
void update_car_physics(CarSlot *cars, int count);
void car_collision_resolve(CarSlot *cars, int count);
void car_wall_hit_response(CarPhys *car);
/* car_advance_check_wall's mode: the car's own step, the slide along a wall
 * after a hit, or a push apart from another car. */
enum { ADVANCE_STEP, ADVANCE_SLIDE, ADVANCE_PUSH };
int car_advance_check_wall(CarPhys *car, int *delta, int *out_remaining, int mode);
void update_car_collisions(CarSlot *entries, int count);
void for_each_car(void (*player1)(CarSlot *), void (*player2)(CarSlot *), void (*other)(CarSlot *));

#endif
