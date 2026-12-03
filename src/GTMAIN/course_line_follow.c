#include "car_physics.h"
#include "course_line.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"

typedef struct {
    char before_top_speed_padding[0x1bc];
    int f1bc;
    char before_corner_grip_padding[0x328 - 0x1c0];
    int f328;
    int f32c;
    char before_brake_decel_padding[0x4cc - 0x330];
    int f4cc;
} CourseLineCarConfig;

typedef struct {
    short f00;
    short f02;
    int f04;
} Sub6AC;

typedef struct {
    char lead_padding[0x3a];
    unsigned char f3a;
    char before_wheels_padding[0x84 - 0x3b];
    WheelPhys w[4];
    CourseLineCarConfig f194;
    char before_speed_scales_padding[0x6a4 - (0x194 + sizeof(CourseLineCarConfig))];
    short corner_speed_scale;
    short catchup_handicap_scale;
    short rubberband_speed_adjust;
    short f6aa;
    Sub6AC *f6ac;
    char before_fwd_speed_padding[0x6bc - 0x6b0];
    int fwd_speed;
    char before_cur_dist_padding[0x70c - 0x6c0];
    int cur_dist;
    char before_brake_ratio_padding[0x76a - 0x710];
    unsigned short f76a;
    char before_line_state_padding[0x778 - 0x76c];
    unsigned char f778;
    unsigned char f779;
    unsigned char f77a;
    unsigned char f77b;
    int f77c;
    int f780;
} CourseLineCarState;

typedef struct {
    unsigned char mode;
} CourseLineRubberbandMode;

extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

unsigned int fixed_sqrt(int, int);

static void course_line_update_target_speed(CourseLineCarState *car)
{
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[car->f778];
    int count = lh->count;
    CourseLineCarConfig *cfg = &car->f194;
    CourseLineWaypoint *segs = lh->segs;

    car->f77a = car->f77b;
    car->f77c = car->f780;
    if (car->f779 != count) {
        car->f77b = segs[car->f779].f00;
    } else {
        car->f77b = 0;
    }

    switch (car->f77b) {
    case 0:
        car->f780 = cfg->f1bc;
        break;
    case 1:
        {
            int idx = car->f779;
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
            v = FMUL(v, cfg->f32c) + cfg->f328;
            if (g_gtmain_tire_temp_max != 0 && (car->f3a & 0x10) == 0) {
                short sum = 0;
                int i;
                for (i = 0; i < 4; i++) {
                    sum += car->w[i].grip;
                }
                v = FMUL32(sum >> 2, v);
            }
            v = FMUL32(car->corner_speed_scale, v);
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
            idx = FMUL((short)car->f6ac->f02, (unsigned int)sq) + car->f6ac->f04;
            car->f780 = idx;
            mode = ((CourseLineRubberbandMode *)&g_gtmain_ai_rubberband_mode)->mode;
            if (mode == 1) {
                car->f780 = FMUL((short)car->rubberband_speed_adjust, idx);
            } else if (mode == 2) {
                car->f780 += car->rubberband_speed_adjust;
            }
            if (car->f780 > cfg->f1bc) {
                car->f780 = cfg->f1bc;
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

    if (segs[i0].f00 == 0) {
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

void course_line_sync_waypoint(CourseLineCarState *car)
{
    LineHdr *tbl = g_gtmain_course_line_tbl_ptr->lines[car->f778];
    int pos = car->cur_dist;
    int n = tbl->count;
    CourseLineWaypoint *secs = tbl->segs;
    int i;
    car->f779 = n;
    for (i = 0; i < n; i++) {
        if (pos < secs[i].pos) {
            car->f779 = i;
            break;
        }
    }
    if (car->f779 == 0) {
        car->f77b = 0;
    } else {
        int prev = car->f779 + n - 1;
        while (prev >= n) {
            prev -= n;
        }
        car->f77b = (unsigned char)secs[prev].f00;
    }
    course_line_update_target_speed(car);
}

static void course_line_sync_open(CourseLineCarState *car)
{
    int pos = car->cur_dist;
    LineHdr *lh = g_gtmain_course_line_tbl_ptr->lines[car->f778];
    CourseLineCarConfig *sub = &car->f194;
    int lap_len = *g_gtmain_track_nodes_ptr;
    CourseLineWaypoint *segs = lh->segs;
    int count = lh->count;
    int i;
    int v;

    if (pos < lap_len / 2) {
        pos += lap_len;
    }
    car->f779 = 0;
    for (i = 1; i < count; i++) {
        if (pos < segs[i].pos) {
            car->f779 = i;
            break;
        }
    }
    car->f77b = 0;
    car->f77a = 0;
    v = sub->f1bc;
    car->f780 = v;
    car->f77c = v;
}

void course_line_check_braking(CourseLineCarState *car, int unused)
{
    CourseLineCarConfig *cfg;
    LineHdr *wl;
    CourseLineWaypoint *pts;
    int wp_count;
    int track_len;
    int brk_energy;
    int inv_dec;
    int dec;
    int req_dist;
    int grip_val;

    if (car->f778 == 4) {
        return;
    }

    wl = g_gtmain_course_line_tbl_ptr->lines[car->f778];
    pts = wl->segs;
    wp_count = wl->count;
    track_len = *g_gtmain_track_nodes_ptr;
    cfg = &car->f194;

    if (car->f779 == wp_count && car->cur_dist < track_len / 2) {
        car->f779 = 0;
        course_line_update_target_speed(car);
    } else if (car->f779 < wp_count && car->cur_dist >= pts[car->f779].pos) {
        car->f779++;
        course_line_update_target_speed(car);
    }

    if (car->f77a == 3 || car->f77a == 4) {
        return;
    }
    if (car->f77b == 0) {
        return;
    }
    if (car->fwd_speed <= car->f780) {
        return;
    }

    brk_energy = FMUL(car->fwd_speed + car->f780, car->fwd_speed - car->f780);
    if (g_gtmain_tire_temp_max == 0 || (car->f3a & 0x10)) {
        inv_dec = 0x1000000 / (cfg->f328 << 1);
    } else {
        int i = 0;
        unsigned short sum = 0;
        for (; i < 4; i++) {
            sum += car->w[i].grip;
        }
        inv_dec = 0x1000000 / (((((short)sum >> 2) * cfg->f328) / 4096) << 1);
    }

    dec = cfg->f4cc;
    if (dec >= inv_dec) {
        dec = inv_dec;
        car->f76a = 4096;
    } else {
        car->f76a = (dec << 12) / inv_dec;
    }

    req_dist = FMUL(brk_energy, dec);
    grip_val = car->f6ac->f00;
    req_dist = (int)(((long long)req_dist << 12) / grip_val);
    car->f76a = (car->f76a * grip_val) / 4096;
    if (car->f76a > 4096) {
        car->f76a = 4096;
    }

    brk_energy = pts[car->f779].pos - car->cur_dist;
    if ((brk_energy >> 4) <= req_dist) {
        if (car->f77a == 0) {
            car->f77a = 3;
        } else {
            car->f77a = 4;
        }
    }
}
