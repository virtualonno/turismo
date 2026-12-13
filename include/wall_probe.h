#ifndef WALL_PROBE_H
#define WALL_PROBE_H

/* Segment endpoints in sixteenths. dist is the earliest crossing in Q12,
 * or 4096 for no crossing. The intersection code also writes the normal. */
typedef struct WallProbe {
    int x0;
    int z0;
    int after_start_padding;
    int x1;
    int z1;
    int after_end_padding;
    int dist;
    short hit_x;
    short hit_z;
    short lx0;
    short lz0;
    short lz1;
    short lx1;
    short neg_dz;
    short dx;
} WallProbe;

#endif
