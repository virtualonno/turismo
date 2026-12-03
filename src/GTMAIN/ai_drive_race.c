#include "ai_params.h"
#include "angle_delta.h"
#include "gtmain_internal.h"
#include "car_physics.h"
#include "course_line.h"

typedef struct {
    int pad[5];
    int pos;
    int tail_padding[4];
} PitEntry;

typedef struct {
    int count;
    PitEntry entries[1];
} PitTable;

extern int g_gtmain_race_clock_ticks;
extern int g_gtmain_tire_temp_max;
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern short g_gtmain_race_lap_limit;
extern int *g_gtmain_track_nodes_ptr;
extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int course_line_toward_1(int line);
int course_line_toward_2(unsigned int line);
int course_line_rejoin(int line);
void course_line_check_braking(CarPhys *, int);
void car_set_line(int car_addr, int line);
int car_set_drive_mode(CarPhys *car, int mode);
void car_apply_abs(CarPhys *);
void car_apply_tcs(CarPhys *car);
int ai_clamp_control(int val, int ref, int base, int scale)
{
    val -= ref;
    if (val < -11380) {
        val = -11380;
    } else if (val > 11380) {
        val = 11380;
    }
    base += (scale * val) / 4096;
    if (base > 4096) {
        base = 4096;
    } else if (base < 0) {
        base = 0;
    }
    return base;
}

int ai_sample_lookahead(CarPhys *car, int ahead, int *dx_out, int *dy_out)
{
    int i = 0;
    int point[2];
    int *yp = point + 1;
    int line = car->line, partial_line = 4;
    int step = 0x10000;
    int hint = car->line_seg;
    /* kept: global-alloc priority puts ay/min in $a0/$a1 before dx/dy without pins */
    register int dx __asm__("$5");
    register int dy __asm__("$4");
    int ax;
    int ay, min;

    for (;;) {
        int pos = ahead + car->course_dist;
        if (line != partial_line) {
            course_line_sample(line, hint, pos, point, yp);
        } else {
            course_line_sample_open(line, hint, pos, point, yp);
        }
        dx = point[0];
        ax = car->pos[0];
        dx -= ax;
        dy = point[1];
        dy -= car->pos[1];
        ax = -dx;
        ay = -dy;
        if (ax < 0) {
            ax = dx;
        }
        min = ax;
        if (ay < 0) {
            ay = -ay;
        }
        if (ay < min) {
            min = ay;
        }
        ax += ay;
        ax -= min >> 1;
        ax = ax < 0x5000;
        if (ax) {
            if (i < 9) {
                ahead += step;
            }
            ++i;
            if (i < 10) {
                continue;
            }
        }
        break;
    }
    *dx_out = dx;
    *dy_out = dy;
    return ahead;
}

#ifdef VERSION_EU
#define START_GRACE_TIME 2000
#else
#define START_GRACE_TIME 6000
#endif

static inline int dist_sq_fn(int *dxp, int *dyp)
{
    int d = *dxp;
    long long p1 = (long long)d * d;
    long long p2;
    if (p1 < 0) {
        p1 += 4095;
    }
    p1 >>= 12;
    p2 = (long long)*dyp * *dyp;
    if (p2 < 0) {
        p2 += 4095;
        p2 >>= 12;
        return (int)p1 + (int)p2;
    }
    p2 >>= 12;
    return (int)p1 + (int)p2;
}

static inline int approx_hypot(int vx, int vy)
{
    int avx = -vx;
    int avy = -vy;
    int mn;
    if (avx < 0) {
        avx = vx;
    }
    if (avy < 0) {
        avy = -avy;
    }
    mn = avx;
    if (avy < mn) {
        mn = avy;
    }
    return (avx + avy) - (mn >> 1);
}

enum {
    AI_RECOVER_NORMAL = 0,
    AI_RECOVER_REVERSE = 1,
    AI_RECOVER_FORWARD = 2
};

enum {
    AI_SPEED_FULL_THROTTLE = 0,
    AI_SPEED_CRUISE = 1,
    AI_SPEED_PIT_LIMIT = 3,
    AI_SPEED_PIT_APPROACH = 4
};

void ai_drive_race(CarPhys *car, int car_idx)
{
    int throttle_mode = 0;
    int brake_flag = 0;
    int oversteer_ratio = 0;
    int dx, dy;
    int steer_target;
    CarCfg *sub = &car->cfg;

    if (car->drive_mode == DRIVE_MODE_6 || car->drive_mode == DRIVE_STOPPED) {
        steer_target = 0;
    } else {
        if (car->line != 4) {
            course_line_check_braking(car, car_idx);
        }
        if (car->airborne != 0 || (unsigned int)g_gtmain_race_clock_ticks < START_GRACE_TIME) {
            steer_target = 0;
            throttle_mode = 1;
        } else {
        int ang_idx = (unsigned short)car->yaw & 0xfff;
        int sin_hdg = -gt_sin_tbl[ang_idx];
        int cos_hdg = gt_cos_tbl[ang_idx];
        int lookahead;
        int angle_diff;
        int abs_angle;
        int steer_dir;

        if (car->drive_mode == DRIVE_PIT_STOP) {
            lookahead = 0x80000;
        } else if (car->drive_mode == DRIVE_PIT_OUT && car->f7af != 0) {
            lookahead = 0xa0000;
        } else {
            lookahead = ai_lerp_by_speed(((AiParams *)car->f6ac), car->fwd_speed);
        }
        ai_sample_lookahead(car, lookahead, &dx, &dy);
        angle_diff = angle_delta(atan2_long(-dx, dy), car->yaw);
        abs_angle = angle_diff < 0 ? -angle_diff : angle_diff;

        switch (car->ai_recovery_state) {
        case AI_RECOVER_NORMAL:
            if (abs_angle >= 683) {
                car->ai_recovery_state = AI_RECOVER_REVERSE;
            }
            break;
        case AI_RECOVER_REVERSE:
            if (abs_angle < 341) {
                if (car->fwd_speed < 5691) {
                    car->ai_recovery_state = AI_RECOVER_FORWARD;
                } else {
                    car->ai_recovery_state = AI_RECOVER_NORMAL;
                }
            } else if (car->track_hit & 0xc) {
                car->ai_recovery_state = AI_RECOVER_FORWARD;
            }
            break;
        case AI_RECOVER_FORWARD:
            if (abs_angle < 341 && car->fwd_speed >= 5691) {
                car->ai_recovery_state = AI_RECOVER_NORMAL;
            } else if (car->track_hit & 0x3) {
                car->ai_recovery_state = AI_RECOVER_REVERSE;
            }
            break;
        }

        if (car->ai_recovery_state == AI_RECOVER_NORMAL || car->ai_recovery_state == AI_RECOVER_FORWARD || abs_angle < 341) {
            if (car->fwd_speed >= -2275) {
                steer_dir = 1;
                throttle_mode = 1;
                brake_flag = 0;
            } else {
                steer_dir = -1;
                throttle_mode = 0;
                brake_flag = 1;
            }
        } else {
            if (car->fwd_speed >= 2277) {
                steer_dir = 1;
                throttle_mode = 0;
                brake_flag = 1;
            } else {
                steer_dir = -1;
                throttle_mode = -1;
                brake_flag = 0;
            }
        }

        if (steer_dir == 0) {
            steer_target = 0;
        } else {
            if (throttle_mode == 1) {
                register int dist_sq __asm__("$21");
                int spd;
                int sy, sx;
                int cross;
                long long p3;
                int lat;
                long long p4;
                long long yaw_req;
                int err;

                dist_sq = dist_sq_fn(&dx, &dy);
                spd = approx_hypot(car->vel[0], car->vel[1]);
                if (spd < 5690) {
                    sy = cos_hdg;
                    sx = sin_hdg;
                } else {
                    int vel_idx = atan2_long(-car->vel[0], car->vel[1]) & 0xfff;
                    sx = -gt_sin_tbl[vel_idx];
                    sy = gt_cos_tbl[vel_idx];
                }
                {
                    int term1 = sy * dx;
                    int term2;
                    if (term1 < 0) {
                        term1 += 4095;
                    }
                    term1 >>= 12;
                    term2 = sx * dy;
                    if (term2 < 0) {
                        term2 += 4095;
                    }
                    term2 >>= 12;
                    cross = term1 - term2;
                }
                p3 = (long long)cross * spd;
                if (p3 < 0) {
                    p3 += 4095;
                }
                lat = (int)(p3 >> 12);
                p4 = (long long)(int)(((long long)lat << 12) / dist_sq) * 1304;
                if (p4 < 0) {
                    p4 += 4095;
                }
                yaw_req = p4 >> 12;
                err = -(int)yaw_req;
                if (car->fwd_speed < 0) {
                    err = (int)yaw_req;
                }
                if (err > 0) {
                    if (err < car->yaw_vel) {
                        steer_target = 0;
                    } else {
                        int prod = (err - car->yaw_vel) * ((AiParams *)car->f6ac)->f08;
                        if (prod < 0) {
                            prod += 4095;
                        }
                        steer_target = prod >> 12;
                        if (steer_target > sub->max_steer) {
                            oversteer_ratio = (steer_target << 12) / sub->max_steer;
                            steer_target = sub->max_steer;
                        }
                    }
                } else if (err < 0) {
                    if (car->yaw_vel < err) {
                        steer_target = 0;
                    } else {
                        int prod = (err - car->yaw_vel) * ((AiParams *)car->f6ac)->f08;
                        if (prod < 0) {
                            prod += 4095;
                        }
                        steer_target = prod >> 12;
                        if (steer_target < -sub->max_steer) {
                            oversteer_ratio = (-steer_target << 12) / sub->max_steer;
                            steer_target = -sub->max_steer;
                        }
                    }
                } else {
                    steer_target = 0;
                }
                steer_target += car->slip_angle[0];
                if (steer_target > 512) {
                    steer_target = 512;
                } else if (steer_target < -512) {
                    steer_target = -512;
                }
            } else {
                if (angle_diff < -227) {
                    steer_target = -512;
                } else if (angle_diff >= 228) {
                    steer_target = 512;
                } else {
                    steer_target = (angle_diff * 9238) / 4096;
                }
            }
            if (steer_dir == -1) {
                steer_target = -steer_target;
            }
        }
        }
    }

    if (car->state == 2 || car->drive_mode != DRIVE_RACE) {
        if (car->steer_angle < steer_target) {
            car->steer_angle += (sub->steer_rate * *(int *)0x1f800000) / 65536;
            if (car->steer_angle > steer_target) {
                car->steer_angle = steer_target;
            }
        } else if (car->steer_angle > steer_target) {
            car->steer_angle -= (sub->steer_rate * *(int *)0x1f800000) / 65536;
            if (car->steer_angle < steer_target) {
                car->steer_angle = steer_target;
            }
        }
    }

    if (car->drive_mode == DRIVE_STOPPED) {
        car->throttle_pedal = 0;
        car->f14 = 0;
        car->throttle = 0;
        car->brake_front = 0;
        car->brake_rear = 0;
        return;
    }
    if (car->drive_mode == DRIVE_MODE_5 || car->drive_mode == DRIVE_MODE_6) {
        car->throttle_pedal = 0;
        car->throttle = 0;
        if (car->fwd_speed >= -1137 && car->fwd_speed < 1138 &&
            car->side_speed >= -1137 && car->side_speed < 1138) {
            car->f14 = 0;
            car->brake_front = 0;
            car->brake_rear = 0;
            car_set_drive_mode((CarPhys *)car, DRIVE_STOPPED);
        } else {
            car->f14 = 4096;
            car->brake_front = 4096;
            car->brake_rear = 4096;
            car_apply_abs(car);
        }
        return;
    }

    car->throttle = 0;
    car->brake_front = 0;
    car->brake_rear = 0;
    car->throttle_pedal = 0;
    car->f14 = 0;

    if (throttle_mode == 1) {
        int allow_lane_change;
        register int spd0 __asm__("$18");
        register int spd1 __asm__("$17");
        int spd_mode;

        if (car->fwd_speed < -1137 || car->fwd_speed >= 1138) {
            angle_delta(atan2_long(-car->vel[0], car->vel[1]), car->yaw);
        }
        allow_lane_change = 0;
        car->f7af = 0;
        if (car->line == 4) {
            spd0 = 22760;
            spd1 = 22760;
            spd_mode = AI_SPEED_PIT_LIMIT;
            car->f7af = 1;
        } else if (car->line != 3) {
            spd0 = car->f77c;
            spd1 = car->f780;
            spd_mode = car->f77a;
            allow_lane_change = 1;
        } else {
            int pos = car->course_dist;
            PitTable *pit = g_gtmain_course_line_tbl_ptr->lines[4];
            int track_len = *g_gtmain_track_nodes_ptr;
            PitEntry *entries = pit->entries;
            int pit_count = pit->count;

            if (pos < track_len / 2) {
                pos += track_len;
            }
            {
                int lap_limit = g_gtmain_race_lap_limit;
                if (lap_limit != 0) {
                    int max_laps = lap_limit;
                    unsigned int half = (unsigned int)(*g_gtmain_track_nodes_ptr) >> 1;
                    int lap = car->lap;
                    if ((unsigned int)car->course_dist < half) {
                        if (lap >= max_laps + 1) {
                            goto check_lap_pit_flag;
                        }
                        goto pit_ok;
                    } else {
                        if (lap < max_laps) {
                            goto pit_ok;
                        }
                    }
check_lap_pit_flag:
                    if ((car->flags_3a & 2) == 0) {
                        spd0 = car->f77c;
                        spd1 = car->f780;
                        spd_mode = car->f77a;
                        goto pit_done;
                    }
                }
            }
pit_ok:
            if (g_gtmain_tire_temp_max != 0) {
                if (pos < entries[1].pos) {
                    spd0 = 0x21e54;
                    if (car->f77c < spd0) {
                        spd0 = car->f77c;
                    }
                    spd1 = 0x21e54;
                    if (car->f780 < spd1) {
                        spd1 = car->f780;
                    }
                    spd_mode = AI_SPEED_PIT_APPROACH;
                } else if (pos < entries[2].pos ||
                           pos < entries[pit_count - 3].pos) {
                    spd0 = 0x1c56c;
                    spd1 = 0x1c56c;
                    spd_mode = AI_SPEED_PIT_LIMIT;
                    car->f7af = 1;
                } else {
                    spd0 = car->f77c;
                    spd1 = car->f780;
                    spd_mode = car->f77a;
                }
            } else {
                spd0 = car->f77c;
                spd1 = car->f780;
                spd_mode = car->f77a;
            }
pit_done:
            allow_lane_change = 0;
        }

        switch (spd_mode) {
        case AI_SPEED_PIT_LIMIT:
            car->throttle = ai_clamp_control(car->fwd_speed, spd1 - 2276, 3072, -8192);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->shift_lock = 0;
            } else {
                car->shift_lock = 1;
            }
            if (car->fwd_speed > spd1 && car->throttle == 0) {
                int p = ai_clamp_control(car->fwd_speed, spd1 - 2276, 0, 4096) * car->brake_grip_ratio;
                if (p < 0) {
                    p += 4095;
                }
                car->brake_front = car->brake_rear = (unsigned int)p >> 12;
            }
            break;
        case AI_SPEED_PIT_APPROACH:
            car->throttle = ai_clamp_control(car->fwd_speed, spd1 - 2276, 3072, -4096);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->shift_lock = 0;
            } else {
                car->shift_lock = 1;
            }
            if (car->fwd_speed > spd1 && car->throttle == 0) {
                int p = ai_clamp_control(car->fwd_speed, spd1 - 2276, -2048, 4096) * car->brake_grip_ratio;
                if (p < 0) {
                    p += 4095;
                }
                car->brake_front = car->brake_rear = (unsigned int)p >> 12;
            }
            break;
        case AI_SPEED_CRUISE:
            car->throttle = ai_clamp_control(car->fwd_speed, spd0 - 2276, 3072, -2048);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->shift_lock = 0;
            } else {
                car->shift_lock = 1;
            }
            {
                register int over_spd __asm__("$2") = car->fwd_speed > spd0;
                if (over_spd && car->throttle == 0) {
                    int p = ai_clamp_control(car->fwd_speed, spd1 - 2276, -8192, 4096) * car->brake_grip_ratio;
                    if (p < 0) {
                        p += 4095;
                    }
                    car->brake_front = car->brake_rear = (unsigned int)p >> 12;
                }
            }
            break;
        case AI_SPEED_FULL_THROTTLE:
            car->throttle = 4096;
            break;
        }

        if (car->line != 3) {
            if (car->lane_blocked != 0 && allow_lane_change) {
                int cur = car->line;
                int next_line;
                if (car->lane_clear[1] == 0) {
                    next_line = course_line_toward_2(cur);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                        goto done_lane;
                    }
                }
                if (car->lane_clear[2] == 0) {
                    next_line = course_line_toward_1(cur);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                        goto done_lane;
                    }
                }
            }
            if (allow_lane_change) {
                if (car->lane_clear[0] + car->lane_clear[1] + car->lane_clear[2] + car->lane_clear[3] + car->lane_clear[4] == 0) {
                    int next_line = course_line_rejoin(car->line);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                    }
                } else {
                    int b7 = car->lane_clear[3];
                    int b8 = car->lane_clear[4];
                    int both = (b7 != 0 && b8 != 0);
                    int either = (b7 != 0 || b8 != 0);
                    if (either && !both) {
                        int lmode = car->line;
                        int next_line;
                        if (b7 != 0) {
                            next_line = course_line_toward_1(lmode);
                            if (next_line != -1) {
                                car_set_line((int)car, next_line);
                                goto done_lane;
                            }
                        }
                        if (b8 != 0) {
                            next_line = course_line_toward_2(lmode);
                            if (next_line != -1) {
                                car_set_line((int)car, next_line);
                            }
                        }
                    }
                }
            }
        } else {
            if (car->lane_clear[3] != 0 && car->lane_clear[1] != 0) {
                car->throttle = car->throttle / 2;
            }
        }
done_lane:
        car->throttle_pedal = car->throttle;
        car->f14 = car->brake_front;
        car_apply_tcs(car);
        car_apply_abs(car);
        if (car->state == 2 || car->drive_mode != DRIVE_RACE) {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 0;
        }
    } else {
        if (throttle_mode == -1) {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 1;
            car->throttle = 4096;
        } else {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 0;
            car->throttle = 0;
        }
        if (brake_flag == 0) {
            car->brake_rear = 0;
            car->brake_front = 0;
        } else {
            car->brake_rear = 4096;
            car->brake_front = 4096;
        }
        car->throttle_pedal = car->throttle;
        car->f14 = car->brake_front;
        car_apply_abs(car);
    }

    if (oversteer_ratio != 0 && car->gear >= 2) {
        int excess = oversteer_ratio - 4096;
        int prod = ((AiParams *)car->f6ac)->f0a * excess;
        int scale;
        int brk_prod;
        if (prod < 0) {
            prod += 4095;
        }
        scale = 4096 - (prod >> 12);
        if (scale < 0) {
            scale = 0;
        }
        car->throttle = (scale * car->throttle) / 4096;
        car->throttle_pedal = car->throttle;
        brk_prod = ((AiParams *)car->f6ac)->f0c * excess;
        if (brk_prod < 0) {
            brk_prod += 4095;
        }
        excess = brk_prod >> 12;
        car->brake_front += excess;
        if (car->brake_front > 4096) {
            car->brake_front = 4096;
        }
        car->brake_rear = car->f14 = car->brake_front;
        car_apply_abs(car);
    }

    if (car->cfg.drivetrain != 0) {
        return;
    }
    if ((car->steer_angle >= 23 && car->yaw_vel < -227) ||
        (car->steer_angle < -22 && car->yaw_vel >= 228)) {
        int abs_steer = car->steer_angle;
        if (abs_steer < 0) {
            abs_steer = -abs_steer;
        }
        if (abs_steer >= 228) {
            abs_steer = 4096;
        } else {
            abs_steer = (abs_steer << 12) / 227;
        }
        abs_steer = 4096 - abs_steer / 2;
        car->throttle = (abs_steer * car->throttle) / 4096;
        car->throttle_pedal = car->throttle;
    }
}

/* One frame of computer control for a car. */

void car_start_throttle(CarPhys *car, int idx, int frames);

void car_update_ai(CarPhys *car, int ctrl, int idx)
{
    CarCtrlScratch *entry;
    CarCfg *cfg;

    entry = &PHYS_SCRATCH->ctrl[idx];
    car->shift_lock = 0;
    entry->reverse_cmd = 0;
    entry->shift_cmd = car->gear;
    if (car->flag_698 != 0) {
        entry->clutch_cmd = 0;
        car_start_throttle(car, idx, start_countdown_frames - g_gtmain_frame_rate_alias);
    } else if (car->timer_0c != 0) {
        entry->clutch_cmd = 0;
        car_start_throttle(car, idx, car->timer_0c);
    } else if (car->drive_mode == DRIVE_STOPPED) {
        entry->clutch_cmd = 0;
    } else {
        cfg = &car->cfg;
        if (car->clutch_state == 0) {
            entry->clutch_cmd = 0;
            if (car->rpm > (car->cfg.max_shift_rpm * 3) / 4) {
                entry->clutch_cmd = 1;
            }
        } else {
            entry->clutch_cmd = 1;
            if (car->rpm < cfg->idle_rpm) {
                entry->clutch_cmd = 0;
            }
        }
        ai_drive_race(car, idx);
    }
    car->f69c = 0;
}
