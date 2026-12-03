#include "race_camera.h"
#include "gtmain_internal.h"
#include "vector_math.h"
/* The race camera's countdown update: car_mode drops to 0 once fewer than two countdown seconds remain. */


void camera_update_countdown(RaceCamera *cam)
{
    if (start_countdown_seconds < 2) {
        cam->car_mode = 0;
    }
    camera_update_start_intro(cam);
}


/* Camera mode 2: circles the followed car, turning 16 angle units a frame. */
void camera_orbit_car(RaceCamera *cam)
{
    CarSlot *car;
    unsigned short yaw;
    unsigned short track_pos;
    short *mat;
    int offset[3];

    car = cam->car;
    yaw = cam->orbit_yaw;
    track_pos = car->track_pos;
    cam->orbit_yaw = yaw + 16;
    cam->orbit_pitch = -64;
    cam->orbit_dist = -0x58000;
    cam->orbit_proj_dist = 214;
    cam->track_pos = track_pos;
    camera_set_projection((int)cam, 214);
    mat = &cam->mat.m[0][0];
    offset[0] = 0;
    offset[1] = 0x10000;
    offset[2] = cam->orbit_dist;
    rotation_from_yxz(mat, cam->orbit_yaw, cam->orbit_pitch, 0);
    rotate_vector_long(offset, mat, offset);
    cam->pos.x = car->world_pos[0] + offset[0];
    cam->pos.y = car->world_pos[1] + offset[1];
    cam->pos.z = car->world_pos[2] + offset[2];
}

void camera_update_driver(RaceCamera *cam);

void camera_update_car(char *cam)
{
    switch (cam[0xfd]) {
    case 0:
        camera_update_driver(cam);
        break;
    case 1:
        camera_update_countdown(cam);
        break;
    case 2:
        camera_orbit_car(cam);
        break;
    }
}
