/* The race camera record and the course's camera events that place it. */

#ifndef GTMAIN_RACE_CAMERA_H
#define GTMAIN_RACE_CAMERA_H

#include <sys/types.h>
#include <libgte.h>
#include "camera_path.h"
#include "camera/camera_view.h"
#include "car_physics.h"
#include "input/player_pad.h"

/* RaceCamera.mode */
enum CameraMode {
    CAMERA_MODE_NONE,
    CAMERA_MODE_COURSE, /* placed by the course's camera events */
    CAMERA_MODE_CAR     /* placed relative to the followed car */
};

/* A race camera: where it looks from and the car it follows. */
typedef struct RaceCamera {
    CameraView view;
    Vec3i pos;
    unsigned char pad_0[8];
    MATRIX mat;
    unsigned char pad_1[8];
    CarSlot *car;
    PlayerPad *controller;
    int prev_t[5]; /* mat.t and the 8 bytes after it, as of the previous update */
    Vec3i prev_pos;
    Vec3i delta_pos;
    SVECTOR move_dir;
    int speed;
    short track_pos;
    short mode;
    short hide_hud;
    unsigned char pad_2[3];
    signed char car_mode; /* 1 during the start countdown, 2 orbiting the car */
    char in_car;
    char look_back;
    signed char replay_angle;
    unsigned char pad_3[1];
    short chase_view;     /* the chase view the pad selects; 0 is from the car */
    short chase_view_cur; /* the chase view shown, stepping toward chase_view */
    short proj_dist;      /* camera_set_projection's distance */
    short orbit_yaw;
    short orbit_pitch;
    int orbit_dist;
    int orbit_proj_dist;
} RaceCamera;

/* CameraEvent.type: how the course camera is placed while the event is current. */
enum CameraEventType {
    CAMERA_EVENT_PATH,
    CAMERA_EVENT_FIXED,
    CAMERA_EVENT_PRESET,
    CAMERA_EVENT_ZOOM
};

/* A course camera event, current for laps lap_min..lap_max while the car's
   course distance lies in [start, end); the type's parameters follow it. */
typedef struct CameraEvent {
    unsigned short type;
    unsigned short lap_min;
    unsigned short lap_max;
    unsigned short sector;
    int start;
    int end;
} CameraEvent;

extern CameraEvent *camera_event;
extern Vec3i g_gtmain_chase_view_offsets[];

RaceCamera *camera_leading_car_preview(void);
void camera_update_start_intro(RaceCamera *cam);
void camera_update_chase(RaceCamera *cam);

extern void camera_place_car_angle(RaceCamera *cam, int angle, int fov);
extern void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode);
extern void camera_update(RaceCamera *cam);

#endif
