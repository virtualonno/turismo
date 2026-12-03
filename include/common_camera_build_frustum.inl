/* Recomputes a camera's screen scale and its view-volume edges from its window. */
void camera_build_frustum(void *cam)
{
    common_camera_set_frustum(cam);
    common_camera_update_viewport_bounds(cam);
}
