#include "total_time.h"
#include "lap_time_list.h"
#include "license_description.h"
#include "gtmain_internal.h"

extern void *g_gtmain_ot_cur_prio2_hud;
extern char g_gtmain_car_slots[];
void draw_meter(int ctx, int x, int y, char *car);
void draw_lap_time_banner();
void draw_race_status_banner(int ot, int y, void *context);
void draw_race_title_countdown(int ot, int y, int caption);

void draw_license_test_hud(void)
{
    int ot;
    int v2;

    ot = (int)g_gtmain_ot_cur_prio2_hud;
    draw_race_title_countdown(ot, 0x44, -1);
#ifdef VERSION_EU
    draw_total_time(ot, 0x10, 0x08);
    draw_lap_time_list(ot, 0x10, 0x1e);
#else
    draw_total_time(ot, 0x10, 0x10);
    draw_lap_time_list(ot, 0x10, 0x26);
#endif
    draw_lap_time_banner();
    v2 = (int)g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(ot, 0xee, 0x9e, v2);
#else
    draw_meter(ot, 0xee, 0x96, v2);
#endif
    draw_race_status_banner(ot, 0x44, v2);
}

enum {
    LIC_HUD_PHASE_DESC = 1,
    LIC_HUD_PHASE_TRANS_SELECT = 2,
    LIC_HUD_PHASE_RESULT = 4
};

void draw_license_overlay(void)
{
    int phase;

    phase = *(short *)&g_gtmain_finish_phase;
    switch (phase) {
    case LIC_HUD_PHASE_DESC:
        draw_license_test_description();
        break;
    case LIC_HUD_PHASE_TRANS_SELECT:
        draw_license_transmission_select();
        break;
    case LIC_HUD_PHASE_RESULT:
        draw_license_result_screen();
        break;
    default:
        draw_license_test_hud();
        break;
    }
}
