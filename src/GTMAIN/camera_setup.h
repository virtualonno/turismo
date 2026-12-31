#ifndef GTMAIN_CAMERA_SETUP_H
#define GTMAIN_CAMERA_SETUP_H

#include "camera/camera_view.h"

void camera_build_frustum(CameraView *cam);
void camera_build_view_rotation(void *camera, void *basis);

#endif
