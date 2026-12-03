#include "camera_view.h"

void camera_update_viewport_bounds(CameraView *cam) __asm__("camera_calc_edges");
#include "common_camera_update_viewport_bounds.inl"
