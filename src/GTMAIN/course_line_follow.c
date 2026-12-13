#include "car_physics.h"
#include "course_line.h"
#include "ai_params.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"

enum {
    COURSE_LINE_BRAKE_NONE = 0,
    COURSE_LINE_BRAKE_FROM_STRAIGHT = 3,
    COURSE_LINE_BRAKE_FROM_CORNER = 4
};

typedef struct {
    short f00;
    short f02;
    int f04;
} Sub6AC;

typedef struct {
    unsigned char mode;
} CourseLineRubberbandMode;

extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int fixed_sqrt(unsigned int value, int fraction);

static void course_line_update_target_speed(CarPhys *car)
{
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[car->line];
    int count = lh->count;
    CarCfg *cfg = &car->cfg;
    CourseLineWaypoint *segs = lh->segs;

    car->f77a = car->next_segment_type;
    car->f77c = car->f780;
    if (car->line_seg != count) {
        car->next_segment_type = segs[car->line_seg].segment_type;
    } else {
        car->next_segment_type = COURSE_LINE_SEG_STRAIGHT;
    }

    switch (car->next_segment_type) {
    case COURSE_LINE_SEG_STRAIGHT:
        car->f780 = cfg->top_speed;
        break;
    case COURSE_LINE_SEG_CORNER:
        {
            int idx = car->line_seg;
            int r;
            int v;
            unsigned int sq;
            int mode;

            while (idx >= count) {
                idx -= count;
            }
            r = segs[idx].radius;
            v = FMUL(r, 32);
            if (v < 0) {
                v = -v;
            }
            if (v > 4096) {
                v = 4096;
            }
            v = FMUL(v, cfg->peak_lat_grip_accel) + cfg->peak_grip_accel;
            if (g_gtmain_tire_temp_max != 0 && (car->flags_3a & 0x10) == 0) {
                short sum = 0;
                int i;
                for (i = 0; i < 4; i++) {
                    sum += car->w[i].grip;
                }
                v = FMUL32(sum >> 2, v);
            }
            v = FMUL32(car->ai_pace_scale, v);
            v = FMUL(r, v);
            if (r > 0) {
                int bank = segs[idx].bank_angle;
                if (bank < 0) {
                    int s = gt_sin_tbl[bank & 0xfff] + 4096;
                    v = ((long long)v << 12) / (long long)s;
                }
            } else {
                int bank = segs[idx].bank_angle;
                if (bank > 0) {
                    v = ((long long)(-v) << 12) / (long long)(4096 - gt_sin_tbl[bank & 0xfff]);
                } else {
                    v = -v;
                }
            }
            sq = fixed_sqrt(v, 6);
            idx = FMUL((short)((AiParams *)car->f6ac)->corner_speed_scale, (unsigned int)sq) + ((AiParams *)car->f6ac)->corner_speed_bias;
            car->f780 = idx;
            mode = g_gtmain_boost_and_tire_tune_bytes[2];
            if (mode == 1) {
                car->f780 = FMUL((short)car->ai_speed_catchup, idx);
            } else if (mode == 2) {
                car->f780 += car->ai_speed_catchup;
            }
            if (car->f780 > cfg->top_speed) {
                car->f780 = cfg->top_speed;
            } else if (car->f780 < 22760) {
                car->f780 = 22760;
            }
        }
        break;
    }
}

int course_line_sample(int line_idx, int hint_idx, int pos, int *out_x, int *out_y)
{
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[line_idx];
    int lap_len = *g_gtmain_track_nodes_ptr;
    int i1 = 0;
    int i0 = 0;
    CourseLineWaypoint *segs = lh->segs;
    int count = lh->count;
    int frac = 0;

    if (pos < 0) {
        pos += lap_len;
    } else if (pos >= lap_len) {
        pos -= lap_len;
    }

    if (pos < segs[0].pos) {
        i0 = count - 1;
        i1 = 0;
        frac = ((long long)(pos + lap_len - segs[i0].pos) << 12) / (long long)(lap_len + segs[0].pos - segs[i0].pos);
    } else if (pos >= segs[count - 1].pos) {
        i0 = count - 1;
        i1 = 0;
        frac = ((long long)(pos - segs[i0].pos) << 12) / (long long)(lap_len + segs[0].pos - segs[i0].pos);
    } else {
        int i;
        for (i = 0; i <= count; i++) {
            if ((i & 1) == 0) {
                hint_idx -= i;
            } else {
                hint_idx += i;
            }
            i1 = hint_idx;
            if (i1 < 0) {
                i1 += count;
            } else if (i1 >= count) {
                i1 -= count;
            }
            if (i1 != 0) {
                i0 = i1 - 1;
                if (i0 < 0) {
                    i0 += count;
                }
                if (pos >= segs[i0].pos && pos < segs[i1].pos) {
                    frac = ((long long)(pos - segs[i0].pos) << 12) / (long long)(segs[i1].pos - segs[i0].pos);
                    break;
                }
            }
        }
    }

    if (segs[i0].segment_type == COURSE_LINE_SEG_STRAIGHT) {
        int x0 = segs[i0].x;
        int dx = segs[i1].x - x0;
        int y0 = segs[i0].y;
        int y1 = segs[i1].y;
        *out_x = x0 + FMUL(frac, dx);
        *out_y = y0 + FMUL(frac, y1 - y0);
    } else {
        int ang_idx = segs[i0].angle & 0xfff;
        int r = segs[i0].radius;
        int sx = gt_cos_tbl[ang_idx];
        int x0 = segs[i0].x;
        int y0 = segs[i0].y;
        int cx0 = -gt_sin_tbl[ang_idx];
        int x1 = segs[i1].x;
        int y1 = segs[i1].y;
        int cx = x0 - FMUL(sx, r);
        int cy = y0 + FMUL(cx0, r);
        int a0_ang = atan2_long(cx - x0, y0 - cy);
        int a1_ang = atan2_long(cx - x1, y1 - cy);
        int ang;

        if (r > 0) {
            if (a1_ang < a0_ang) {
                a1_ang += 4096;
            }
        } else {
            r = -r;
            if (a0_ang < a1_ang) {
                a0_ang += 4096;
            }
        }
        ang = FMUL32(4096 - frac, a0_ang) + FMUL32(frac, a1_ang);
        *out_x = cx - FMUL((short)gt_sin_tbl[ang & 0xfff], r);
        *out_y = cy + FMUL((short)gt_cos_tbl[ang & 0xfff], r);
    }
    return 1;
}

int course_line_sample_open(int line_idx, int unused, int pos, int *out_x, int *out_y)
{
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[line_idx];
    int lap_len = *g_gtmain_track_nodes_ptr;
    int i1 = 0;
    int i0 = 0;
    CourseLineWaypoint *segs = lh->segs;
    int count = lh->count;
    int frac = 0;
    int i;

    if (pos < 0) {
        pos += lap_len;
    } else if (pos >= lap_len) {
        pos -= lap_len;
    }
    if (pos < lap_len / 2) {
        pos += lap_len;
    }
    if (pos < segs[0].pos) {
        return 0;
    }
    if (pos >= segs[count - 1].pos) {
        return 0;
    }
    for (i = 0; i < count - 1; i++) {
        i0 = i;
        i1 = i0 + 1;
        if (pos >= segs[i0].pos && pos < segs[i1].pos) {
            frac = ((long long)(pos - segs[i0].pos) << 12) / (long long)(segs[i1].pos - segs[i0].pos);
            break;
        }
    }
    {
        int x0 = segs[i0].x;
        int dx = segs[i1].x - x0;
        int y0 = segs[i0].y;
        int y1 = segs[i1].y;
        *out_x = x0 + FMUL(frac, dx);
        *out_y = y0 + FMUL(frac, y1 - y0);
    }
    return 1;
}

void course_line_sync_waypoint(CarPhys *car)
{
    LineHdr *tbl = g_gtmain_course_line_tbl_ptr->lines[car->line];
    int pos = car->course_dist;
    int n = tbl->count;
    CourseLineWaypoint *secs = tbl->segs;
    int i;
    car->line_seg = n;
    for (i = 0; i < n; i++) {
        if (pos < secs[i].pos) {
            car->line_seg = i;
            break;
        }
    }
    if (car->line_seg == 0) {
        car->next_segment_type = COURSE_LINE_SEG_STRAIGHT;
    } else {
        int prev = car->line_seg + n - 1;
        while (prev >= n) {
            prev -= n;
        }
        car->next_segment_type = (unsigned char)secs[prev].segment_type;
    }
    course_line_update_target_speed(car);
}

static void course_line_sync_open(CarPhys *car)
{
    int pos = car->course_dist;
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[car->line];
    CarCfg *sub = &car->cfg;
    int lap_len = *g_gtmain_track_nodes_ptr;
    CourseLineWaypoint *segs = lh->segs;
    int count = lh->count;
    int i;
    int v;

    if (pos < lap_len / 2) {
        pos += lap_len;
    }
    car->line_seg = 0;
    for (i = 1; i < count; i++) {
        if (pos < segs[i].pos) {
            car->line_seg = i;
            break;
        }
    }
    car->next_segment_type = COURSE_LINE_SEG_STRAIGHT;
    car->f77a = COURSE_LINE_BRAKE_NONE;
    v = sub->top_speed;
    car->f780 = v;
    car->f77c = v;
}

void course_line_check_braking(CarPhys *car, int unused)
{
    CarCfg *cfg;
    LineHdr *wl;
    CourseLineWaypoint *pts;
    int wp_count;
    int track_len;
    int brk_energy;
    int inv_dec;
    int dec;
    int req_dist;
    int grip_val;

    if (car->line == 4) {
        return;
    }

    wl = g_gtmain_course_line_tbl_ptr->lines[car->line];
    pts = wl->segs;
    wp_count = wl->count;
    track_len = *g_gtmain_track_nodes_ptr;
    cfg = &car->cfg;

    if (car->line_seg == wp_count && car->course_dist < track_len / 2) {
        car->line_seg = 0;
        course_line_update_target_speed(car);
    } else if (car->line_seg < wp_count && car->course_dist >= pts[car->line_seg].pos) {
        car->line_seg++;
        course_line_update_target_speed(car);
    }

    if (car->f77a == COURSE_LINE_BRAKE_FROM_STRAIGHT || car->f77a == COURSE_LINE_BRAKE_FROM_CORNER) {
        return;
    }
    if (car->next_segment_type == COURSE_LINE_SEG_STRAIGHT) {
        return;
    }
    if (car->fwd_speed <= car->f780) {
        return;
    }

    brk_energy = FMUL(car->fwd_speed + car->f780, car->fwd_speed - car->f780);
    if (g_gtmain_tire_temp_max == 0 || (car->flags_3a & 0x10)) {
        inv_dec = 0x1000000 / (cfg->peak_grip_accel << 1);
    } else {
        int i = 0;
        unsigned short sum = 0;
        for (; i < 4; i++) {
            sum += car->w[i].grip;
        }
        inv_dec = 0x1000000 / (((((short)sum >> 2) * cfg->peak_grip_accel) / 4096) << 1);
    }

    dec = cfg->inv_brake_decel;
    if (dec >= inv_dec) {
        dec = inv_dec;
        car->brake_grip_ratio = 4096;
    } else {
        car->brake_grip_ratio = (dec << 12) / inv_dec;
    }

    req_dist = FMUL(brk_energy, dec);
    grip_val = ((AiParams *)car->f6ac)->brake_grip_scale;
    req_dist = (int)(((long long)req_dist << 12) / grip_val);
    car->brake_grip_ratio = (car->brake_grip_ratio * grip_val) / 4096;
    if (car->brake_grip_ratio > 4096) {
        car->brake_grip_ratio = 4096;
    }

    brk_energy = pts[car->line_seg].pos - car->course_dist;
    if ((brk_energy >> 4) <= req_dist) {
        if (car->f77a == COURSE_LINE_BRAKE_NONE) {
            car->f77a = COURSE_LINE_BRAKE_FROM_STRAIGHT;
        } else {
            car->f77a = COURSE_LINE_BRAKE_FROM_CORNER;
        }
    }
}

/* Puts a car on a racing line. */


void car_set_line(int car_addr, int line)
{
    ((CarPhys *)car_addr)->line = line;
    course_line_sync_waypoint((void *)car_addr);
}

/* A car's drive mode: entering one moves the car to the line that mode drives. */

enum {
    DRIVE_CAR_STATE_PLAYER = 0
};


int car_set_drive_mode(CarPhys *car, int mode)
{
    int line;

    switch (mode) {
    case DRIVE_PIT_IN:
        car->flags_3a |= 8;
    case DRIVE_PIT_OUT:
        if (car->line == 3)
            break;
        line = course_line_pit_in(car->line);
        if (line == -1)
            return 0;
        car_set_line((int)car, line);
        break;
    case DRIVE_PIT_STOP:
        line = course_line_pit_stop(car->line);
        if (line == -1)
            return 0;
        car_set_line((int)car, line);
        car_collision_clear_car(car->idx, g_gtmain_active_car_count);
        break;
    case DRIVE_RACE:
        car->ai_recovery_state = 0;
    case DRIVE_FINISHED:
    default:
        if (car->drive_mode == DRIVE_PIT_IN ||
            (car->drive_mode == DRIVE_PIT_STOP || car->drive_mode == DRIVE_PIT_OUT)) {
    case DRIVE_MODE_5:
            line = course_line_pick(6);
            car_set_line((int)car, line);
        } else if (car->state == DRIVE_CAR_STATE_PLAYER &&
                   car->drive_mode == DRIVE_RACE) {
            course_line_sync_waypoint((int)car);
        }
        break;
    case DRIVE_MODE_6:
    case DRIVE_STOPPED:
        break;
    }
    car->drive_mode = mode;
    return 1;
}

static int car_enter_finish_mode(int car)
{
    return car_set_drive_mode(car, DRIVE_FINISHED);
}

static int car_enter_race_state(int car)
{
    return car_set_drive_mode(car, DRIVE_RACE);
}

static void car_toggle_finish_mode(CarPhys *car)
{
    if (car->drive_mode != DRIVE_FINISHED) {
        car_set_drive_mode(car, DRIVE_FINISHED);
    } else {
        car_set_drive_mode(car, DRIVE_RACE);
    }
}

void car_mark_finished(CarPhys *car)
{
    if (car->finished == 0) {
        unsigned char state = car->drive_mode;
        car->finished = 1;
        if (state == DRIVE_PIT_IN || state == DRIVE_PIT_STOP) {
            return;
        }
        if (car->drive_mode == DRIVE_PIT_OUT) {
            return;
        }
    }
    car_set_drive_mode(car, DRIVE_FINISHED);
    car->ai_pace_scale /= 2;
}

struct PitLaneNode {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int course_dist;
    int f18;
    int f1c;
    int f20;
    int f24;
};

struct PitLaneTable {
    int count;
    struct PitLaneNode entries[1];
};

extern int g_gtmain_tire_temp_max;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_tire_temp_cold_min;
#endif
extern signed char g_gtmain_pit_menu_stage_flag;
extern short g_gtmain_race_lap_limit;
extern int *g_gtmain_track_nodes_ptr;
extern int g_gtmain_frame_rate_alias;


void car_update_pit_state(CarPhys *car, int cur_dist, int prev_dist)
{
    struct PitLaneTable *pit = g_gtmain_course_line_tbl_ptr->lines[4];
    int track_len;
    int count;
    struct PitLaneNode *entries;
    int lap_done;

    if (pit == 0) {
        return;
    }

    track_len = *g_gtmain_track_nodes_ptr;
    count = pit->count;
    entries = pit->entries;

    if (cur_dist < track_len / 2) {
        cur_dist += track_len;
    }
    if (prev_dist < track_len / 2) {
        prev_dist += track_len;
    }

    if (car->timer_0c != 0) {
        car_set_notice(car, 11, 0);
    }

    if (car->flags_3a & 1) {
        if (car->state == 2 || car->drive_mode != DRIVE_RACE || (car->flags_3a & 0x10) == 0) {
            return;
        }
        /* Between pit-lane inner markers; crossing the exit-side marker backward forces pit-out. */
        if (entries[3].course_dist < cur_dist && cur_dist < entries[count - 2].course_dist) {
            if (entries[count - 3].course_dist < prev_dist && entries[count - 3].course_dist >= cur_dist) {
                car_set_drive_mode(car, DRIVE_PIT_OUT);
                car_set_notice(car, 12, g_gtmain_frame_rate_alias * 2);
                return;
            }
            if ((car->fwd_speed < -5690 || car->fwd_speed > 5690 || car->side_speed < -5690 || car->side_speed > 5690) && car->collision_flags == 0) {
                car_set_notice(car, 2, 0);
            }
        }
        return;
    }

    if (car->state != 0 && (car->flags_3a & 8) == 0) {
        return;
    }

    lap_done = 0;
    if (g_gtmain_race_lap_limit != 0) {
        int lim = g_gtmain_race_lap_limit;
        int lap = car->lap;
        if (((unsigned int)car->course_dist < ((unsigned int)*g_gtmain_track_nodes_ptr >> 1) ? lap >= lim + 1 : lap >= lim) && (car->flags_3a & 2) == 0) {
            lap_done = 1;
        }
    }

    switch (car->drive_mode) {
    case DRIVE_PIT_IN:
        if (lap_done != 0) {
            car_set_drive_mode(car, DRIVE_PIT_OUT);
            car_set_notice(car, 8, g_gtmain_frame_rate_alias * 2);
            return;
        }
        if (g_gtmain_tire_temp_max == 0) {
            car_set_drive_mode(car, DRIVE_PIT_OUT);
            car_set_notice(car, 9, g_gtmain_frame_rate_alias * 2);
            return;
        }
        {
            int target = entries[car->pit_entry_index].course_dist - 0x140000;
            if (prev_dist < target && cur_dist >= target) {
                if (car->fwd_speed <= 0x1e8fb) {
                    car_set_drive_mode(car, DRIVE_PIT_STOP);
                } else {
                    car_set_drive_mode(car, DRIVE_PIT_OUT);
                    if (lap_done == 0) {
                        car_set_notice(car, 7, g_gtmain_frame_rate_alias * 2);
                    }
                }
                return;
            }
        }
        if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
            car_set_notice(car, 10, 0);
        }
        if (car->state == 0 && (car->flags_3a & 0x10) == 0) {
            car_set_drive_mode(car, DRIVE_RACE);
            car_set_notice(car, 0, 0);
        }
        break;

    case DRIVE_PIT_STOP:
        if (car->timer_0c == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            int worn = 0;
            int i;
            int target;
            for (i = 0; i < 4; i++) {
                if (car->w[i].temperature != g_gtmain_tire_temp_cold_min) {
                    worn++;
                }
            }
            target = entries[car->pit_entry_index].course_dist;
            if (worn != 0 && prev_dist < target && cur_dist >= target) {
                car_reset(car);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    car->timer_0c = 1;
                } else {
                    car->timer_0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice(car, 11, 0);
                }
            } else if (cur_dist >= target + 0x10000) {
                car_set_drive_mode(car, DRIVE_PIT_OUT);
                car->flags_3a &= 0xfb;
            }
#else
            int target = entries[car->pit_entry_index].course_dist;
            if (prev_dist < target && cur_dist >= target) {
                car_reset(car);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    car->timer_0c = 1;
                } else {
                    car->timer_0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice(car, 11, 0);
                }
            } else if (cur_dist >= target + 0x10000) {
                car_set_drive_mode(car, DRIVE_PIT_OUT);
                car->flags_3a &= 0xfb;
            }
#endif
        } else if (car->timer_0c == g_gtmain_frame_rate_alias) {
            car_reset_tires(car);
        }
        break;

    case DRIVE_PIT_OUT:
        if (car->state == 0 && (car->flags_3a & 0x10) == 0 && cur_dist < track_len) {
            car_set_drive_mode(car, DRIVE_RACE);
            car_set_notice(car, 0, 0);
        }
        {
            int exit_dist, warn_dist;
            /* AI and finished cars release one marker later than active players. */
            if (car->state != 0 || car->finished != 0) {
                exit_dist = entries[count - 1].course_dist;
                warn_dist = entries[count - 2].course_dist;
            } else {
                exit_dist = entries[count - 2].course_dist;
                warn_dist = entries[count - 3].course_dist;
            }
            if (prev_dist < exit_dist && cur_dist >= exit_dist) {
                if (car->finished == 0) {
                    car_set_drive_mode(car, DRIVE_RACE);
                    if (lap_done == 0) {
                        car_set_notice(car, 6, g_gtmain_frame_rate_alias * 2);
                    }
                } else {
                    car_mark_finished(car);
                }
                car->flags_3a &= 0xf7;
            } else if (cur_dist >= warn_dist) {
                if (lap_done == 0) {
                    if ((car->pedal_levels & 0xf) == 15) {
                        car_set_notice(car, 5, 0);
                    } else {
                        car_set_notice(car, 4, 0);
                    }
                }
            } else if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
                car_set_notice(car, 10, 0);
            }
        }
        break;

    default:
        if ((car->state == 0 && (car->flags_3a & 0x10) == 0) || (car->state != 0 && lap_done != 0)) {
            return;
        }
        {
            int t;
            if (car->state != 0) {
                t = entries[0].course_dist;
            } else {
                t = entries[1].course_dist;
            }
            if (prev_dist < t && cur_dist >= t) {
                car_set_drive_mode(car, DRIVE_PIT_IN);
                return;
            }
        }
        if ((car->flags_3a & 0x10) != 0 && car->state != 0 && prev_dist < entries[1].course_dist && cur_dist >= entries[1].course_dist) {
            car_set_drive_mode(car, DRIVE_PIT_IN);
        }
        break;
    }
}

extern int g_gtmain_abs_front_base_scale_q12;
extern int g_gtmain_abs_rear_base_scale_q12;

void car_apply_abs(CarPhys *car)
{
    if (car->brake_front != 0) {
        int best = -4096;
        CarCfg *cfg = &car->cfg;
        int i;
        int scale;
        for (i = 0; i < 2; i++) {
            if (car->w[i].grounded != 0) {
                int value = car->w[i].slip;
                if (value > best) {
                    best = value;
                }
            }
        }
        scale = g_gtmain_abs_front_base_scale_q12 - ((best - cfg->brake_peak_slip_f) * cfg->front_abs_gain) / 4096;
        if (scale < 0) {
            scale = 0;
        } else if (scale > 4096) {
            scale = 4096;
        }
        car->brake_front = (scale * car->brake_front) / 4096;
    }
    if (car->brake_rear != 0) {
        int best = -4096;
        CarCfg *cfg = &car->cfg;
        int i;
        int scale;
        for (i = 2; i < 4; i++) {
            if (car->w[i].grounded != 0) {
                int value = car->w[i].slip;
                if (value > best) {
                    best = value;
                }
            }
        }
        scale = g_gtmain_abs_rear_base_scale_q12 - ((best - cfg->brake_peak_slip_r) * cfg->rear_abs_gain) / 4096;
        if (scale < 0) {
            scale = 0;
        } else if (scale > 4096) {
            scale = 4096;
        }
        car->brake_rear = (scale * car->brake_rear) / 4096;
    }
}

extern int g_gtmain_tcs_base_scale_q12;
extern int g_gtmain_tcs_slip_gain_q12;

void car_apply_tcs(CarPhys *car)
{
    int i;
    int lowest;
    int lower;
    int product;
    int scale;
    int mode;
    CarCfg *cfg;

    if (car->clutch_state != 1)
        return;
    mode = car->cfg.drivetrain;
    if (mode == 4)
        return;
    if (mode == 2)
        return;
    if (mode == 3)
        return;
    if (car->rpm < (car->cfg.max_shift_rpm >> 1))
        return;
    if (car->throttle == 0)
        return;

    lowest = 4096;
    cfg = &car->cfg;
    i = 0;
    do {
        if (car->w[i].grounded != 0) {
            int value = car->w[i].slip;
            if (value < lowest)
                lowest = value;
        }
    } while (++i < 4);
    if (cfg->drive_peak_slip_f > cfg->drive_peak_slip_r)
        lower = cfg->drive_peak_slip_r;
    else
        lower = cfg->drive_peak_slip_f;
    product = (lowest - lower) * g_gtmain_tcs_slip_gain_q12;
    if (product < 0)
        product += 4095;
    scale = g_gtmain_tcs_base_scale_q12 + (product >> 12);
    if (scale < 0)
        scale = 0;
    else if (scale > 4096)
        scale = 4096;
    car->throttle = scale * car->throttle / 4096;
}

/* Throttle and control inputs while a car waits at the start or in the pits. */

extern int frame_rate;

void car_start_throttle(CarPhys *car, int idx, int frames)
{
    CarCfg *cfg;

    PHYS_SCRATCH->ctrl[idx].clutch_cmd = 0;
    cfg = &car->cfg;
    if (frames > frame_rate) {
        if (car->start_rev_on == 0) {
            if (car->rpm < car->cfg.max_shift_rpm * 2 - car->cfg.rev_limit) {
                car->start_rev_on = 1;
            }
        } else {
            if (car->rpm >= (cfg->rev_limit + cfg->max_shift_rpm) >> 1) {
                car->start_rev_on = 0;
            }
        }
        if (car->start_rev_on != 0) {
            car->throttle_pedal = 4096;
        } else {
            car->throttle_pedal = 0;
        }
    } else {
        short throttle = 2560 - ((car->rpm - cfg->max_shift_rpm) << 13) / cfg->rev_limit;
        car->throttle_pedal = throttle;
        if (throttle > 4096) {
            car->throttle_pedal = 4096;
        } else if (car->throttle_pedal < 0) {
            car->throttle_pedal = 0;
        }
    }
    car->f14 = 0;
    car->brake_rear = 0;
    car->brake_front = 0;
    car->steer_angle = 0;
    car->throttle = car->throttle_pedal;
}
