#include "angle_delta.h"
#include "car_physics.h"
#include "gt_crt.h"
#include "gt_phys_math.h"
#include "input_stream.h"
#include "psx_hw.h"
#include "gtmain_internal.h"

extern char g_gtmain_car_slots[];
extern int g_gtmain_ai_rank_pace_table[7];
void race_standings_init(CarSlot *cars, int count);
void race_standings_update(CarSlot *cars, int count);

void init_race_cars(void)
{
    int i;
    race_timing_reset();
    car_collision_reset();
    race_standings_init((CarSlot *)(void *)g_gtmain_car_slots, g_gtmain_active_car_count);
    race_standings_update((CarSlot *)(void *)g_gtmain_car_slots, g_gtmain_active_car_count);
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        CarPhys *p = &((CarSlot *)(void *)g_gtmain_car_slots)[i].phys;
        p->idx = i;
        p->pit_entry_index = course_line_pit_entry(i);
        if (p->ai_pace_scale == -1) {
            p->ai_pace_scale = g_gtmain_ai_rank_pace_table[p->rank];
        }
    }
}

/* Tire temperature presets: the tune bytes (offset +9 in g_gtmain_boost_and_tire_tune_bytes)
   that the tire tables turn into temperature limits. */

enum {
    TIRE_HEAT_LEVEL_NORMAL = 1,
    TIRE_HEAT_LEVEL_FAST = 2
};

void set_tire_temperature_level(int level)
{
    switch (level) {
    case TIRE_HEAT_LEVEL_NORMAL:
        g_gtmain_boost_and_tire_tune_bytes[9 + 3] = 5;
        g_gtmain_boost_and_tire_tune_bytes[9 + 5] = 30;
        g_gtmain_boost_and_tire_tune_bytes[9 + 0] = 35;
        g_gtmain_boost_and_tire_tune_bytes[9 + 4] = 10;
        g_gtmain_boost_and_tire_tune_bytes[9 + 2] = 13;
        g_gtmain_boost_and_tire_tune_bytes[9 + 6] = 15;
        g_gtmain_boost_and_tire_tune_bytes[9 + 1] = 25;
        break;
    case TIRE_HEAT_LEVEL_FAST:
        g_gtmain_boost_and_tire_tune_bytes[9 + 3] = 3;
        g_gtmain_boost_and_tire_tune_bytes[9 + 5] = 15;
        g_gtmain_boost_and_tire_tune_bytes[9 + 0] = 18;
        g_gtmain_boost_and_tire_tune_bytes[9 + 4] = 10;
        g_gtmain_boost_and_tire_tune_bytes[9 + 2] = 13;
        g_gtmain_boost_and_tire_tune_bytes[9 + 6] = 15;
        g_gtmain_boost_and_tire_tune_bytes[9 + 1] = 25;
        break;
    default:
        g_gtmain_boost_and_tire_tune_bytes[9 + 3] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 5] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 0] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 4] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 2] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 6] = 0;
        g_gtmain_boost_and_tire_tune_bytes[9 + 1] = 0;
        break;
    }
}

/* Catch-up boost presets: the boost percentage and the gaps at which it starts and peaks. */

extern unsigned char g_gtmain_catchup_boost_cfg[];

enum {
    CATCHUP_BOOST_LOW = 1,
    CATCHUP_BOOST_HIGH = 2
};

void set_catchup_boost_level(int level)
{
    switch (level) {
    case CATCHUP_BOOST_LOW:
        g_gtmain_catchup_boost_cfg[0] = 15;
        g_gtmain_catchup_boost_cfg[1] = 20;
        g_gtmain_catchup_boost_cfg[2] = 100;
        break;
    case CATCHUP_BOOST_HIGH:
        g_gtmain_catchup_boost_cfg[0] = 20;
        g_gtmain_catchup_boost_cfg[1] = 10;
        g_gtmain_catchup_boost_cfg[2] = 20;
        break;
    default:
        g_gtmain_catchup_boost_cfg[0] = 0;
        g_gtmain_catchup_boost_cfg[1] = 0;
        g_gtmain_catchup_boost_cfg[2] = 0;
        break;
    }
}

/* Square of a speed, scaled as the aero routines scale it; nothing calls it. */
static int aero_speed_squared(int speed)
{
    int v;
    int sq;

    if (speed < 0) {
        v = 0 - speed;
    } else {
        v = speed;
    }
    v = v >> 5;
    sq = v * v;
    if (sq < 0) {
        sq += 0xfff;
    }
    return sq >> 0xc;
}

/* Aerodynamic drag: grows with the square of speed and opposes its sign. */

int calc_drag(CarCfg *cfg, int speed)
{
    int mag;
    int v;
    int prod;
    int sq;
    int fwd;
    int drag;
    int back;

    if (speed < 0) {
        mag = 0 - speed;
    } else {
        mag = speed;
    }
    v = mag >> 5;
    prod = v * v;
    if (prod < 0) {
        prod += 0xfff;
    }
    sq = prod >> 0xc;
    if (speed >= 0) {
        fwd = sq * cfg->drag_k;
        if (fwd < 0) {
            fwd += 0xfff;
        }
        drag = 0 - (fwd >> 0xc);
    } else {
        back = sq * cfg->drag_k;
        if (back < 0) {
            back += 0xfff;
        }
        drag = back >> 0xc;
    }
    return drag;
}

/* Aerodynamic downforce on the front and rear axles: grows with the square of speed. */

void calc_downforce(CarCfg *cfg, int speed, int *front, int *rear)
{
    int v;
    int prod;
    int k_front;
    int sq;
    int f;
    int r;

    if (speed < 0) {
        v = 0 - speed;
    } else {
        v = speed;
    }
    v = v >> 5;
    prod = v * v;
    if (prod < 0) {
        prod += 0xfff;
    }
    k_front = cfg->downforce_k_f;
    sq = prod >> 0xc;
    f = sq * k_front;
    if (f < 0) {
        f += 0xfff;
    }
    *front = f >> 0xc;
    r = sq * cfg->downforce_k_r;
    if (r < 0) {
        r += 0xfff;
    }
    *rear = r >> 0xc;
}

/* Packs the control record's throttle (low nibble) and brake (high nibble)
   into car->pedal_levels, each 0..15: an analog value's high byte capped at 15, or 15 when digital. */

struct CarPedalCtrl {
    unsigned short flags;
    short steer;
    short brake;
    short throttle;
};

static void car_set_pedal_levels(CarPhys *car, struct CarPedalCtrl *ctrl)
{
    int value;
    int level;

    car->pedal_levels = 0;
    if ((ctrl->flags & 2) == 0) {
        if (ctrl->throttle != 0) {
            car->pedal_levels = 0xf;
        }
    } else {
        value = (unsigned short)ctrl->throttle << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            car->pedal_levels |= level;
        }
    }
    if ((ctrl->flags & 4) == 0) {
        if (ctrl->brake != 0) {
            car->pedal_levels |= 0xf0;
        }
    } else {
        value = (unsigned short)ctrl->brake << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            car->pedal_levels |= level << 4;
        }
    }
}

static void car_set_ai_pedal_flags(CarPhys *car)
{
    int throttle_pedal;
    int brake_pedal;

    throttle_pedal = car->throttle_pedal;
    car->pedal_levels = 0;
    if (throttle_pedal != 0) {
        car->pedal_levels = 0xf;
    }
    brake_pedal = car->brake_pedal;
    if (brake_pedal != 0) {
        car->pedal_levels |= 0xf0;
    }
}

/* Clears a car's packed pedal levels (drive mode 4 in update_car_physics). */

static void car_clear_pedal_flags(CarPhys *car)
{
    car->pedal_levels = 0;
}

extern int g_gtmain_slipstream_min_drag_q12;

struct DecodedCarControls;
void decode_car_controls(struct DecodedCarControls *, PlayerPad *, int, struct InputStream *);
struct CarPedalCtrl;
void car_update_ai(CarPhys *car, int ctrl, int idx);
int curve_eval_i32(LinearCurve *c, int x);
void update_car_wheel_loads(CarSlot *cars, int count);
void car_update_time_step(CarPhys *car);
void car_cache_step_deltas(CarSlot *cars, int count);

static __inline__ int update_slipstream(CarPhys *phys)
{
    if (phys->slipstream_in != 0) {
        phys->slipstream += (phys->slipstream_in * (SCRATCH_STEP_TIME / 16)) / 4096;
        if (phys->slipstream > 4096) {
            phys->slipstream = 4096;
        }
    } else {
        phys->slipstream -= SCRATCH_STEP_TIME / 64;
        if (phys->slipstream < 0) {
            phys->slipstream = 0;
        }
    }
    return FMUL32(4096 - g_gtmain_slipstream_min_drag_q12, 4096 - phys->slipstream) + g_gtmain_slipstream_min_drag_q12;
}

void update_car_physics(CarSlot *cars, int count)
{
    union {
        struct CarPedalCtrl pedal;
        int raw[4];
    } ctrl_buf;
    int i;
    int flag;

    flag = start_countdown_seconds != 0;
    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys = &slot->phys;
        slot->phys.start_countdown_active = flag;
        if (slot->phys.impact_timer != 0) {
            slot->phys.impact_timer--;
        }
        if (phys->pit_stop_timer != 0) {
            phys->pit_stop_timer--;
        }
        if (phys->notice_timer != 0 && phys->notice_timer != 0xff) {
            phys->notice_timer--;
        }
        car_update_time_step(phys);
    }

    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys = &slot->phys;
        CarCfg *cfg = &slot->phys.cfg;
        int spd, q;

        SCRATCH_STEP_TIME = slot->phys.dt;
        spd = slot->phys.fwd_speed;
        if (spd < 0) {
            spd = -spd;
        }
        spd >>= 5;
        q = (spd * spd) / 4096;
        q = (update_slipstream(phys) * q) / 4096;
        phys->drag_force = (q * cfg->drag_k) / 4096;
        if (phys->fwd_speed >= 0) {
            phys->drag_force = -phys->drag_force;
        }
        phys->downforce_f = (q * cfg->downforce_k_f) / 4096;
        phys->downforce_r = (q * cfg->downforce_k_r) / 4096;
    }

    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys;
        slot->phys.full_throttle_torque = curve_eval_i32(&slot->phys.cfg.torque_curve, slot->phys.engine_speed);
        phys = &slot->phys;
        phys->engine_brake_torque = MUL_FX12(slot->phys.cfg.engine_brake_slope, slot->phys.engine_speed);
    }

    update_car_wheel_loads(cars, count);
    update_car_slip_angles(cars, count);

    for (i = 0; i < count; i++) {
        CarPhys *phys = &cars[i].phys;
        switch (cars[i].ctrl_type) {
        case CAR_CTRL_NONE:
            crt_memset(&ctrl_buf, 0, 12);
            break;
        case CAR_CTRL_PLAYER1:
            decode_car_controls((struct DecodedCarControls *)&ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state, CTRL_STREAM_RECORD_B, cars[i].input);
            break;
        case CAR_CTRL_PLAYER2:
            decode_car_controls((struct DecodedCarControls *)&ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state + 2, CTRL_STREAM_RECORD_A, cars[i].input);
            break;
        case CAR_CTRL_REPLAY_ONCE:
            if (input_stream_ended(cars[i].input) != 0) {
                cars[i].flags &= ~1;
                break;
            }
            /* fall through */
        case CAR_CTRL_REPLAY:
            decode_car_controls((struct DecodedCarControls *)&ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state + 1, CTRL_STREAM_PLAY, cars[i].input);
            break;
        }
        SCRATCH_STEP_TIME = phys->dt;
        switch (phys->state) {
        case CAR_PHYS_PLAYER:
            if (phys->drive_mode == DRIVE_RACE || phys->pit_stop_timer != 0) {
                car_update_player_controls(phys, (struct CarControllerInput *)&ctrl_buf, i);
            } else {
                car_update_ai(phys, (int)&ctrl_buf, i);
            }
            car_set_pedal_levels(phys, &ctrl_buf.pedal);
            break;
        case CAR_PHYS_AI:
            car_update_ai(phys, 0, i);
            car_set_ai_pedal_flags(phys);
            break;
        case CAR_PHYS_INACTIVE:
            car_clear_pedal_flags(phys);
            break;
        }
    }

    step_car_dynamics(cars, count);
    car_cache_step_deltas(cars, count);
}

/* Sets the car body's position and pitch/roll basis from its four wheels'
 * ground heights. */

void car_update_body_pose(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    int z_l, z_r, fz;

    z_l = car->w[0].ground_height + FMUL32(car->w[2].ground_height - car->w[0].ground_height, cfg->rear_weight_ratio);
    z_r = car->w[1].ground_height + FMUL32(car->w[3].ground_height - car->w[1].ground_height, cfg->rear_weight_ratio);

    car->body_pos[0] = car->pos[0];
    car->body_pos[1] = car->pos[1];
    fz = car->w[0].ground_height + car->w[1].ground_height;
    car->body_pos[2] = (z_l + z_r) / 2;

    car->ground_pitch = atan2_long((fz - (car->w[2].ground_height + car->w[3].ground_height)) / 2, cfg->wheelbase);
    car->ground_roll = atan2_long(z_l - z_r, cfg->mean_track);
    build_euler_basis(car->body_axis_x, car->body_axis_y, car->body_axis_z, car->ground_pitch, car->ground_roll, car->yaw);
}

extern const int k_gtmain_yaw_spring_stiffness_tbl[7];

void update_car_suspensions(CarSlot *cars, int count);
void car_update_feedback(CarPhys *car);
void car_update_local_velocities(CarSlot *cars, int count);

void update_car_body_poses(CarSlot *cars, int count)
{
    int i;

    if (start_countdown_seconds == 0) {
        update_car_suspensions(cars, count);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        PHYS_SCRATCH->step_time = sub->dt;
        car_update_feedback(sub);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        int idx = *(unsigned char *)g_gtmain_ai_steer_gain_index;
        int diff = angle_delta(sub->yaw, sub->body_yaw);
        int spring_term = (diff * k_gtmain_yaw_spring_stiffness_tbl[idx]) / 4096;
        int damp_term = sub->body_yaw_vel;
        int a, b;

        damp_term *= (k_gtmain_yaw_spring_stiffness_tbl + 3)[idx];
        if (damp_term < 0) {
            damp_term += 4095;
        }
        a = spring_term - (damp_term >> 12);
        a *= PHYS_SCRATCH->step_time;
        if (a < 0) {
            a += 65535;
        }
        sub->body_yaw_vel += a >> 16;

        b = sub->body_yaw_vel;
        b *= PHYS_SCRATCH->step_time;
        if (b < 0) {
            b += 65535;
        }
        sub->body_yaw += b >> 16;
        sub->body_yaw = wrap_angle(sub->body_yaw);
        sub->body_yaw_delta = angle_delta(sub->yaw, sub->body_yaw);
    }

    for (i = 0; i < count; i++) {
        update_wheel_offsets(&cars[i].phys);
    }

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        build_euler_basis(sub->axis_x, sub->axis_y, sub->axis_z, sub->pitch, sub->roll, sub->yaw);
    }

    {
        int j;
        for (j = 0; j < count; j++) {
            CarPhys *sub = &cars[j].phys;
            CarCfg *cfg = &sub->cfg;
            int z_l, z_r, fz, a, b;

            a = sub->w[2].ground_height - sub->w[0].ground_height;
            a *= cfg->rear_weight_ratio;
            if (a < 0) {
                a += 4095;
            }
            z_l = (a >> 12) + sub->w[0].ground_height;

            b = sub->w[3].ground_height - sub->w[1].ground_height;
            b *= cfg->rear_weight_ratio;
            if (b < 0) {
                b += 4095;
            }
            z_r = (b >> 12) + sub->w[1].ground_height;

            sub->body_pos[0] = sub->pos[0];
            sub->body_pos[1] = sub->pos[1];
            fz = sub->w[0].ground_height + sub->w[1].ground_height;
            sub->body_pos[2] = (z_l + z_r) / 2;

            sub->ground_pitch = atan2_long((fz - (sub->w[2].ground_height + sub->w[3].ground_height)) / 2, cfg->wheelbase);
            sub->ground_roll = atan2_long(z_l - z_r, cfg->mean_track);
            build_euler_basis(sub->body_axis_x, sub->body_axis_y, sub->body_axis_z, sub->ground_pitch, sub->ground_roll, sub->yaw);
        }
    }

    car_update_local_velocities(cars, count);
}

/* Yaw spring stiffness and overlapping damping gain lookup tables. */

const int k_gtmain_yaw_spring_stiffness_tbl[7] = {
    0x3c000, 0x1e000, 0xa000, 0xa000, 0xa000, 0x5000, 0,
};
