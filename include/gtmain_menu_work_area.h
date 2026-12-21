#ifndef GTMAIN_MENU_WORK_AREA_H
#define GTMAIN_MENU_WORK_AREA_H

#include "car_preview_pose.h"
#include "scroll_menu.h"

union GtmainMenuWorkArea {
    struct {
        unsigned char flags;
        unsigned char pad_0[27];
        char machine_get_buf[12];
        short phase;
        unsigned char pad_1[2];
        struct CarPreviewPose pose;
        unsigned short tick;
    } champ;
    struct {
        unsigned char flags;
        unsigned char pad_0[3];
        void *records;
        struct ScrollMenuItem rows[64];
        struct RecordsTabBarItem items[21];
    } time_records;
};

extern char g_gtmain_menu_work_area[];

#endif
