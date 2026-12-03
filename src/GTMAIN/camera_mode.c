#include "race_camera.h"


/* Sets a race camera's mode: 0 none, 1 course, 2 the car (its start intro while the
   countdown shows 2 or more), 3 the car, orbiting it. */
#include "gtmain_internal.h"
enum {
    CAMERA_SELECT_NONE = 0,
    CAMERA_SELECT_COURSE = 1,
    CAMERA_SELECT_CAR = 2,
    CAMERA_SELECT_ORBIT = 3
};

void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode)
{
    int countdown;

    switch (mode) {
    case CAMERA_SELECT_NONE:
        cam->mode = CAMERA_MODE_NONE;
        break;
    case CAMERA_SELECT_COURSE:
        cam->mode = CAMERA_MODE_COURSE;
        cam->car_mode = 0;
        break;
    case CAMERA_SELECT_CAR:
        countdown = start_countdown_seconds;
        cam->mode = CAMERA_MODE_CAR;
        if (countdown >= 2) {
            cam->car_mode = 1;
        } else {
            cam->car_mode = 0;
        }
        break;
    case CAMERA_SELECT_ORBIT:
        cam->mode = CAMERA_MODE_CAR;
        cam->car_mode = 2;
        break;
    }
}
