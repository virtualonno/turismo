#include "race_camera.h"
#include "vector_math.h"
#include "gtmain_internal.h"

/* Course camera: place the camera at the position, rotation and projection the current event fixes. */


typedef struct FixedCameraEvent {
    CameraEvent event;
    int fov;
    Vec3i pos;
    SVECTOR rot;
} FixedCameraEvent;

int update_course_sector(int sector, int *pos);

void camera_place_fixed(RaceCamera *cam)
{
    FixedCameraEvent *event;

    event = (FixedCameraEvent *)camera_event;
    camera_set_projection(cam, event->fov);
    cam->pos = event->pos;
    rotation_from_yxz(cam->mat.m[0], event->rot.vy, event->rot.vx, event->rot.vz);
    cam->track_pos = update_course_sector(event->event.sector, &cam->pos);
}

/* Course camera: place the camera at one of the car-relative presets the current event names. */


typedef struct PresetCameraEvent {
    CameraEvent event;
    unsigned short preset;
    unsigned short dist;
} PresetCameraEvent;

void camera_place_car_angle(RaceCamera *cam, int angle, int fov);

void camera_place_preset(RaceCamera *cam)
{
    PresetCameraEvent *event;

    event = (PresetCameraEvent *)camera_event;
    camera_place_car_angle((char *)cam, event->preset, event->dist);
}

/* Course camera: move along the event's path, aim at the car and set the projection
   distance from the car's distance so the car keeps its size on screen. */


typedef struct ZoomCameraEvent {
    CameraEvent event;
    unsigned short dist_max;
    unsigned short dist_min;
    unsigned short scale;
    unsigned char before_path_padding[6];
    CameraPath path;
} ZoomCameraEvent;

struct CarSize {
    unsigned char lead_padding[0x4c];
    short shift;
    short size;
};

int camera_distance(VECTOR *dir);

void camera_place_zoom(RaceCamera *cam)
{
    CarSlot *car;
    ZoomCameraEvent *event;
    struct CarSize *size;
    int *cam_pos;
    VECTOR dir;
    int shift;
    int dist;
    int dist_max;
    int dist_min;

    cam_pos = &cam->pos.x;
    car = cam->car;
    event = (ZoomCameraEvent *)camera_event;
    size = car->data->size;
    camera_sample_path((Vec3i *)cam_pos, &event->path);
    cam->track_pos = update_course_sector(event->event.sector, cam_pos);
    dir.vx = car->pose[0].pos.x - cam->pos.x;
    dir.vy = car->pose[0].pos.y - cam->pos.y;
    dir.vz = car->pose[0].pos.z - cam->pos.z;
    dir.vy += 0xcccc;
    rotation_from_direction(&cam->mat, &dir.vx);
    dist = camera_distance(&dir);
    shift = size->shift - 16;
    dist *= 10496;
    if (shift >= 0) {
        dist >>= shift;
    } else {
        dist <<= -shift;
    }
    dist /= size->size;
    dist *= event->scale;
    dist >>= 12;
    dist_max = event->dist_max;
    dist_min = event->dist_min;
    if (dist > dist_max) {
        dist = dist_max;
    } else if (dist < dist_min) {
        dist = dist_min;
    }
    camera_set_projection((CameraView *)cam, dist);
}
