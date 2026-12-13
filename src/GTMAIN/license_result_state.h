#ifndef GTMAIN_LICENSE_RESULT_STATE_H
#define GTMAIN_LICENSE_RESULT_STATE_H

#include "machine_get.h"
#include "car_preview_pose.h"

/* The license result screens' state, kept in g_gtmain_quick_menu_state while they run. */
struct LicenseResultState {
    int title;
    union {
        signed char medal;
        unsigned char medal_u;
    } rank;
    signed char name_entry_slot;
    unsigned char license_class;
    unsigned char test;
    signed char choice;
    char show_image;
    unsigned char flags;
    char next_test;
    char before_timer_padding[26];
    unsigned short timer;
    char after_timer_padding[4];
    unsigned char title_anim_blink_parity;
    char after_blink_parity_align;
    short title_anim_countdown;
    union {
        MachineGetState machine_get;
        struct {
            char before_spin_object_padding[12];
            struct CarPreviewPose spin_object;
        } view;
    } body;
};

#endif
