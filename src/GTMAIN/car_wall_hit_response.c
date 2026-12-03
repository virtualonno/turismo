#include "car_physics.h"

extern int frame_rate;

void car_wall_hit_response(CarPhys *car)
{
    int nx;
    int nz;
    int dx;
    int dz;
    long long dot_x, dot_z, cross_x, cross_z;
    int px, pz;
    int lim;
    int steer;
    int side;
    int index;
    int other;
    int norm_x, norm_z;
    int gain;
    side = car->edge_side;
    index = car->hit_edge;
    nx = car->hit_normal[1];
    other = 1 - side;
    px = -nx;
    dx = car->edge[side][index].x - car->edge[other][index].x;
    dot_x = (long long)px * dx;
    nz = car->hit_normal[0];
    pz = nz;
    dz = car->edge[side][index].z - car->edge[other][index].z;
    if (dot_x < 0) {
        dot_x += 4095;
    }
    dot_x >>= 12;
    dot_z = (long long)pz * dz;
    if (dot_z < 0) {
        dot_z += 4095;
    }
    norm_z = dot_z >> 12;
    if ((int)dot_x + norm_z > 0) {
        return;
    }
    cross_x = (long long)nz * dx;
    if (cross_x < 0) {
        cross_x += 4095;
    }
    cross_x >>= 12;
    cross_z = (long long)nx * dz;
    if (cross_z < 0) {
        cross_z += 4095;
    }
    norm_z = cross_z >> 12;
    norm_x = (int)cross_x + norm_z;
    gain = frame_rate;
    lim = 4096 / gain;
    steer = norm_x * gain;
    steer /= 2048;
    if (steer > 64) {
        steer = 64;
    } else if (steer < -64) {
        steer = -64;
    }
    car->hit_response = (lim < norm_x || norm_x < -lim) ? steer : 0;
}
