#include "car_physics.h"
#include "gtmain_internal.h"
#include "gt_phys_math.h"

extern int g_gtmain_phys_dt_fixed;
extern int frame_rate;

void car_update_time_step(CarPhys *car)
{
    if (car->mass == 4096) {
        car->dt = g_gtmain_phys_dt_fixed;
        car->inv_dt = frame_rate << 12;
    } else {
        car->dt = (car->mass * g_gtmain_phys_dt_fixed) / 4096;
        car->inv_dt = (frame_rate << 24) / car->mass;
    }
}

extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern short g_gtmain_coll_toi_frac[6][5];
extern signed char g_gtmain_coll_contact_edge[6][5];
extern signed char g_gtmain_coll_contact_face[6][5];
extern int g_gtmain_coll_buf_idx;

void car_collision_reset(void)
{
    int i, j, k, l, m;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 5; k++) {
                for (l = 0; l < 4; l++) {
                    g_gtmain_coll_corner_valid[i][j][k][l] = 0;
                    for (m = 0; m < 2; m++) {
                        g_gtmain_coll_local_corners[i][j][k][l][m] = 0;
                    }
                    g_gtmain_coll_toi_frac[j][k] = 4096;
                    g_gtmain_coll_contact_edge[j][k] = -1;
                    g_gtmain_coll_contact_face[j][k] = -1;
                }
            }
        }
    }
    g_gtmain_coll_buf_idx = 1;
}

void car_collision_clear_car(int idx, int count)
{
    int b, r, i, c;
    for (b = 0; b < 2; b++) {
        r = idx;
        for (i = 0; i < count - 1; i++) {
            for (c = 0; c < 4; c++) {
                g_gtmain_coll_corner_valid[b][r][i][c] = 0;
            }
        }
        for (r = 0; r < count; r++) {
            if (r != idx) {
                i = (idx < r) ? idx : idx - 1;
                for (c = 0; c < 4; c++) {
                    g_gtmain_coll_corner_valid[b][r][i][c] = 0;
                }
            }
        }
    }
}

static inline void project_opponent_corners_for_car(CarSlot *cars, int i, int count)
{
    CarPhys *sub_i = &cars[i].phys;
    int j, k, c, m;
    int pos_i[3];
    int delta[3];
    int buf = g_gtmain_coll_buf_idx;

    if (sub_i->collision_disabled != 0 || sub_i->line == 4) {
        return;
    }
    k = 0;
    {
        int ang = (unsigned short)sub_i->yaw & 0xfff;
        int sin_a = gt_sin_tbl[ang];
        int cos_a = gt_cos_tbl[ang];

        for (j = 0; j < count; j++) {
            if (i == j) {
                continue;
            }
            {
                CarSlot *cj = &cars[j];
                CarPhys *sub_j = &cj->phys;
                if (cj->phys.collision_disabled == 0 && cj->phys.line != 4) {
                    for (m = 0; m < 3; m++) {
                        pos_i[m] = sub_i->pos[m];
                    }
                    {
                        int dz = sub_j->pos[2] - pos_i[2];
                        if (((-8192 - dz) ^ (8192 - dz)) > 0) {
                            for (c = 0; c < 4; c++) {
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                            }
                        } else {
                            for (c = 0; c < 4; c++) {
                                int limit;
                                for (m = 0; m < 2; m++) {
                                    delta[m] = sub_j->edge.xy[sub_j->edge_side][c][m] - pos_i[m];
                                }
                                limit = 0x24000;
                                if (sub_i->state != 4 && sub_j->state != 4) {
                                    limit = 0x10000;
                                }
                                if (!gt_in_sym_limit(delta[0], limit) || !gt_in_sym_limit(delta[1], limit)) {
                                    g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                                    continue;
                                }
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 1;
                                g_gtmain_coll_local_corners[buf][i][k][c][0] = ({ long long _p = (long long)(cos_a) * (delta[0]); if (_p < 0) _p += 4095; (int)(_p >> 12); }) + ({ long long _p = (long long)(sin_a) * (delta[1]); if (_p < 0) _p += 4095; (int)(_p >> 12); });
                                g_gtmain_coll_local_corners[buf][i][k][c][1] = ({ long long _p = (long long)(-sin_a) * (delta[0]); if (_p < 0) _p += 4095; (int)(_p >> 12); }) + ({ long long _p = (long long)(cos_a) * (delta[1]); if (_p < 0) _p += 4095; (int)(_p >> 12); });
                            }
                        }
                    }
                }
                k++;
            }
        }
    }
}

void car_collision_project_corners(CarSlot *cars, int count)
{
    int i;
    g_gtmain_coll_buf_idx = 1 - g_gtmain_coll_buf_idx;
    for (i = 0; i < count; i++) {
        project_opponent_corners_for_car(cars, i, count);
    }
}

#define OUTCODE_61F1C(x, y, ymax, ymin, xmin, xmax) ({ \
    int _c = 0; \
    if ((y) >= (ymax)) _c |= 8; \
    if ((y) <= (ymin)) _c |= 4; \
    if ((x) <= (xmin)) _c |= 2; \
    if ((x) >= (xmax)) _c |= 1; \
    _c; \
})

static int car_collision_sweep_pair(int i, int k, CarPhys *sub, int *out_c, int *out_edge)
{
    int best_t = 4096;
    int buf = g_gtmain_coll_buf_idx;
    int best_c = -1;
    int best_edge = -1;
    int y_max = sub->cfg.front_len;
    int y_min_neg = sub->cfg.rear_len;
    int x_max = sub->cfg.width / 2;
    int c;

    for (c = 0; c < 4; c++) {
        int x0, y0, x1, y1;
        int code0, code1, diff;

        if ((signed char)g_gtmain_coll_corner_valid[1 - buf][i][k][c] == 0) {
            continue;
        }
        if ((signed char)g_gtmain_coll_corner_valid[buf][i][k][c] == 0) {
            continue;
        }

        x0 = g_gtmain_coll_local_corners[1 - buf][i][k][c][0];
        y0 = g_gtmain_coll_local_corners[1 - buf][i][k][c][1];
        code0 = OUTCODE_61F1C(x0, y0, y_max, -y_min_neg, -x_max, x_max);
        if (code0 == 0) {
            continue;
        }

        x1 = g_gtmain_coll_local_corners[buf][i][k][c][0];
        y1 = g_gtmain_coll_local_corners[buf][i][k][c][1];
        code1 = OUTCODE_61F1C(x1, y1, y_max, -y_min_neg, -x_max, x_max);
        if ((code0 & code1) != 0) {
            continue;
        }

        diff = code0 ^ code1;
        if (diff & 8) {
            int t = ((long long)(y_max - y0) << 12) / (long long)(y1 - y0);
            if (t < best_t) {
                int ix = x0 + ({ int _t = t * (x1 - x0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-x_max - ix) ^ (x_max - ix)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 0;
                }
            }
        }
        if (diff & 4) {
            int t = ((long long)(-y_min_neg - y0) << 12) / (long long)(y1 - y0);
            if (t < best_t) {
                int ix = x0 + ({ int _t = t * (x1 - x0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-x_max - ix) ^ (x_max - ix)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 1;
                }
            }
        }
        if (diff & 2) {
            int t = ((long long)(-x_max - x0) << 12) / (long long)(x1 - x0);
            if (t < best_t) {
                int iy = y0 + ({ int _t = t * (y1 - y0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-y_min_neg - iy) ^ (y_max - iy)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 2;
                }
            }
        }
        if (diff & 1) {
            int t = ((long long)(x_max - x0) << 12) / (long long)(x1 - x0);
            if (t < best_t) {
                int iy = y0 + ({ int _t = t * (y1 - y0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-y_min_neg - iy) ^ (y_max - iy)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 3;
                }
            }
        }
    }

    *out_c = best_c;
    *out_edge = best_edge;
    return best_t;
}

void car_collision_detect_pairs(CarSlot *cars, int count)
{
    int i, j, k;
    int a, b;

    for (i = 0; i < count; i++) {
        CarPhys *sub = &cars[i].phys;
        if (cars[i].phys.collision_disabled == 0 && cars[i].phys.line != 4) {
            k = 0;
            for (j = 0; j < count; j++) {
                if (i != j) {
                    CarSlot *cj = cars + j;
                    if (cj->phys.collision_disabled == 0 && cj->phys.line != 4) {
                        g_gtmain_coll_toi_frac[i][k] = car_collision_sweep_pair(i, k, sub, &a, &b);
                        g_gtmain_coll_contact_edge[i][k] = a;
                        g_gtmain_coll_contact_face[i][k] = b;
                    }
                    k++;
                }
            }
        }
    }
}

typedef struct {
    int vec[3];
    int vec_align_padding;
    short disp[3];
    short disp_align_padding;
    short norm[3];
    short norm_align_padding;
} CollWork;

typedef struct {
    char pad[0xb4];
    int a[4];
    int b[4];
} ScratchPad;

#define SPAD ((ScratchPad *)0x1f800000)

enum {
    COLL_FACE_POS_X = 0,
    COLL_FACE_NEG_X = 1,
    COLL_FACE_NEG_Y = 2,
    COLL_FACE_POS_Y = 3
};

enum {
    COLL_CAR_STATE_FIXED = 4
};

void car_collision_resolve(CarSlot *cars, int count)
{
    int i, j, k;
    CarPhys *carA;
    CarPhys *carB;
    CollWork work;
    int outA, outB;

    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++) {
            short toi_ij = g_gtmain_coll_toi_frac[i][j];
            short toi_ji = g_gtmain_coll_toi_frac[j][i - 1];
            short t;
            int edge;
            int face;
            int imp_mag;
            short wA, wB;

            if (toi_ij == 4096 && toi_ji == 4096) {
                continue;
            }
            t = toi_ji;
            if (toi_ij <= toi_ji) {
                carA = &cars[i].phys;
                carB = &cars[j].phys;
                edge = (signed char)g_gtmain_coll_contact_edge[i][j];
                face = (signed char)g_gtmain_coll_contact_face[i][j];
                t = toi_ij;
            } else {
                carA = &cars[j].phys;
                carB = &cars[i].phys;
                edge = (signed char)g_gtmain_coll_contact_edge[j][i - 1];
                face = (signed char)g_gtmain_coll_contact_face[j][i - 1];
            }
            {
                short pen = 4096 - t;

                switch (face) {
                case COLL_FACE_POS_X:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = carA->axis_x[k];
                    }
                    break;
                case COLL_FACE_NEG_X:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = -carA->axis_x[k];
                    }
                    break;
                case COLL_FACE_NEG_Y:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = -carA->axis_y[k];
                    }
                    break;
                case COLL_FACE_POS_Y:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = carA->axis_y[k];
                    }
                    break;
                }

                imp_mag = 0;
                for (k = 0; k < 3; k++) {
                    imp_mag += FMUL(work.norm[k], FMUL(carA->mass, carA->vel[k]) - FMUL(carB->mass, carB->vel[k]));
                }
                imp_mag = (int)(((long long)imp_mag << 12) / (carA->mass + carB->mass));
                for (k = 0; k < 3; k++) {
                    work.vec[k] = FMUL(work.norm[k], imp_mag);
                }

                if (imp_mag < 0) {
                    imp_mag = -imp_mag;
                }
                {
                    int dmg;
                    if (carA->state != COLL_CAR_STATE_FIXED && carB->state != COLL_CAR_STATE_FIXED) {
                        dmg = imp_mag * 164;
                    } else {
                        dmg = imp_mag * 41;
                    }
                    imp_mag = dmg / 4096;
                }
                carA->impact += imp_mag;
                carB->impact += imp_mag;

                wA = 4096;
                wB = 4096;
                if (carA->state == COLL_CAR_STATE_FIXED) {
                    carB->hit_normal[0] = work.norm[1];
                    carB->hit_normal[1] = -work.norm[0];
                    carB->hit_edge = edge;
                    carB->hit_response = 0;
                    car_wall_hit_response(carB);
                    wB = 8192;
                    wA = 0;
                    carA->collision_flags |= 2;
                    carB->collision_flags |= 1;
                } else if (carB->state == COLL_CAR_STATE_FIXED) {
                    wA = wB + wA;
                    wB = 0;
                    carA->collision_flags |= 1;
                    carB->collision_flags |= 2;
                } else {
                    carA->collision_flags |= 2;
                    carB->collision_flags |= 2;
                }

                if (carA->state == COLL_CAR_STATE_FIXED || carB->state == COLL_CAR_STATE_FIXED) {
                    for (k = 0; k < 3; k++) {
                        carA->vel[k] -= FMUL(wA, work.vec[k]);
                        carB->vel[k] += FMUL(wB, work.vec[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int n = (work.norm[k] * 5690) / 4096;
                        carA->vel[k] -= FMUL(wA, n);
                        carB->vel[k] += FMUL(wB, n);
                    }
                    for (k = 0; k < 3; k++) {
                        work.disp[k] = (g_gtmain_phys_dt_fixed * FMUL(pen, work.vec[k])) / 65536;
                    }
                    for (k = 0; k < 3; k++) {
                        carA->pos[k] -= FMUL(wA, work.disp[k]);
                        carB->pos[k] += FMUL(wB, work.disp[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int s = work.norm[k] >> 5;
                        carA->pos[k] -= (wA * s) / 4096;
                        carB->pos[k] += (wB * s) / 4096;
                    }
                } else {
                    int rA, rB;
                    int sn;

                    for (k = 0; k < 3; k++) {
                        carA->vel[k] -= FMUL(wA, work.vec[k]);
                        carB->vel[k] += FMUL(wB, work.vec[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int n = (work.norm[k] * 5690) / 4096;
                        carA->vel[k] -= FMUL(wA, n);
                        carB->vel[k] += FMUL(wB, n);
                    }
                    for (k = 0; k < 3; k++) {
                        work.disp[k] = (g_gtmain_phys_dt_fixed * FMUL(pen, work.vec[k])) / 65536;
                    }

                    SPAD->a[0] = -FMUL(wA, work.disp[0]);
                    SPAD->a[1] = -FMUL(wA, work.disp[1]);
                    SPAD->a[2] = -FMUL(wA, work.disp[2]);
                    SPAD->b[0] = FMUL(wB, work.disp[0]);
                    SPAD->b[1] = FMUL(wB, work.disp[1]);
                    SPAD->b[2] = FMUL(wB, work.disp[2]);
                    SPAD->a[3] = 0;
                    SPAD->b[3] = 0;

                    sn = (short)(work.norm[0] >> 3);
                    SPAD->a[0] -= FMUL(wA, sn);
                    SPAD->b[0] += FMUL(wB, sn);
                    sn = (short)(work.norm[1] >> 3);
                    SPAD->a[1] -= FMUL(wA, sn);
                    SPAD->b[1] += FMUL(wB, sn);
                    sn = (short)(work.norm[2] >> 3);
                    SPAD->a[2] -= FMUL(wA, sn);
                    SPAD->b[2] += FMUL(wB, sn);

                    rA = car_advance_check_wall(carA, SPAD->a, &outA, ADVANCE_PUSH);
                    rB = car_advance_check_wall(carB, SPAD->b, &outB, ADVANCE_PUSH);
                    if (rA != 0 && rB == 0) {
                        int p = wA * outA;
                        int sc = p / 4096;
                        for (k = 0; k < 3; k++) {
                            carB->pos[k] += FMUL(sc, work.disp[k]);
                        }
                    } else if (rA == 0 && rB != 0) {
                        int p = wB * outB;
                        int sc = p / 4096;
                        for (k = 0; k < 3; k++) {
                            carA->pos[k] -= FMUL(sc, work.disp[k]);
                        }
                    }
                }
            }
        }
    }
}

void car_update_corners(CarPhys *car);

static inline void car_reproject_other_corners(CarSlot *cars, int i, int count)
{
    CarPhys *sub_i = &cars[i].phys;
    int j, k, c, m;
    int pos_i[3];
    int delta[3];
    int buf = g_gtmain_coll_buf_idx;

    if (sub_i->collision_disabled != 0 || sub_i->line == 4) {
        return;
    }
    k = 0;
    {
        int ang = (unsigned short)sub_i->yaw & 0xfff;
        int sin_a = gt_sin_tbl[ang];
        int cos_a = gt_cos_tbl[ang];

        for (j = 0; j < count; j++) {
            if (i == j) {
                continue;
            }
            {
                CarSlot *cj = &cars[j];
                CarPhys *sub_j = &cj->phys;
                if (cj->phys.collision_disabled == 0 && cj->phys.line != 4) {
                    for (m = 0; m < 3; m++) {
                        pos_i[m] = sub_i->pos[m];
                    }
                    {
                        int dz = sub_j->pos[2] - pos_i[2];
                        if (((-8192 - dz) ^ (8192 - dz)) > 0) {
                            for (c = 0; c < 4; c++) {
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                            }
                        } else {
                            for (c = 0; c < 4; c++) {
                                int limit;
                                for (m = 0; m < 2; m++) {
                                    delta[m] = sub_j->edge.xy[sub_j->edge_side][c][m] - pos_i[m];
                                }
                                limit = 0x24000;
                                if (sub_i->state != 4 && sub_j->state != 4) {
                                    limit = 0x10000;
                                }
                                if (!gt_in_sym_limit(delta[0], limit) || !gt_in_sym_limit(delta[1], limit)) {
                                    g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                                    continue;
                                }
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 1;
                                g_gtmain_coll_local_corners[buf][i][k][c][0] = FMUL(cos_a, delta[0]) + FMUL(sin_a, delta[1]);
                                g_gtmain_coll_local_corners[buf][i][k][c][1] = FMUL(-sin_a, delta[0]) + FMUL(cos_a, delta[1]);
                            }
                        }
                    }
                }
                k++;
            }
        }
    }
}

void car_collision_reproject_hits(CarSlot *cars, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        CarPhys *sub_i = &cars[i].phys;
        if ((sub_i->collision_flags & 2) != 0) {
            car_update_corners(sub_i);
            car_reproject_other_corners(cars, i, count);
        }
    }
}

enum {
    COLL_SIDE_NONE = -1,
    COLL_SIDE_FRONT = 0,
    COLL_SIDE_REAR = 1,
    COLL_SIDE_LEFT = 2,
    COLL_SIDE_RIGHT = 3
};

void car_collision_separate(CarSlot *cars, int count)
{
    int i, j, k;
    int cx[4];
    int cz[4];
    int hit[4];
    int norm[2];

    for (i = 0; i < count; i++) {
        CarPhys *pi = &cars[i].phys;
        CarCfg *b = &cars[i].phys.cfg;
        int front = (b->front_len * 15) / 16;
        int rear = (b->rear_len * 15) / 16;
        int half_w = (b->width * 15) / 32;
        int m;

        for (m = 0; m < 2; m++) {
            pi->external_force[m] = 0;
        }

        if (pi->collision_disabled == 0 && pi->line != 4) {
            k = 0;
            for (j = 0; j < count; j++) {
                if (i != j) {
                    CarPhys *pj = &cars[j].phys;
                    if (pj->collision_disabled == 0 && pj->line != 4) {
                        int any_hit = 0;
                        int c;
                        for (c = 0; c < 4; c++) {
                            hit[c] = 0;
                            if ((signed char)g_gtmain_coll_corner_valid[g_gtmain_coll_buf_idx][i][k][c] != 0) {
                                int lx = g_gtmain_coll_local_corners[g_gtmain_coll_buf_idx][i][k][c][0];
                                if (lx < half_w && lx > -half_w) {
                                    int lz = g_gtmain_coll_local_corners[g_gtmain_coll_buf_idx][i][k][c][1];
                                    if (lz < front && lz > -rear) {
                                        any_hit = 1;
                                        cx[c] = lx;
                                        cz[c] = lz;
                                        hit[c] = 1;
                                    }
                                }
                            }
                        }

                        if (any_hit) {
                            short cos_y = gt_cos_tbl[(unsigned short)pi->yaw & 0xfff];
                            short sin_y = gt_sin_tbl[(unsigned short)pi->yaw & 0xfff];
                            int rx = ({ long long _t = (long long)cos_y * (long long)(pj->pos[0] - pi->pos[0]); if (_t < 0) _t += 4095; (int)(_t >> 12); })
                                   + ({ long long _t = (long long)sin_y * (long long)(pj->pos[1] - pi->pos[1]); if (_t < 0) _t += 4095; (int)(_t >> 12); });
                            int rz = -({ long long _t = (long long)sin_y * (long long)(pj->pos[0] - pi->pos[0]); if (_t < 0) _t += 4095; (int)(_t >> 12); })
                                   + ({ long long _t = (long long)cos_y * (long long)(pj->pos[1] - pi->pos[1]); if (_t < 0) _t += 4095; (int)(_t >> 12); });
                            int max_pen;
                            int side;
                            int abs_rx = (rx < 0) ? -rx : rx;
                            int abs_rz = (rz < 0) ? -rz : rz;

                            max_pen = 0;
                            side = COLL_SIDE_NONE;
                            if (abs_rz < abs_rx) {
                                int n;
                                for (n = 0; n < 4; n++) {
                                    if (hit[n]) {
                                        int d = (rx > 0) ? (half_w - cx[n]) : (half_w + cx[n]);
                                        int pen = (d << 12) / (half_w * 2);
                                        if (pen > max_pen) {
                                            max_pen = pen;
                                            side = (rx > 0) ? COLL_SIDE_RIGHT : COLL_SIDE_LEFT;
                                        }
                                    }
                                }
                            } else {
                                int n;
                                for (n = 0; n < 4; n++) {
                                    if (hit[n]) {
                                        int pen;
                                        if (rz > 0) pen = ((front - cz[n]) << 12) / (front + rear);
                                        else pen = ((rear + cz[n]) << 12) / (front + rear);
                                        if (pen > max_pen) {
                                            max_pen = pen;
                                            side = (rz > 0) ? COLL_SIDE_FRONT : COLL_SIDE_REAR;
                                        }
                                    }
                                }
                            }

                            if (max_pen != 0) {
                                int force;
                                int a;
                                switch (side) {
                                case COLL_SIDE_FRONT:
                                    norm[0] = -sin_y;
                                    norm[1] = cos_y;
                                    break;
                                case COLL_SIDE_REAR:
                                    norm[0] = sin_y;
                                    norm[1] = -cos_y;
                                    break;
                                case COLL_SIDE_RIGHT:
                                    norm[0] = cos_y;
                                    norm[1] = sin_y;
                                    break;
                                case COLL_SIDE_LEFT:
                                    norm[0] = -cos_y;
                                    norm[1] = -sin_y;
                                    break;
                                }

                                max_pen += 2048;
                                if (max_pen > 4096) {
                                    max_pen = 4096;
                                }
                                force = ({ long long _t = (long long)max_pen * 313601; if (_t < 0) _t += 4095; (int)(_t >> 12); });

                                for (a = 0; a < 2; a++) {
                                    int imp = ({ long long _t = (long long)force * norm[a]; if (_t < 0) _t += 4095; (int)(_t >> 12); });
                                    if (pj->state == 4) {
                                        pi->external_force[a] -= imp * 2;
                                    } else if (pi->state == 4) {
                                        pj->external_force[a] += imp * 2;
                                    } else {
                                        pj->external_force[a] += imp;
                                        pi->external_force[a] -= imp;
                                    }
                                }
                            }
                        }
                    }
                    k++;
                }
            }
        }
    }
}

void car_progress_diff(CarPhys *car0, CarPhys *car1, int *lap_diff, int *progress_diff)
{
    int lap0;
    int lap1;
    int laps;
    int progress;

    lap0 = car0->lap;
    if (car0->flags_3a & 2) {
        lap0--;
    }
    lap1 = car1->lap;
    if (car1->flags_3a & 2) {
        lap1--;
    }
    laps = lap0 - lap1;
    progress = car0->course_dist - car1->course_dist;
    if (laps > 0 && progress < 0) {
        laps--;
        progress += *g_gtmain_track_nodes_ptr;
    } else if (laps < 0 && progress > 0) {
        laps++;
        progress -= *g_gtmain_track_nodes_ptr;
    }
    *lap_diff = laps;
    *progress_diff = progress;
}
