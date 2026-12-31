/* Extracted @(#)GT-ZIP compressed HUD wheel-icon TIM asset (132 B). */
#include "../gtmain_internal.h"
#include "cd/cd_decls.h"


static unsigned char k_gtmain_hud_gtzip_tim_blob[132] = {
#include "content/gtmain_wheel_icon_tim.inc"
};

/* Debug/menu panel flags (12 bytes; start countdown defaults to 1):
 *   disable_sky_flag, disable_track_pass, unused, race_loop_flag,
 *   course_stats_flag (in Nov 1997 demos also toggled packet-margin
 *   display alongside the "Danger" primitive-buffer watchdog),
 *   test-drive flags (unused in retail), start_countdown_enable. */
signed char g_gtmain_dbg_disable_sky_flag = 0;
signed char g_gtmain_dbg_disable_track_pass = 0;
static unsigned char s_gtmain_dbg_panel_reserved = 0;
unsigned char g_gtmain_dbg_race_loop_flag = 0;
unsigned char g_gtmain_dbg_course_stats_flag = 0;
static unsigned char s_gtmain_dbg_test_drive_mode = 0;
static unsigned char s_gtmain_dbg_test_drive_car_select = 0;
static unsigned char s_gtmain_dbg_test_drive_all_courses = 0;
signed char g_gtmain_start_countdown_enable = 1;
static unsigned char s_gtmain_dbg_panel_tail_0 = 0;
static unsigned char s_gtmain_dbg_panel_tail_1 = 0;
static unsigned char s_gtmain_dbg_panel_tail_2 = 0;



void load_wheel_icon_tim(void)
{
    int tim_buf[2048];

    gtzip_unpack(tim_buf, (GtZip *)k_gtmain_hud_gtzip_tim_blob);
    tim_upload_image((int)&tim_buf, 0x7c01a0, -1, 0x6201a0, -1, 0);
}
