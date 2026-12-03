#include "car_physics.h"
#include "gtmain_internal.h"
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
    corners = ((CarPhys *)off)->edge[0];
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
        car->edge[dst][i].x = car->edge[cur][i].x;
        car->edge[dst][i].z = car->edge[cur][i].z;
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

#define SCRATCH_WALL_PROBES ((WallProbe *)0x1f800004)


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
        SCRATCH_WALL_PROBES[i].from[0] = car->edge[prev][i].x << 4;
        SCRATCH_WALL_PROBES[i].from[1] = car->edge[prev][i].z << 4;
        SCRATCH_WALL_PROBES[i].from[2] = 0;
        SCRATCH_WALL_PROBES[i].to[0] = car->edge[cur][i].x << 4;
        SCRATCH_WALL_PROBES[i].to[1] = car->edge[cur][i].z << 4;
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
