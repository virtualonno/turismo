#include <sys/types.h>
#include <libgte.h>
#include "camera_view.h"

typedef DVECTOR AlignedDvector __attribute__((aligned(4)));

int vec2_normalize_q12(DVECTOR *dst, DVECTOR *src);

void camera_build_horiz_planes(CameraView *cam)
{
    AlignedDvector v;
    int frame_pad[6]; /* kept: retail binary allocates 24 B untouched stack frame slot. */
    int a, b, cx, px, h;
    unsigned int hi, lo;
    int vy0, vy1;

#define PLANES ((FrustumPlaneNormals *)cam->light_mat)
    a = cam->x0;
    b = cam->x1;
    cx = cam->cx;
    px = cam->margin_x;
    h = cam->dist;
    a -= cx;
    a -= px;
    b -= cx;
    b += px;
    hi = h << 16;
    lo = a & 0xffff;
    *(unsigned int *)&v = lo | hi;
    vec2_normalize_q12(&v, &v);
    a = v.vx;
    vy0 = v.vy;
    PLANES->ny0 = 0;
    PLANES->nx0 = vy0;
    vy0 = -a;
    PLANES->nz0 = vy0;
    v.vx = b;
    v.vy = h;
    vec2_normalize_q12(&v, &v);
    b = v.vx;
    vy1 = v.vy;
    PLANES->ny1 = 0;
    PLANES->nx2 = 0;
    PLANES->ny2 = 0;
    PLANES->nz2 = 4096;
    vy1 = -vy1;
    PLANES->nx1 = vy1;
    PLANES->nz1 = b;
#undef PLANES
}

void camera_build_vert_planes(CameraView *cam)
{
    AlignedDvector v;
    int frame_pad[6]; /* kept: retail binary allocates 24 B untouched stack frame slot. */
    int a, b, cy, py, h;
    unsigned int hi, lo;
    int vy0, vy1;

#undef PLANES
#define PLANES ((FrustumPlaneNormals *)cam->color_mat)
    a = cam->y0;
    b = cam->y1;
    cy = cam->cy;
    py = cam->margin_y;
    h = cam->dist;
    a -= cy;
    a -= py;
    b -= cy;
    b += py;
    hi = h << 16;
    lo = a & 0xffff;
    *(unsigned int *)&v = lo | hi;
    vec2_normalize_q12(&v, &v);
    a = v.vx;
    vy0 = v.vy;
    PLANES->nx0 = 0;
    PLANES->ny0 = vy0;
    vy0 = -a;
    PLANES->nz0 = vy0;
    v.vx = b;
    v.vy = h;
    vec2_normalize_q12(&v, &v);
    b = v.vx;
    vy1 = v.vy;
    PLANES->nx1 = 0;
    PLANES->nx2 = 0;
    PLANES->ny2 = 0;
    PLANES->nz2 = -4096;
    vy1 = -vy1;
    PLANES->ny1 = vy1;
    PLANES->nz1 = b;
#undef PLANES
}
