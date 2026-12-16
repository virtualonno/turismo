#ifndef COURSE_CAMERA_H
#define COURSE_CAMERA_H

#include <sys/types.h>
#include <libgte.h>
#include "../src/GTMAIN/race_camera.h"

extern int camera_distance(VECTOR *dir);
extern void camera_update_course(RaceCamera *cam);

#endif
