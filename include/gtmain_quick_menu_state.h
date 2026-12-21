#ifndef GTMAIN_QUICK_MENU_STATE_H
#define GTMAIN_QUICK_MENU_STATE_H

#include "car_preview_pose.h"

struct GtmainQuickMenuState {
    int title;
    signed char medal;
    char index;
    char license;
    char event;
    signed char result;
    char show_image;
    unsigned char flags;
    signed char session;
    signed char session_count;
    signed char show_car_flag;
    char name[14];
    unsigned char pad_0[10];
    unsigned short result_timer;
    unsigned short timer;
    unsigned char pad_1[2];
    unsigned char title_anim_blink_parity;
    char after_blink_parity_align;
    short title_anim_countdown;
    unsigned char machine_get_buf[12];
    struct CarPreviewPose spin_object;
};

#endif
