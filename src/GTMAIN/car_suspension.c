#include "psx_hw.h"
#include "angle_delta.h"
#include "car_physics.h"
#include "course_line.h"
#include "gt_phys_math.h"
#include "gtmain_internal.h"

/* Chassis height floor and vertical state reset. */

int car_apply_body_height_floor(CarPhys *car, int offset)
{
    int floor_height = offset + car->body_pos[2];

    if (floor_height >= car->pos[2]) {
        car->pos[2] = floor_height;
        car->roll_vel = 0;
        car->pitch_vel = 0;
        car->roll = 0;
        car->pitch = 0;
        car->vel[2] = 0;
        return 1;
    }
    return 0;
}

typedef struct {
    int inv_scale;   /* +4 */
    int air_count;   /* +8 */
    int susp_len[4]; /* +12..+27 */
    int spring_f[4]; /* +28..+43 */
    int damper_f[4]; /* +44..+59 */
} SpadCar;           /* 56 bytes */

typedef struct {
    int dt;
    SpadCar car[6];
} SpadSusp;

#define SPAD ((SpadSusp *)PSX_SCRATCHPAD_ADDR)

void update_car_suspensions(CarSlot *cars, int count)
{
    int i;
    int lim1[4];
    int mode;

    /* Loop 1: initial wheel suspension compression & ground mask */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != CAR_PHYS_INACTIVE) {
            int inv_s;
            int k, j;
            int mask;
            int bit;
            int pz;

            SPAD->car[i].inv_scale = (car->body_axis_z[2] << 12) / car->axis_z[2];
            inv_s = SPAD->car[i].inv_scale;
            {
                int rh0 = cfg->tire_radius[0];
                lim1[0] = lim1[1] = cfg->susp_f.ride_offset - rh0;
            }
            {
                int rh1 = cfg->tire_radius[1];
                lim1[2] = lim1[3] = cfg->susp_r.ride_offset - rh1;
            }
            pz = car->pos[2];
            for (k = 0; k < 4; k++) {
                WheelPhys *w = &car->w[k];
                int d = pz + w->offset_z - w->ground_height - w->ripple_height;
                SPAD->car[i].susp_len[k] = FMUL32(d, inv_s) + lim1[k];
            }
            mask = 0;
            bit = 1;
            lim1[0] = lim1[1] = cfg->susp_f.min_comp;
            lim1[2] = lim1[3] = cfg->susp_r.min_comp;
            for (j = 0; j < 4; j++) {
                if (SPAD->car[i].susp_len[j] < lim1[j]) {
                    mask |= bit;
                }
                bit <<= 1;
            }
            car->ground_mask = mask;
        }
    }

    /* Loop 2: per-wheel suspension force solver */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        if (car->state != CAR_PHYS_INACTIVE) {
            int k;
            lim1[0] = lim1[1] = (int)&car->cfg.susp_f;
            lim1[2] = lim1[3] = (int)&car->cfg.susp_r;
            SPAD->car[i].air_count = 0;
            for (k = 0; k < 4; k++) {
                solve_wheel_suspension(car, &car->w[k], SPAD->car[i].susp_len[k], (SuspSpec *)lim1[k], &SPAD->car[i].air_count);
            }
        }
    }

    /* Loop 3: anti-roll bars, aero/weight transfer, spring & damper forces */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != CAR_PHYS_INACTIVE) {
            int diff_f = car->w[0].comp - car->w[1].comp;
            int diff_r;
            int arb_f, arb_r;
            int lat_f, lon_f;
            SuspSpec *sf = &cfg->susp_f;
            SuspSpec *sr;
            int k;

            if (diff_f >= 0) {
                diff_f = FMUL32(diff_f, diff_f);
            } else {
                diff_f = -FMUL32(diff_f, diff_f);
            }
            arb_f = FMUL(diff_f, sf->arb_k);

            diff_r = car->w[2].comp;
            diff_r -= car->w[3].comp;
            sr = &cfg->susp_r;
            if (diff_r >= 0) {
                diff_r = FMUL32(diff_r, diff_r);
            } else {
                diff_r = -FMUL32(diff_r, diff_r);
            }
            arb_r = FMUL(diff_r, sr->arb_k);

            { int ratio = cfg->cg_track_ratio; lat_f = FMUL32(ratio, -car->lat_accel); }
            {
                int col_lon = car->collision_lon_force;
                lon_f = FMUL32(cfg->cg_wheelbase_ratio, car->lon_force_total - col_lon);
            }

            SPAD->car[i].spring_f[0] = car->w[0].spring_f - arb_f - (car->downforce_f / 2) + lon_f + lat_f;
            SPAD->car[i].spring_f[1] = arb_f + car->w[1].spring_f - (car->downforce_f / 2) + lon_f - lat_f;
            SPAD->car[i].spring_f[2] = car->w[2].spring_f - arb_r - (car->downforce_r / 2) - lon_f + lat_f;
            SPAD->car[i].spring_f[3] = arb_r + car->w[3].spring_f - (car->downforce_r / 2) - lon_f - lat_f;
            for (k = 0; k < 4; k++) {
                SPAD->car[i].damper_f[k] = car->w[k].damper_f;
            }
        }
    }

    /* Loop 4: integrate pitch, roll, yaw, vertical velocity & orientation */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != CAR_PHYS_INACTIVE) {
            if (car->timer_0c >= 2) {
                int h = pit_jack_lift_height(car->timer_0c, &mode);
                if (car_apply_body_height_floor(car, h) != 0) {
                    if (mode == 2) {
                        int target = g_gtmain_course_line_tbl_ptr->lines[4]->segs[car->pit_entry_index].angle;
                        int dy = angle_delta(target, car->yaw);
                        if (dy != 0) {
                            int step = (SPAD->dt * 341) / 65536;
                            if (step < dy) {
                                car->yaw += step;
                            } else if (dy < -step) {
                                car->yaw -= step;
                            } else {
                                car->yaw = target;
                            }
                        }
                    }
                    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
                    continue;
                }
            }
            {
                int nv;
                int dv_s, dv_d, old_vz;
                int k;

                SPAD->dt = car->dt;

                car->pitch_vel += FMUL32_16(
                    FMUL32(SPAD->car[i].spring_f[0] + SPAD->car[i].spring_f[1], cfg->pitch_lever_inv_inertia_f) -
                    FMUL32(SPAD->car[i].spring_f[2] + SPAD->car[i].spring_f[3], cfg->pitch_lever_inv_inertia_r),
                    SPAD->dt);

                nv = FMUL32_16(
                    FMUL32(SPAD->car[i].damper_f[0] + SPAD->car[i].damper_f[1], cfg->pitch_lever_inv_inertia_f) -
                    FMUL32(SPAD->car[i].damper_f[2] + SPAD->car[i].damper_f[3], cfg->pitch_lever_inv_inertia_r),
                    SPAD->dt) + car->pitch_vel;
                if ((car->pitch_vel > 0 && nv < 0) || (car->pitch_vel < 0 && nv > 0)) {
                    car->pitch_vel = 0;
                } else {
                    car->pitch_vel = nv;
                }
                car->pitch += FMUL32_16(car->pitch_vel, SPAD->dt);
                if (car->pitch < -512) {
                    car->pitch = -512;
                    car->pitch_vel = 0;
                } else if (car->pitch > 512) {
                    car->pitch = 512;
                    car->pitch_vel = 0;
                }

                car->roll_vel += FMUL32_16(
                    FMUL32(SPAD->car[i].spring_f[0] - SPAD->car[i].spring_f[1], cfg->roll_lever_inv_inertia_f) +
                    FMUL32(SPAD->car[i].spring_f[2] - SPAD->car[i].spring_f[3], cfg->roll_lever_inv_inertia_r),
                    SPAD->dt);

                nv = FMUL32_16(
                    FMUL32(SPAD->car[i].damper_f[0] - SPAD->car[i].damper_f[1], cfg->pitch_lever_inv_inertia_f) +
                    FMUL32(SPAD->car[i].damper_f[2] - SPAD->car[i].damper_f[3], cfg->pitch_lever_inv_inertia_r),
                    SPAD->dt) + car->roll_vel;
                if ((car->roll_vel > 0 && nv < 0) || (car->roll_vel < 0 && nv > 0)) {
                    car->roll_vel = 0;
                } else {
                    car->roll_vel = nv;
                }
                car->roll += FMUL32_16(car->roll_vel, SPAD->dt);
                if (car->roll < -512) {
                    car->roll = -512;
                    car->roll_vel = 0;
                } else if (car->roll > 512) {
                    car->roll = 512;
                    car->roll_vel = 0;
                }

                /* airborne flag */
                if (car->airborne == 0) {
                    if (SPAD->car[i].air_count == 4) {
                        car->airborne = 1;
                    }
                } else {
                    if (SPAD->car[i].air_count < 4) {
                        car->airborne = 0;
                    }
                }

                build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);

                /* heave / vertical impulse */
                dv_s = FMUL32_16(
                    FMUL(SPAD->car[i].spring_f[0] + SPAD->car[i].spring_f[1] + SPAD->car[i].spring_f[2] + SPAD->car[i].spring_f[3], cfg->inv_sprung_mass),
                    SPAD->dt);
                for (k = 0; k < 3; k++) {
                    car->vel[k] += FMUL32(car->axis_z[k], dv_s);
                }
                old_vz = (car->vel[2] -= FMUL32_16(SPAD->dt, 40141));

                dv_d = FMUL32_16(
                    FMUL(SPAD->car[i].damper_f[0] + SPAD->car[i].damper_f[1] + SPAD->car[i].damper_f[2] + SPAD->car[i].damper_f[3], cfg->inv_sprung_mass),
                    SPAD->dt);
                for (k = 0; k < 3; k++) {
                    car->vel[k] += FMUL32(car->axis_z[k], dv_d);
                }
                if ((car->vel[2] > 0 && old_vz < 0) || (car->vel[2] < 0 && old_vz > 0)) {
                    car->vel[2] = 0;
                }
            }
        }
    }

    /* Loop 5: wheel bottom-out geometry & vertical velocity clamp */
    {
        int lim2[4];
        for (i = 0; i < count; i++) {
            int *lp = lim2;
            CarPhys *car = &cars[i].phys;
            CarCfg *cfg = &cars[i].phys.cfg;
            if (car->state != CAR_PHYS_INACTIVE && car->ground_mask != 0) {
                CarCfg *c2 = &car->cfg;
                int xf, xr, yf, yr;
                int xf_scaled, xr_scaled, yf_scaled, yr_scaled;
                int inv_s;
                unsigned char mask;
                int bit;
                int k;
                int pz;
                int dot1, dot2, vz_lim;

                xf_scaled = car->axis_x[2]; xf_scaled *= c2->c0c; if (xf_scaled < 0) xf_scaled += 4095; xf = xf_scaled >> 12;
                xr_scaled = car->axis_x[2]; xr_scaled *= c2->c0e; if (xr_scaled < 0) xr_scaled += 4095; xr = xr_scaled >> 12;
                yf_scaled = car->axis_y[2]; yf_scaled *= c2->c18; if (yf_scaled < 0) yf_scaled += 4095; yf = yf_scaled >> 12;
                yr_scaled = car->axis_y[2]; yr_scaled *= c2->c1a; if (yr_scaled < 0) yr_scaled += 4095; yr = yr_scaled >> 12;

                car->w[0].offset_z = xf - yf;
                car->w[1].offset_z = yf + xf;
                car->w[2].offset_z = -yr - xr;
                car->w[3].offset_z = yr - xr;

                inv_s = SPAD->car[i].inv_scale;
                {
                    int rh0 = cfg->tire_radius[0];
                    lim2[0] = lim2[1] = cfg->susp_f.ride_offset - rh0;
                }
                {
                    int rh1 = cfg->tire_radius[1];
                    lim2[2] = lim2[3] = cfg->susp_r.ride_offset - rh1;
                }
                pz = car->pos[2];
                for (k = 0; k < 4; k++) {
                    WheelPhys *w = &car->w[k];
                    int d = pz + w->offset_z - w->ground_height - w->ripple_height;
                    SPAD->car[i].susp_len[k] = FMUL32(d, inv_s) + lp[k];
                }
                mask = car->ground_mask << 4;
                bit = 1;
                lim2[0] = lim2[1] = cfg->susp_f.min_comp;
                lim2[2] = lim2[3] = cfg->susp_r.min_comp;
                for (k = 0; k < 4; k++) {
                    if (SPAD->car[i].susp_len[k] < lp[k]) {
                        mask |= bit;
                    }
                    bit <<= 1;
                }
                car->ground_mask = mask;
                if ((mask & 0xf) != 0) {
                    short d0, d1, d2, d3;
                    short avg_f, avg_r;
                    short side_l, side_r;
                    short dz = 0;

                    d0 = cfg->susp_f.min_comp - SPAD->car[i].susp_len[0];
                    if (d0 < 0) d0 = 0;
                    d1 = cfg->susp_f.min_comp - SPAD->car[i].susp_len[1];
                    if (d1 < 0) d1 = 0;
                    d2 = cfg->susp_r.min_comp - SPAD->car[i].susp_len[2];
                    if (d2 < 0) d2 = 0;
                    d3 = cfg->susp_r.min_comp - SPAD->car[i].susp_len[3];
                    if (d3 < 0) d3 = 0;

                    avg_f = (d0 + d1) / 2;
                    avg_r = (d2 + d3) / 2;
                    side_l = d0 + FMUL32(d2 - d0, cfg->rear_weight_ratio);
                    side_r = d1 + FMUL32(d3 - d1, cfg->rear_weight_ratio);

                    if (side_l != 0 || side_r != 0) {
                        if (side_l > side_r) {
                            car->roll += atan2_long(side_l - side_r, cfg->mean_track);
                            dz = side_r / 2;
                        } else if (side_l < side_r) {
                            car->roll += atan2_long(side_l - side_r, cfg->mean_track);
                            dz = side_l / 2;
                        } else {
                            dz = side_l / 2;
                        }
                    }
                    if (avg_f != 0 || avg_r != 0) {
                        short dz2;
                        if (avg_f > avg_r) {
                            car->pitch += atan2_long(avg_f - avg_r, cfg->wheelbase);
                            dz2 = avg_r / 2;
                        } else if (avg_f < avg_r) {
                            car->pitch += atan2_long(avg_f - avg_r, cfg->wheelbase);
                            dz2 = avg_f / 2;
                        } else {
                            dz2 = avg_f / 2;
                        }
                        dz += dz2;
                    }
                    car->pos[2] += dz;
                }
                dot1 = dot_long_short(car->vel, car->body_axis_x);
                dot2 = dot_long_short(car->vel, car->body_axis_y);
                vz_lim = FMUL32(dot1, car->body_axis_x[2]) + FMUL32(dot2, car->body_axis_y[2]);
                if (vz_lim > 0) {
                    vz_lim = 0;
                }
                if (car->vel[2] < vz_lim) {
                    car->vel[2] = vz_lim;
                }
            }
        }
    }
}
#undef SPAD

/* Sets the car's four footprint corners, turned by its yaw about its position, in the
   corner set edge_side selects. */
void car_update_corners(CarPhys *car)
{
    int front;
    int prod;
    int sin;
    int front_sin;
    unsigned int side;
    int cos;
    CarCfg *cfg;
    int front_cos;
    int q;
    int front_x;
    int rear;
    int front_z;
    int rear_cos;
    int r;
    int rear_x;
    int width_cos;
    int rear_z;
    int width_sin;
    int wq;
    int side_x;
    unsigned int off;
    CarEdgePoint *corners;
    int side_z;
    int t;

    front = car->cfg.front_len;
    cfg = &car->cfg;
    prod = (unsigned short)car->yaw;
    prod &= 0xfff;
    sin = gt_sin_tbl[prod];
    front_sin = sin * front;
    side = car->edge_side;
    cos = gt_cos_tbl[prod];
    if (front_sin < 0) {
        front_sin += 0xfff;
    }
    front_cos = cos * cfg->front_len;
    q = front_sin >> 0xc;
    front_x = -q;
    if (front_cos < 0) {
        front_cos += 0xfff;
    }
    rear = cfg->rear_len;
    prod = sin * rear;
    front_z = front_cos >> 0xc;
    if (prod < 0) {
        prod += 0xfff;
    }
    rear_cos = cos * cfg->rear_len;
    r = prod >> 0xc;
    rear_x = -r;
    if (rear_cos < 0) {
        rear_cos += 0xfff;
    }
    width_cos = cfg->width;
    width_cos *= cos;
    rear_z = rear_cos >> 0xc;
    if (width_cos < 0) {
        width_cos += 0xfff;
    }
    width_sin = cfg->width;
    width_sin *= sin;
    wq = (width_cos >> 0xc) + (int)((unsigned int)width_cos >> 0x1f);
    side_x = wq >> 1;
    if (width_sin < 0) {
        width_sin += 0xfff;
    }
    off = side;
    off <<= 5;
    off = (unsigned int)car - (0U - off); /* unsigned subtraction preserves GCC 2.7.2 address arithmetic sequence */
    corners = ((CarPhys *)off)->edge.pt[0];
    side_z = width_sin >> 0xc;
    t = car->pos[0];
    t -= side_x;
    t += front_x;
    corners[0].x = t;
    t = (unsigned int)width_sin >> 0x1f;
    side_z += t;
    side_z >>= 1;
    corners[0].z = car->pos[1] - side_z + front_z;
    corners[1].x = side_x + car->pos[0] + front_x;
    corners[1].z = side_z + car->pos[1] + front_z;
    corners[2].x = car->pos[0] - side_x - rear_x;
    corners[2].z = car->pos[1] - side_z - rear_z;
    corners[3].x = side_x + car->pos[0] - rear_x;
    corners[3].z = side_z + car->pos[1] - rear_z;
}

/* Copies the car's current set of body corner points into the other set. */

void car_copy_corners(CarPhys *car)
{
    int cur = car->edge_side;
    int dst = 1 - cur;
    int i;
    for (i = 0; i < 4; i++) {
        car->edge.pt[dst][i].x = car->edge.pt[cur][i].x;
        car->edge.pt[dst][i].z = car->edge.pt[cur][i].z;
    }
}

/* Sweeps the car's four body corners from their previous to their current
 * place against the course walls and reports the earliest hit. */

/* A wall probe as probe_track_walls takes it: a segment from..to in
 * 1/16 units; hit_t is where it first crosses a wall, in 1/4096 of the
 * segment, 4096 for no crossing. */
typedef struct {
    int from[3];
    int to[3];
    short hit_t;
    short pad1a;
    short hit_nz;
    short hit_nx;
    char after_hit_normal_padding[12];
} WallProbe;

#define SCRATCH_WALL_PROBES ((WallProbe *)(PSX_SCRATCHPAD_ADDR + sizeof(int)))

int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx)
{
    int cur = car->edge_side;
    int prev = 1 - cur;
    unsigned int i;
    int mask;
    short min_t;
    int best_idx;
    int bit;

    for (i = 0; i < 4; i++) {
        SCRATCH_WALL_PROBES[i].from[0] = car->edge.pt[prev][i].x << 4;
        SCRATCH_WALL_PROBES[i].from[1] = car->edge.pt[prev][i].z << 4;
        SCRATCH_WALL_PROBES[i].from[2] = 0;
        SCRATCH_WALL_PROBES[i].to[0] = car->edge.pt[cur][i].x << 4;
        SCRATCH_WALL_PROBES[i].to[1] = car->edge.pt[cur][i].z << 4;
        SCRATCH_WALL_PROBES[i].to[2] = 0;
    }
    probe_track_walls(car->course_sector, SCRATCH_WALL_PROBES);
    mask = 0;
    min_t = 4096;
    best_idx = 0;
    bit = 1;
    for (i = 0; i < 4; i++) {
        short t = SCRATCH_WALL_PROBES[i].hit_t;
        if (t != 4096) {
            mask |= bit;
            if (t < min_t) {
                best_idx = i;
                min_t = t;
            }
        }
        bit <<= 1;
    }
    *out_idx = best_idx;
    *out_t = min_t;
    if (mask == 0) {
        return 0;
    }
    car->hit_normal[0] = SCRATCH_WALL_PROBES[best_idx].hit_nz;
    car->hit_normal[1] = SCRATCH_WALL_PROBES[best_idx].hit_nx;
    return mask;
}
