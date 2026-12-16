#ifndef COURSE_SECTORS_H
#define COURSE_SECTORS_H

#include "../src/GTMAIN/race_camera.h"
#include "../src/GTMAIN/course_data.h"

extern CameraEvent *camera_event_find(int lap, int course_dist);
extern int *course_grid_pos(int slot);
extern void course_set_pointers(CourseData *data);

#endif
