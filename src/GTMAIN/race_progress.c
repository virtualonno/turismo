#include "car_physics.h"
#include "course_data.h"
#include "game_mode.h"
#include "race_ctrl.h"
#include "race_gap.h"
#include "race_setup.h"
#include "race_timing.h"
#include "region.h"
#include "track_node.h"
#include "gtmain_internal.h"

/* License test control: the test's mode, target and limit, and its result time. */

enum {
    RACE_CTRL_MODE_STOP_ZONE = 1,
    RACE_CTRL_MODE_SPLIT_TIME = 2,
    RACE_CTRL_MODE_BEST_LAP = 3,
    RACE_CTRL_MODE_TARGET_LAP = 4
};

int race_ctrl_init(int mode, CarPhys *car, int target, int limit)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_RESET;
    g_gtmain_race_ctrl_state.mode = mode;
    g_gtmain_race_ctrl_state.target = target;
    g_gtmain_race_ctrl_state.limit = limit;
    g_gtmain_race_ctrl_state.time = 0x157529ff;
    if (mode == RACE_CTRL_MODE_TARGET_LAP) {
        int dist = oval_track_distance(car->pos);
        car->course_dist = dist;
        if (dist <= 0x3dffff) {
            car->lap = 1;
        }
    }
    return 0;
}

void race_ctrl_record_split_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        break;
    }
}

void race_ctrl_record_lap_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        break;
    }
}

void race_ctrl_record_target_time(int lap, int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case RACE_CTRL_MODE_STOP_ZONE:
        break;
    case RACE_CTRL_MODE_SPLIT_TIME:
        break;
    case RACE_CTRL_MODE_BEST_LAP:
        break;
    case RACE_CTRL_MODE_TARGET_LAP:
        if (g_gtmain_race_ctrl_state.target == lap) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    }
}

int car_count_offtrack_wheels(CarPhys *car)
{
    int i = 0;
    int cnt = 0;
    for (; i < 4; i++) {
        if (car->w[i].surface >= 2) {
            cnt++;
        }
    }
    return cnt;
}

/* Measures how far along the course a car's four corners reach: the least and
 * greatest course distance, each taken within half a lap of the car's sector. */

void car_corner_course_span(CarPhys *car, int *out_min, int *out_max)
{
    int min = 0x7fffffff;
    int max = (int)0x80000001;
    int lap = *g_gtmain_track_nodes_ptr;
    int half = lap / 2;
    int i;
    int point[3];

    for (i = 0; i < 4; i++) {
        /* byte-offset row pointer preserves shift-add address arithmetic */
        CarPhys *row = (CarPhys *)((char *)car + ((i << 3) + (car->edge_side << 5)));
        int dist;
        point[0] = row->edge.pt[0][0].x << 4;
        point[1] = car->pos[2] << 4;
        point[2] = row->edge.pt[0][0].z << 4;
        dist = course_distance(car->course_sector, point);
        if (dist > half)
            dist -= lap;
        if (dist < min)
            min = dist;
        if (dist > max)
            max = dist;
    }
    *out_min = min;
    *out_max = max;
}

struct CarPhys;
int car_set_drive_mode(struct CarPhys *car, int mode);

void race_ctrl_abort(int car)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_ABORTED;
    car_set_drive_mode((struct CarPhys *)car, DRIVE_MODE_5);
}

enum {
    RC_FIN_MODE_LAPS = 3,
    RC_FIN_MODE_SECTORS = 4
};

void race_ctrl_finish(int car)
{
    int mode;
    g_gtmain_race_ctrl_state.state = RACE_CTRL_FINISHED;
    switch (g_gtmain_race_ctrl_state.mode) {
    case RC_FIN_MODE_LAPS:
        mode = DRIVE_FINISHED;
        break;
    case RC_FIN_MODE_SECTORS:
        mode = DRIVE_MODE_6;
        break;
    default:
        mode = DRIVE_MODE_5;
        break;
    }
    car_set_drive_mode(car, mode);
}

/* License test checks: whether the car has passed, failed or is still running its test, and the
   race timing reset. */

enum {
    RC_CHK_MODE_STOP_ZONE = 1,
    RC_CHK_MODE_GAP_POINT = 2,
    RC_CHK_MODE_LAPS = 3,
    RC_CHK_MODE_SECTORS = 4
};

extern int g_gtmain_gap_sector_times[8][6];
extern int g_gtmain_gap_sector_lap_prio[8];

struct OfftrackWheelCar;


int race_ctrl_check_car(CarPhys *car)
{
    int offtrack;
    int rear;
    int front;
    int vx;
    int vy;
    int vz;
    int swap;
    int speed;
    int bonus;

    if (g_gtmain_race_ctrl_state.state == RACE_CTRL_ABORTED) {
        return 0;
    }
    if (g_gtmain_race_ctrl_state.state == RACE_CTRL_FINISHED) {
        return 0;
    }

    offtrack = car_count_offtrack_wheels((struct OfftrackWheelCar *)car);
    if (offtrack == 4) {
        race_ctrl_abort((int)car);
        return 4;
    }
    if (car->impact > 0x400) {
        race_ctrl_abort((int)car);
        return 5;
    }
    switch (g_gtmain_race_ctrl_state.mode) {
    case RC_CHK_MODE_STOP_ZONE:
        car_corner_course_span(car, &rear, &front);
        if (front > g_gtmain_race_ctrl_state.limit) {
            race_ctrl_abort((int)car);
            return 3;
        }
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (g_gtmain_race_ctrl_state.target > rear) {
            return 0;
        }
        vx = -car->vel[0];
        vy = -car->vel[1];
        vz = -car->vel[2];
        if (vx < 0) vx = -vx;
        if (vy < 0) vy = -vy;
        if (vz < 0) vz = -vz;
        if (vx < vy) { swap = vx; vx = vy; vy = swap; }
        if (vx < vz) { swap = vx; vx = vz; vz = swap; }
        speed = vx + ((vy + vz) >> 2);
        if (speed >= 0x472) {
            return 0;
        }
        if (offtrack != 0) {
            race_ctrl_abort((int)car);
            return 4;
        }
#ifdef VERSION_EU
        if (frame_rate_mode == 1) {
            bonus = (speed * 20) / 0x472;
        } else {
            bonus = (speed * 40) / 0x472;
        }
        race_ctrl_finish((int)car);
        g_gtmain_race_ctrl_state.time = (bonus + g_gtmain_race_clock_ticks) - car->lap_start_time;
#else
        if (frame_rate_mode == 1) {
            bonus = (speed * 50) / 0x472;
        } else {
            bonus = (speed * 100) / 0x472;
        }
        race_ctrl_finish((int)car);
        g_gtmain_race_ctrl_state.time = (unsigned int)(bonus + g_gtmain_race_clock_ticks) / 3 - car->lap_start_time;
#endif
        return 1;
    case RC_CHK_MODE_GAP_POINT:
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (car->next_gap_point != 1) {
            return 0;
        }
        race_ctrl_finish((int)car);
        return 1;
    case RC_CHK_MODE_LAPS:
    case RC_CHK_MODE_SECTORS:
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (car->lap <= g_gtmain_race_ctrl_state.target) {
            return 0;
        }
        race_ctrl_finish((int)car);
        return 1;
    default:
        return 0;
    }
}

void race_timing_reset(void)
{
    int i, j;
    g_gtmain_race_clock_ticks = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
#ifdef VERSION_EU
            g_gtmain_gap_sector_times[i][j] = 0x157529ff;
#else
            g_gtmain_gap_sector_times[i][j] = 0x405f7dfd;
#endif
        }
        g_gtmain_gap_sector_lap_prio[i] = -1;
        g_gtmain_gap_sector_write_cnt[i] = 0;
        g_gtmain_gap_sector_read_idx[i] = 0;
    }
}

/* Lap timing: a car's lap-line, gap-point and distance-checkpoint crossings, and the
   per-gap-point table of crossing times of the cars on the leading lap. */


extern int g_gtmain_gap_sector_lap_prio[8], g_gtmain_gap_sector_write_cnt[8], g_gtmain_gap_sector_read_idx[8];
extern int g_gtmain_gap_sector_times[8][6], g_gtmain_gap_sector_car_ids[8][6];
void race_on_sector_delta_noop();

void race_record_gap_crossing(CarPhys *car, int lap, int gap, unsigned int time, int delta, int car_id)
{
    int pos, i;

    if (g_gtmain_gap_sector_lap_prio[gap] < lap) {
        g_gtmain_gap_sector_lap_prio[gap] = lap;
        g_gtmain_gap_sector_write_cnt[gap] = 1;
        g_gtmain_gap_sector_read_idx[gap] = 0;
        g_gtmain_gap_sector_times[gap][0] = time;
        g_gtmain_gap_sector_car_ids[gap][0] = car_id;
    } else if (lap == g_gtmain_gap_sector_lap_prio[gap]) {
        if (g_gtmain_gap_sector_write_cnt[gap] == g_gtmain_gap_sector_read_idx[gap]) {
            pos = g_gtmain_gap_sector_write_cnt[gap];
        } else {
            for (i = g_gtmain_gap_sector_write_cnt[gap]; g_gtmain_gap_sector_read_idx[gap] < (pos = i); i = pos) {
                if (time >= (unsigned int)g_gtmain_gap_sector_times[gap][i - 1])
                    break;
                pos = i - 1;
            }
            for (i = g_gtmain_gap_sector_write_cnt[gap]; i > pos; --i)
                g_gtmain_gap_sector_times[gap][i] = g_gtmain_gap_sector_times[gap][i - 1];
        }
        g_gtmain_gap_sector_times[gap][pos] = time;
        g_gtmain_gap_sector_car_ids[gap][pos] = car_id;
        ++g_gtmain_gap_sector_write_cnt[gap];
#if !defined(VERSION_US) && !defined(VERSION_EU)
    } else {
        race_on_sector_delta_noop(car_id, g_gtmain_gap_sector_lap_prio[gap] - lap);
#endif
    }
}

extern unsigned char g_gtmain_lap_record_enable;
extern unsigned char g_gtmain_distance_checkpoint_enable;
extern int g_gtmain_race_clock_ticks;
extern int frame_rate_mode;
extern int *g_gtmain_track_nodes_ptr;
extern unsigned char g_gtmain_active_event_kind;
void record_distance_checkpoint(int player, int index, int value);
void record_lap(int car, int lap, int race_time, int lap_time);
#if !defined(VERSION_US) && !defined(VERSION_EU)
void race_on_lap_split_noop();
#endif

/* Times the car's crossings between course distance prev_dist and car->course_dist;
   returns 1 while the car runs backwards. flags_3a bit 1: behind the lap line after
   crossing it backwards. */
int car_update_lap_and_splits(CarPhys *car, int prev_dist, int car_id)
{
    unsigned short event_kind;
    int lap_len;
    int lap_idx;
    int backwards;

    event_kind = g_gtmain_active_event_kind;
    if (event_kind != GAME_MODE_LICENSE || g_gtmain_race_ctrl_state.mode != event_kind) {
        lap_len = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->length;
    } else {
        lap_len = 0x7c0000;
    }
    if (car->lap == 0) {
        lap_idx = 0;
    } else {
        lap_idx = car->lap - 1;
    }
    if (car->course_dist >= prev_dist) {
        if (prev_dist + lap_len / 2 < car->course_dist) {
            backwards = 1;
            car->flags_3a |= 2;
        } else {
            int cp;
            backwards = 0;
            if (g_gtmain_distance_checkpoint_enable != 0 && car->next_checkpoint < distance_checkpoint_count) {
                int cp1 = distance_checkpoints[car->next_checkpoint] << 16;
                if ((car->flags_3a & 2) == 0 && prev_dist < cp1 && car->course_dist >= cp1) {
#if defined(VERSION_EU)
                    int span = car->course_dist - prev_dist;
                    int d = cp1 - prev_dist;
                    if (frame_rate_mode == 1) {
                        d = (d * 20) / span;
                    } else {
                        d = (d * 40) / span;
                    }
                    record_distance_checkpoint(car_id, car->next_checkpoint,
                        d + g_gtmain_race_clock_ticks - car->lap_start_time);
#else
                    int d = cp1 - prev_dist;
                    int span = car->course_dist - prev_dist;
                    if (frame_rate_mode == 1) {
                        d = (d * 50) / span;
                    } else {
                        d = (d * 100) / span;
                    }
                    record_distance_checkpoint(car_id, car->next_checkpoint,
                        (d + (unsigned int)g_gtmain_race_clock_ticks) / 3 - car->lap_start_time);
#endif
                    car->next_checkpoint += 1;
                }
            }
            cp = g_gtmain_course_data_ptr->gap_points[car->next_gap_point];
            if ((car->flags_3a & 2) == 0 && prev_dist < cp && car->course_dist >= cp) {
                if (car->finished == 0) {
                    int d = cp - prev_dist;
                    int span = car->course_dist - prev_dist;
                    int time, delta;
#if defined(VERSION_EU)
                    if (frame_rate_mode == 1) {
                        d = (d * 20) / span;
                    } else {
                        d = (d * 40) / span;
                    }
                    time = d + g_gtmain_race_clock_ticks;
                    delta = time - car->lap_start_time;
#else
                    if (frame_rate_mode == 1) {
                        d = (d * 50) / span;
                    } else {
                        d = (d * 100) / span;
                    }
                    time = (d + g_gtmain_race_clock_ticks) / 3;
                    delta = (d + (unsigned int)g_gtmain_race_clock_ticks) / 3 - car->lap_start_time;
#endif
                    if (g_gtmain_race_setup_block.gap_record_enable != 0) {
                        race_record_gap_crossing(car, lap_idx, car->next_gap_point, time, delta, car_id);
                    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
                    if (car->collision_disabled == 0 && g_gtmain_lap_record_enable != 0) {
                        race_on_lap_split_noop(car_id, car->lap, car->next_gap_point, time, delta);
                    }
#endif
                    if (g_gtmain_active_event_kind == GAME_MODE_LICENSE) {
                        race_ctrl_record_split_time(delta);
                    }
                }
                car->next_gap_point += 1;
            }
        }
    } else if (lap_len / 2 + car->course_dist < prev_dist) {
        backwards = 0;
        if (car->flags_3a & 2) {
            car->flags_3a &= ~2;
            if (car->lap == 0) {
                car->lap += 1;
            }
        } else {
            if (car->lap == 0) {
                car->lap += 1;
            } else {
                int d = lap_len - prev_dist;
                int span = d + car->course_dist;
#if defined(VERSION_EU)
                if (frame_rate_mode == 1) {
                    d = (d * 20) / span;
                } else {
                    d = (d * 40) / span;
                }
#else
                if (frame_rate_mode == 1) {
                    d = (d * 50) / span;
                } else {
                    d = (d * 100) / span;
                }
#endif
                if (car->finished == 0) {
                    int time, delta;
                    time = d;
                    time += g_gtmain_race_clock_ticks;
#if !defined(VERSION_EU)
                    time /= 3;
#endif
                    delta = time - car->lap_start_time;
                    car->lap_start_time = time;
                    if (g_gtmain_race_setup_block.gap_record_enable != 0) {
                        race_record_gap_crossing(car, lap_idx, car->next_gap_point, time, delta, car_id);
                    }
                    if (g_gtmain_lap_record_enable != 0) {
                        record_lap(car_id, car->lap, time, delta);
                    }
                    if (g_gtmain_active_event_kind == GAME_MODE_LICENSE) {
                        race_ctrl_record_lap_time(delta);
                        race_ctrl_record_target_time(car->lap, time);
                    }
                }
                car->next_gap_point = 0;
                car->lap += 1;
                if (car->lap > 10000) {
                    car->lap = 10000;
                }
            }
        }
    } else {
        backwards = 1;
    }
    return backwards;
}

/* For one car: its course distance from its position, then once the start
   countdown is over its laps and splits, speed notices and pit state. */
void car_update_progress(CarPhys *car, int index)
{
    unsigned short kind;
    int prev_dist;
    int pos[4];
    int lap_state;
    short countdown;
    int fwd;
    int side;
    long long fwd_sq, f6c0_sq;
    int speed_sq, above;
    int high;
    int notice;
    int timer;
    unsigned char flags;

    kind = *(unsigned char *)&g_gtmain_active_event_kind;
    prev_dist = car->course_dist;
    if (kind != 4 || g_gtmain_race_ctrl_state.mode != kind) {
        pos[0] = car->pos[0] << 4;
        pos[1] = car->pos[2] << 4;
        pos[2] = car->pos[1] << 4;
        car->course_dist = course_distance(car->course_sector, (int)&pos);
    } else {
        car->course_dist = oval_track_distance(car->pos);
    }
    countdown = start_countdown_seconds;
    if (countdown == 0) {
        lap_state = car_update_lap_and_splits(car, prev_dist, index);
        if (lap_state == 1) {
            fwd = car->fwd_speed;
            fwd_sq = (long long)fwd * fwd;
            car->flags_3a |= 1;
            if (fwd_sq < 0) fwd_sq += 4095;
            fwd_sq >>= 12;
            side = car->side_speed;
            f6c0_sq = (long long)side * side;
            if (f6c0_sq < 0) f6c0_sq += 4095;
            f6c0_sq >>= 12;
            speed_sq = (int)f6c0_sq + (int)fwd_sq;
            high = 0x1ee0;
            above = speed_sq > high;
            if (above) {
                flags = car->collision_flags;
                if (flags == 0) {
                    notice = 1;
                    timer = 0;
                    car_set_notice(car, notice, timer);
                }
            } else if ((unsigned char)(speed_sq < 0xb1d) != 0) {
                notice = 0;
                timer = 0;
                car_set_notice(car, notice, timer);
            }
        } else {
            notice = 0;
            flags = car->flags_3a;
            timer = 0;
            car->flags_3a = (char)(flags & 0xfe);
            car_set_notice(car, notice, timer);
        }
        car_update_pit_state(car, car->course_dist, prev_dist);
    }
}

extern int g_gtmain_gap_sector_car_ids[][6];
void race_on_lead_car_noop();
void race_on_last_car_noop();
void race_on_trailing_car_noop();
void race_on_gap_ahead_noop();
void race_on_gap_behind_noop();

void update_race_progress(int car_slots, int count)
{
    int i;
    int j;
    int obj;
    int pos;

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        car_update_progress(car_slots + g_gtmain_cars_by_rank[i] * 3380 + 40, g_gtmain_cars_by_rank[i]);
    }
    for (i = 0; i < g_gtmain_course_data_ptr->gap_point_count + 1; i++) {
        if (g_gtmain_gap_sector_read_idx[i] != g_gtmain_gap_sector_write_cnt[i]) {
            for (j = g_gtmain_gap_sector_read_idx[i]; j < g_gtmain_gap_sector_write_cnt[i]; j++) {
                obj = g_gtmain_gap_sector_car_ids[i][j];
#if defined(VERSION_US) || defined(VERSION_EU)
                if (j != 0) {
                    pos = g_gtmain_gap_sector_times[i][j];
                    race_set_gap(obj, pos - g_gtmain_gap_sector_times[i][0]);
                }
#else
                if (j == 0) {
                    race_on_lead_car_noop(obj);
                    race_on_trailing_car_noop(obj);
                } else {
                    pos = g_gtmain_gap_sector_times[i][j];
                    race_set_gap(obj, pos - g_gtmain_gap_sector_times[i][0]);
                    race_on_gap_ahead_noop(obj, pos - g_gtmain_gap_sector_times[i][j - 1]);
                    if (j == g_gtmain_active_car_count - 1) {
                        race_on_last_car_noop(obj);
                    } else {
                        race_on_trailing_car_noop(obj);
                    }
                    race_on_gap_behind_noop(g_gtmain_gap_sector_car_ids[i][j - 1], g_gtmain_gap_sector_times[i][j - 1] - pos);
                }
#endif
            }
            g_gtmain_gap_sector_read_idx[i] = g_gtmain_gap_sector_write_cnt[i];
        }
    }
}

extern short start_countdown_seconds;

void race_clock_tick(void)
{
    int countdown;
    int v2;

    countdown = start_countdown_seconds;
    if (countdown == 0) {
        if (frame_rate_mode == 1) {
            v2 = g_gtmain_race_clock_ticks + RACE_CLOCK_STEP_HALF;
        } else {
            v2 = g_gtmain_race_clock_ticks + RACE_CLOCK_STEP_FULL;
        }
        g_gtmain_race_clock_ticks = v2;
    }
}

int g_gtmain_race_clock_ticks = 0;
