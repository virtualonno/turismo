#include "camera_view.h"
#include "gtos_internal.h"

void vec2_normalize(struct FrustumPlaneVec *, struct FrustumPlaneVec *);

void camera_calc_v_planes(CameraView *cam)
{
    struct FrustumPlaneVec v;
    int pad[6];
    int a, b, cy, py, h;
    unsigned int hi, lo;
    int vy0, vy1;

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
    vec2_normalize(&v, &v);
    a = v.x;
    vy0 = v.y;
    PLANES->nx0 = 0;
    PLANES->ny0 = vy0;
    vy0 = -a;
    PLANES->nz0 = vy0;
    v.x = b;
    v.y = h;
    vec2_normalize(&v, &v);
    b = v.x;
    vy1 = v.y;
    PLANES->nx1 = 0;
    PLANES->nx2 = 0;
    PLANES->ny2 = 0;
    PLANES->nz2 = -4096;
    vy1 = -vy1;
    PLANES->ny1 = vy1;
    PLANES->nz1 = b;
#undef PLANES
}
