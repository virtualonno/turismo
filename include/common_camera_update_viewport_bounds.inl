/* Computes a camera's window edge slopes over its projection distance (4.12)
   and updates its window corners and clip bounds. */
#include "camera_view.h"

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
