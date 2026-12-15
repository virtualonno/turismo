#ifndef GTMAIN_QUICK_MENU_STATE_H
#define GTMAIN_QUICK_MENU_STATE_H

#include "car_preview_pose.h"

struct GtmainQuickMenuState {
    unsigned char _unk_0x00[5];
    char index;
    char license;
    char event;
    signed char result;
    char show_image;
    unsigned char flags;
    signed char session;
    signed char session_count;
    unsigned char _unk_0x0d[1];
    char name[14];
    unsigned char _unk_0x1c[12];
    unsigned short timer;
    unsigned char _unk_0x2a[2];
    unsigned char title_anim_blink_parity;
    char after_blink_parity_align;
    short title_anim_countdown;
    unsigned char _unk_0x30[12];
    struct CarPreviewPose spin_object;
};

#endif
