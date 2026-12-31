#ifndef GTMAIN_LICENSE_RESULT_STATE_H
#define GTMAIN_LICENSE_RESULT_STATE_H

#include "gt_race_manifests.h"
#include "race/record_entry.h"
#include "../machine_get.h"
#include "car/car_decls.h"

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
    char pad_0[26];
    unsigned short timer;
    char pad_1[4];
    unsigned char title_anim_blink_parity;
    char after_blink_parity_align;
    short title_anim_countdown;
    union {
        MachineGetState machine_get;
        struct {
            char pad_2[12];
            struct CarPreviewPose spin_object;
        } view;
    } body;
};

extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];

#endif
