#include "../car_physics.h"
#include "math/gt_phys_math.h"
#include "../gtmain_domain_decls.h"

void car_clear_proximity(CarPhys *car)
{
    int i;
    car->slipstream_in = 0;
    car->lane_blocked = 0;
    for (i = 0; i < 8; i++) {
        car->lane_clear[i] = 0;
    }
}

/* Evaluates 8-sector AI traffic clearance, forward closing-rate lane blocks, and slipstream draft gain (Q12 up to 4096) between two cars. */
int car_update_proximity(CarPhys *a, CarPhys *b)
{
    int dist;
    CarCfg *ca = &a->cfg;
    CarCfg *cb = &b->cfg;
    int dx, dy, dz;
    int rel_dx, rel_dy, rel_dz;
    int ax, ay, bx, by;
    int a_front, a_rear, b_front, b_rear;
    int a_halfw, b_halfw;
    int va[3];
    int vb[3];
    int dv[3];

    if (a->collision_disabled != 0) return 0;
    if (b->collision_disabled != 0) return 0;
    if (a->line == 4) return 0;
    if (b->line == 4) return 0;
    if ((a->flags_3a & 0x10) != (b->flags_3a & 0x10)) return 0;

    dx = a->pos[0] - b->pos[0];
    dy = a->pos[1] - b->pos[1];
    dz = a->pos[2] - b->pos[2];
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    if (dz < 0) dz = -dz;
    if (dx < dy) {
        int t = dx;
        dx = dy;
        dy = t;
    }
    if (dx < dz) {
        int swap_dx = dx;
        dx = dz;
        dz = swap_dx;
    }
    if (dy < dz) {
        dist = dx + ((dy + dz) >> 2);
        if (dist > 0x64000) return 0;
    } else {
        dist = dx + ((dy + dz) >> 2);
        if (dist > 0x64000) return 0;
    }

    {
        int ha = ca->height;
        int hb = cb->height;
        rel_dz = b->pos[2] - a->pos[2];
        if (rel_dz < -(hb + 20480) || rel_dz > ha + 20480) return 0;
    }

    rel_dx = b->pos[0] - a->pos[0];
    rel_dy = b->pos[1] - a->pos[1];

    ax = FMUL32(a->axis_x[0], rel_dx) + FMUL32(a->axis_x[1], rel_dy) + FMUL32(a->axis_x[2], rel_dz);
    ay = FMUL32(a->axis_y[0], rel_dx) + FMUL32(a->axis_y[1], rel_dy) + FMUL32(a->axis_y[2], rel_dz);
    bx = -(FMUL32(b->axis_x[0], rel_dx) + FMUL32(b->axis_x[1], rel_dy) + FMUL32(b->axis_x[2], rel_dz));
    by = -(FMUL32(b->axis_y[0], rel_dx) + FMUL32(b->axis_y[1], rel_dy) + FMUL32(b->axis_y[2], rel_dz));

    a_front = ca->front_len;
    a_rear = ca->rear_len;
    a_halfw = ca->width;
    b_front = cb->front_len;
    b_rear = cb->rear_len;
    b_halfw = cb->width;

    va[0] = a->vel[0];
    va[1] = a->vel[1];
    va[2] = a->vel[2];
    vb[0] = b->vel[0];
    vb[1] = b->vel[1];
    vb[2] = b->vel[2];

    if (dist <= 0x14000) {

        dv[0] = vb[0] - va[0];
        dv[1] = vb[1] - va[1];
        dv[2] = vb[2] - va[2];

        if (ax > b_rear + a_front) {
            if (ay < -(a_halfw + b_halfw) / 2) {
                a->lane_clear[1] = 2;
            } else if (ay > (a_halfw + b_halfw) / 2) {
                a->lane_clear[2] = 2;
            } else {
                a->lane_clear[0] = 2;
                if (ay > 0) {
                    a->lane_clear[2] = 1;
                } else {
                    a->lane_clear[1] = 1;
                }
            }
        } else if (ax < -(b_front + a_rear)) {
            if (ay < -(a_halfw + b_halfw) / 2) {
                a->lane_clear[5] = 2;
            } else if (ay > (a_halfw + b_halfw) / 2) {
                a->lane_clear[6] = 2;
            } else {
                a->lane_clear[7] = 2;
                if (ay > 0) {
                    a->lane_clear[6] = 1;
                } else {
                    a->lane_clear[5] = 1;
                }
            }
        } else if (ay < 0) {
            a->lane_clear[3] = 2;
            if (ax > 0) {
                a->lane_clear[1] = 1;
            } else {
                a->lane_clear[5] = 1;
            }
        } else {
            a->lane_clear[4] = 2;
            if (ax > 0) {
                a->lane_clear[2] = 1;
            } else {
                a->lane_clear[6] = 1;
            }
        }

        if (bx > a_rear + b_front) {
            if (by < -(a_halfw + b_halfw) / 2) {
                b->lane_clear[1] = 2;
            } else if (by > (a_halfw + b_halfw) / 2) {
                b->lane_clear[2] = 2;
            } else {
                b->lane_clear[0] = 2;
                if (by > 0) {
                    b->lane_clear[2] = 1;
                } else {
                    b->lane_clear[1] = 1;
                }
            }
        } else if (bx < -(a_front + b_rear)) {
            if (by < -(a_halfw + b_halfw) / 2) {
                b->lane_clear[5] = 2;
            } else if (by > (a_halfw + b_halfw) / 2) {
                b->lane_clear[6] = 2;
            } else {
                b->lane_clear[7] = 2;
                if (by > 0) {
                    b->lane_clear[6] = 1;
                } else {
                    b->lane_clear[5] = 1;
                }
            }
        } else if (by < 0) {
            b->lane_clear[3] = 2;
            if (bx > 0) {
                b->lane_clear[1] = 1;
            } else {
                b->lane_clear[5] = 1;
            }
        } else {
            b->lane_clear[4] = 2;
            if (bx > 0) {
                b->lane_clear[2] = 1;
            } else {
                b->lane_clear[6] = 1;
            }
        }

        if (a->state != CAR_PHYS_PLAYER || a->drive_mode != DRIVE_RACE) {
            int gap = ax - b_rear - a_front;
            if (gap > 0 && ay > -(a_halfw + b_halfw) && ay < (a_halfw + b_halfw)) {
                int rvx = FMUL(a->axis_x[0], dv[0]) + FMUL(a->axis_x[1], dv[1]) + FMUL(a->axis_x[2], dv[2]);
                if (rvx < -40968) {
                    a->lane_blocked = 4096;
                } else if (rvx < -1138) {
                    if ((gap << 12) / (-rvx) < 12288) {
                        a->lane_blocked = 2048;
                    }
                }
                if (a->lane_blocked == 0 && gap < 4096) {
                    a->lane_blocked = 1024;
                }
            }
        }

        if (b->state != CAR_PHYS_PLAYER || b->drive_mode != DRIVE_RACE) {
            int gap = bx - a_rear - b_front;
            if (gap > 0 && by > -(a_halfw + b_halfw) && by < (a_halfw + b_halfw)) {
                int rvx = -(FMUL(b->axis_x[0], dv[0]) + FMUL(b->axis_x[1], dv[1]) + FMUL(b->axis_x[2], dv[2]));
                if (rvx < -40968) {
                    b->lane_blocked = 4096;
                } else if (rvx < -1138) {
                    if (-((gap << 12) / rvx) < 12288) {
                        b->lane_blocked = 2048;
                    }
                }
                if (b->lane_blocked == 0 && gap < 4096) {
                    b->lane_blocked = 1024;
                }
            }
        }
    }

    if (a->slipstream_in != 4096) {
        int spd = b->fwd_speed;
        if (spd > 0x1bc88 && bx < 0 && bx > -spd && by > -b_halfw && by < b_halfw) {
            a->slipstream_in += (int)(((long long)(bx + spd) << 12) / (long long)spd);
            if (a->slipstream_in > 4096) {
                a->slipstream_in = 4096;
            }
        }
    }

    if (b->slipstream_in != 4096) {
        int spd = a->fwd_speed;
        if (spd > 0x1bc88 && ax < 0 && ax > -spd && ay > -a_halfw && ay < a_halfw) {
            b->slipstream_in += (int)(((long long)(ax + spd) << 12) / (long long)spd);
            if (b->slipstream_in > 4096) {
                b->slipstream_in = 4096;
            }
        }
    }

    return 0;
}
