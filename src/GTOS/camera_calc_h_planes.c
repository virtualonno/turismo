#include "camera_view.h"
#include "gtos_internal.h"

void vec2_normalize(struct FrustumPlaneVec *, struct FrustumPlaneVec *);

void camera_calc_h_planes(CameraView *cam)
{
    struct FrustumPlaneVec v;
    int pad[6];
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
    vec2_normalize(&v, &v);
    a = v.x;
    vy0 = v.y;
    PLANES->ny0 = 0;
    PLANES->nx0 = vy0;
    vy0 = -a;
    PLANES->nz0 = vy0;
    v.x = b;
    v.y = h;
    vec2_normalize(&v, &v);
    b = v.x;
    vy1 = v.y;
    PLANES->ny1 = 0;
    PLANES->nx2 = 0;
    PLANES->ny2 = 0;
    PLANES->nz2 = 4096;
    vy1 = -vy1;
    PLANES->nx1 = vy1;
    PLANES->nz1 = b;
#undef PLANES
}
