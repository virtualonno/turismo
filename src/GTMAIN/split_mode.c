#include "split_mode.h"
#include "camera_setup.h"
#include "race_camera.h"
#include "gtmain_internal.h"

extern char g_gtmain_p1_camera_state[];

void update_split_mode(void)
{
    RaceCamera *cam0 = (RaceCamera *)g_gtmain_p1_camera_state;
    RaceCamera *cam1 = cam0 + 1;
    int mode = SPLIT_HALVES;
    int old;
    int y1;
    int cy;

    if (cam0->mode == CAMERA_MODE_COURSE && cam1->mode == CAMERA_MODE_COURSE &&
        cam0->hide_hud != 0 && cam1->hide_hud != 0) {
        mode = SPLIT_SHARED;
    }
    old = g_gtmain_split_screen_flag;
    g_gtmain_split_screen_flag = mode;
    if (mode != old) {
        y1 = 240;
        cy = 104;
        if (mode == SPLIT_HALVES) {
            y1 = 120;
            cy = 52;
        }
        cam0->view.y1 = y1;
        cam0->view.cy = cy;
        cam1->view.y1 = y1;
        cam1->view.cy = cy;
        camera_build_frustum(cam0);
        camera_build_frustum(cam1);
    }
}
