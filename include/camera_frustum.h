#ifndef CAMERA_FRUSTUM_H
#define CAMERA_FRUSTUM_H

#include "camera_view.h"

extern void camera_set_frustum(CameraView *view);
extern void camera_update_viewport_bounds(CameraView *cam);

#endif
