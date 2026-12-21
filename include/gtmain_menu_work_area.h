#ifndef GTMAIN_MENU_WORK_AREA_H
#define GTMAIN_MENU_WORK_AREA_H

#include "car_preview_pose.h"

struct GtmainMenuWorkArea {
    unsigned char flags;
    unsigned char _unk_0x01[3];
    void *records;
    unsigned char _unk_0x08[20];
    char name[12];
    short phase;
    unsigned char _unk_0x2a[2];
    struct CarPreviewPose pose;
    unsigned short tick;
    unsigned char _unk_0x46[450];
    struct RecordsTabBarItem items[21];
};

extern char g_gtmain_menu_work_area[];

#endif
