/* Recomputes a camera's screen scale and its view-volume edges from its window. */
#include "camera_view.h"
#include "camera_frustum.h"

void camera_build_frustum(CameraView *cam)
{
    camera_set_frustum(cam);
    camera_update_viewport_bounds(cam);
}
