#include "race_camera.h"
#include "gtmain_internal.h"
#include "split_mode.h"
/* How the active race camera sees a player's car: 0 not shown to it, 2 from inside the car,
   1 when the camera is placed relative to the car it follows. */


int car_camera_visibility(CarSlot *car)
{
    int driver;
    RaceCamera *cam;

    driver = car->driver;
    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    if (driver >= 3) {
        return 0;
    }
    if (driver <= 0) {
        return 0;
    }
    if (car != cam->car && g_gtmain_split_screen_flag == SPLIT_NONE) {
        return 0;
    }
    if (cam->in_car == 0) {
        return cam->mode == CAMERA_MODE_CAR;
    } else {
        return 2;
    }
}

/* Whether the active race camera is riding in the given car. */


int car_is_bumper_camera(CarSlot *car)
{
    RaceCamera *cam;
    int in_car;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    if (car == cam->car) {
        in_car = cam->in_car;
    } else {
        in_car = 0;
    }
    return in_car;
}
