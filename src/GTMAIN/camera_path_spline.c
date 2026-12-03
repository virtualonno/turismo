/* Evaluate a cubic camera path. */

#include "camera_path.h"

void camera_path_spline(SplinePath *path, Vec3i *out)
{
    int i;
    int total = 0;
    int count = path->path.count;
    int rem;
    int t, u1, u2, u3;
    SplineSeg *seg;

    for (i = 0; i < count; i++) {
        total += path->segs[i].weight;
    }
    if (total == 0 || count < 2) {
        *out = path->segs[0].pos;
        return;
    }
    rem = (int)(((long long)total * g_gtmain_camera_event_frac_q12) >> 12);
    for (i = 0; i < count; i++) {
        total = path->segs[i].weight;
        if (rem < total) {
            break;
        }
        rem -= total;
    }
    if (total != 0) {
        t = ((long long)rem * 4096) / total;
    } else {
        t = 0;
    }
    if (t < 0) {
        t = 0;
    } else if (t >= 4096) {
        t = 4096;
    }
    u1 = t << 12;
    u2 = (int)(((long long)u1 * u1) >> 24);
    u3 = (int)(((long long)u2 * u1) >> 24);
    seg = &path->segs[i];
    out->x = seg->pos.x + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cx[0]) >> 24) +
         (((long long)u2 * seg->cx[1]) >> 24) +
         (((long long)u1 * seg->cx[2]) >> 24))) >> 24);
    out->y = seg->pos.y + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cy[0]) >> 24) +
         (((long long)u2 * seg->cy[1]) >> 24) +
         (((long long)u1 * seg->cy[2]) >> 24))) >> 24);
    out->z = seg->pos.z + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cz[0]) >> 24) +
         (((long long)u2 * seg->cz[1]) >> 24) +
         (((long long)u1 * seg->cz[2]) >> 24))) >> 24);
}
