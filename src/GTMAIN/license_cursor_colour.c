#include "gtmain_internal.h"
#include "license_test_info.h"
#include "course_data.h"
#include "race_ctrl.h"
#include "race_camera.h"

int license_cursor_colour(int code)
{
    unsigned int count = g_gtmain_license_ui_phase;
    unsigned int level = count & 7;
    if (count & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}

extern signed char g_gtmain_license_ui_choice;
extern unsigned short g_gtmain_p1_pad_held;
extern signed char g_gtmain_license_desc_scroll_max;

int license_screen_input(void)
{
    unsigned short pressed;
    int choice;
    unsigned short held;
    int count;
    tick_license_cursor_blink();
    update_license_scroll();
    pressed = g_gtmain_p1_pad_pressed;
    choice = g_gtmain_license_ui_choice;
    held = g_gtmain_p1_pad_held;
    count = g_gtmain_license_ui_choice_count;
    if (pressed & 0x80) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice--;
        if (choice == -1) {
            choice = count - 1;
        }
    }
    if (pressed & 0x20) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice++;
        if (choice >= count) {
            choice = 0;
        }
    }
    g_gtmain_license_ui_choice = choice;
    if (g_gtmain_license_desc_scroll_vel == 0) {
        if (held & 0x10) {
            if (g_gtmain_license_desc_scroll_row != 0) {
                g_gtmain_license_desc_scroll_vel = -3;
            }
        } else if (held & 0x40) {
            if (g_gtmain_license_desc_scroll_row < g_gtmain_license_desc_scroll_max) {
                g_gtmain_license_desc_scroll_vel = 3;
            }
        }
    }
    if (pressed & 0x6000) {
        play_race_sfx(4);
        return 1;
    }
    return 0;
}

extern struct LicenseTestInfo *k_gtmain_license_test_tables[3];


struct LicenseTestInfo *current_license_test(void)
{
    int test = g_gtmain_active_round_or_license_test;

    /* byte-scaled stride preserves exact 24-byte shift-add addressing */
    return (struct LicenseTestInfo *)(test * 24 + (int)k_gtmain_license_test_tables[g_gtmain_active_series_or_license_class]);
}

extern unsigned char g_gtmain_car_slots[];
extern unsigned char g_gtmain_p1_camera_state[];
extern short g_gtmain_finish_phase;
extern unsigned char g_gtmain_pause_active;
extern signed char g_gtmain_license_test_outcome;
extern short g_gtmain_race_lap_limit;
void camera_set_mode(void *, void *, int);

enum {
    LIC_START_FINISH_NONE = 0
};

enum {
    LIC_START_MODE_STOP_ZONE = 1,
    LIC_START_MODE_LAPS = 3,
    LIC_START_MODE_SECTORS = 4
};

void start_license_test(void)
{
    unsigned char *car = g_gtmain_car_slots;
    int mode;
    int target, limit;
    g_gtmain_finish_phase = LIC_START_FINISH_NONE;
    camera_set_mode(car, g_gtmain_p1_camera_state, CAMERA_MODE_CAR);
    g_gtmain_pause_active = 0;
    mode = current_license_test()->mode;
    limit = 0;
    g_gtmain_license_test_outcome = 0;
    target = 0;
    switch (mode) {
    case LIC_START_MODE_STOP_ZONE:
        target = g_gtmain_course_data_ptr->gap_points[0];
        limit = g_gtmain_course_data_ptr->gap_points[1];
        break;
    case LIC_START_MODE_LAPS:
        target = g_gtmain_race_lap_limit;
        limit = 150;
        break;
    case LIC_START_MODE_SECTORS:
        target = 5;
        break;
    }
    race_ctrl_init(mode, (CarPhys *)(car + 40), target, limit);
}

#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_max = 0;
asm("\t.globl g_gtmain_license_desc_scroll_max\ng_gtmain_license_desc_scroll_max = license_scroll_max\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_subpx = 0;
signed char g_gtmain_license_desc_scroll_vel = 0;
#else
extern signed char g_gtmain_license_desc_scroll_subpx;
extern signed char g_gtmain_license_desc_scroll_vel;
asm("\t.extern\tg_gtmain_license_desc_scroll_vel, 1\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_result = 0;
int license_result_medal = 0;
asm("\t.globl g_gtmain_license_test_outcome\ng_gtmain_license_test_outcome = license_result\n"
    "\t.globl g_gtmain_license_test_trophy\ng_gtmain_license_test_trophy = license_result_medal\n");
#endif

void reset_license_scroll(void)
{
    g_gtmain_license_desc_scroll_row = 0;
    g_gtmain_license_desc_scroll_subpx = 0;
    g_gtmain_license_desc_scroll_vel = 0;
}
