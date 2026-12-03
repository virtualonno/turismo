void common_camera_set_frustum() __asm__("camera_set_frustum");
void common_camera_update_viewport_bounds() __asm__("camera_build_window_slopes");
#include "common_camera_build_frustum.inl"
