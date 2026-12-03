/* Recomputes a camera's screen scale and its view-volume edges from its window. */
#include "camera_view.h"
void camera_set_frustum(CameraView *view);
void camera_update_viewport_bounds(CameraView *cam);

void camera_build_frustum(CameraView *cam)
{
    camera_set_frustum(cam);
    camera_update_viewport_bounds(cam);
}
