/* Recomputes a camera's window size, frustum planes, screen scale, and viewport bounds. */
#include <inline_c.h>
#include "camera_view.h"
#include "gte_inline.h"
#include "camera_frustum.h"

void camera_build_horiz_planes(CameraView *cam);
void camera_build_vert_planes(CameraView *cam);

void camera_set_frustum(CameraView *view)
{
    int scale;
    int lz;

    view->w = view->x1 - view->x0;
    view->h = view->y1 - view->y0;
    camera_build_horiz_planes(view);
    camera_build_vert_planes(view);
    scale = (view->dist << 13) / view->w;
    view->far_z = 32767;
    view->near_z = (view->dist >> 1) + 1;
    view->scale = scale;
    view->scale_sq = (int)(((long long)scale * (long long)scale) >> 12);
    /* GTE LZCS in, LZCR out: the count of leading zeros */
    gte_ldlzc(scale);
    gte_nop();
    gte_nop();
    GTE_GET_LZCR(lz);
    view->scale_log2 = 31 - lz;
}

/* Computes a camera's window edge slopes over its projection distance (4.12)
   and updates its window corners and clip bounds. */
void camera_update_viewport_bounds(CameraView *cam)
{
    cam->edge_left = ((cam->x0 - cam->cx) << 12) / cam->dist;
    cam->edge_right = ((cam->x1 - cam->cx) << 12) / cam->dist;
    cam->edge_top = ((cam->cy - cam->y0) << 12) / cam->dist;
    cam->edge_bottom = ((cam->cy - cam->y1) << 12) / cam->dist;
    cam->corners[0] = cam->x0;
    cam->corners[1] = cam->y0;
    cam->corners[2] = cam->x1;
    cam->corners[3] = cam->y0;
    cam->corners[4] = cam->x0;
    cam->corners[5] = cam->y1;
    cam->corners[6] = cam->x1;
    cam->corners[7] = cam->y1;
    cam->clip_left = cam->x0;
    cam->clip_top = cam->y0;
    cam->clip_right = cam->x1;
    cam->clip_bottom = cam->y1;
}
