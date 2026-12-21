#ifndef GTMENU_CAR_PREVIEW_H
#define GTMENU_CAR_PREVIEW_H

#include "car_model_load.h"
#include "../src/GTMENU/rotary_car.h"

struct MenuCarRequest;
extern int car_preview_color_count_gtmenu(int car_slot);
extern int car_preview_get_color_gtmenu(int car_slot);
extern void car_preview_next_color_gtmenu(int car_slot);
extern int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);
extern void car_preview_set_viewport(unsigned short *viewport);
extern short g_gtmenu_showroom_cam_pitch;
extern short g_gtmenu_showroom_color_idx;
extern CarModelLoadEntry g_gtmenu_car_preview_slots[16];

#endif
