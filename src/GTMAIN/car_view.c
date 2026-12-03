#include "car_view.h"
#include "camera_setup.h"
#include "race_camera.h"
#include "gt_crt.h"
#include "gtmain_internal.h"

typedef struct {
    unsigned char minimap_hide;
    unsigned char default_camera_preset;
} HudCameraOptions;

typedef struct {
    unsigned char kind;
} ActiveEventState;


void init_camera(char *cam, char *car, char *pad)
{
    CameraView *frustum_view;
    CameraView *split_view;

    frustum_view = &((RaceCamera *)cam)->view;
    split_view = &((RaceCamera *)cam)->view;
    crt_memset(cam, 0, sizeof(RaceCamera));
    ((RaceCamera *)cam)->view.x1 = 320;
    ((RaceCamera *)cam)->view.cx = 160;
    ((RaceCamera *)cam)->view.dist = 164;
    ((RaceCamera *)cam)->view.margin_x = 48;
    ((RaceCamera *)cam)->view.x0 = 0;
    ((RaceCamera *)cam)->view.y0 = 0;
    ((RaceCamera *)cam)->view.margin_y = 32;
    if (((ActiveEventState *)&g_gtmain_active_event_kind)->kind != 2) {
        ((RaceCamera *)cam)->view.y1 = 240;
        ((RaceCamera *)cam)->view.cy = 104;
    } else {
        split_view->y1 = 120;
        split_view->cy = 52;
    }
    camera_build_frustum(frustum_view);
    ((RaceCamera *)cam)->car = (CarSlot *)car;
    ((RaceCamera *)cam)->pad = (PlayerPad *)pad;
    ((RaceCamera *)cam)->proj_dist = 214;
#if defined(VERSION_US) || defined(VERSION_EU)
    ((RaceCamera *)cam)->chase_view = ((HudCameraOptions *)&g_gtmain_hud_minimap_hide_flag)->default_camera_preset;
    ((RaceCamera *)cam)->chase_view_cur = ((HudCameraOptions *)&g_gtmain_hud_minimap_hide_flag)->default_camera_preset;
#else
    if (((HudCameraOptions *)&g_gtmain_hud_minimap_hide_flag)->default_camera_preset != 0) {
        ((RaceCamera *)cam)->chase_view = 1;
        ((RaceCamera *)cam)->chase_view_cur = 1;
    }
#endif
}
