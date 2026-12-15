/* Extracted @(#)GT-ZIP compressed HUD wheel-icon TIM asset (132 B). */
#include "gtmain_internal.h"

static unsigned char k_gtmain_hud_gtzip_tim_blob[132] = {
#include "content/gtmain_wheel_icon_tim.inc"
};

/* Debug/menu panel flags (12 bytes; [8] defaults to 1):
 *   [0] disable sky pass, [1] disable track pass, [3] race loop debug flag,
 *   [4] retail course telemetry (in Nov 1997 demos also toggled packet-margin
 *       display alongside the "Danger" primitive-buffer watchdog),
 *   [6] saved/cleared/restored around Car Selection in Test Drive (unused in retail),
 *   [7] Unrestricted Track Select in Test Drive: 0 = 8 fixed tracks, non-zero =
 *       enumerate all 14 courses from SYSTEM.ENV (unused in retail; not a retail unlock),
 *   [8] start countdown enable. */
static unsigned char menu_panel_flags[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_dbg_disable_sky_flag\ng_gtmain_dbg_disable_sky_flag = menu_panel_flags\n"
    "\t.globl g_gtmain_dbg_disable_track_pass\ng_gtmain_dbg_disable_track_pass = menu_panel_flags + 1\n"
    "\t.globl g_gtmain_dbg_race_loop_flag\ng_gtmain_dbg_race_loop_flag = menu_panel_flags + 3\n"
    "\t.globl g_gtmain_dbg_course_stats_flag\ng_gtmain_dbg_course_stats_flag = menu_panel_flags + 4\n"
    "\t.globl g_gtmain_start_countdown_enable\ng_gtmain_start_countdown_enable = menu_panel_flags + 8\n");

#include "gtzip.h"

void *gtzip_unpack(void *dst, GtZip *zip);

void load_wheel_icon_tim(void)
{
    int tim_buf[2048];

    gtzip_unpack(tim_buf, (GtZip *)k_gtmain_hud_gtzip_tim_blob);
    tim_upload_image((int)&tim_buf, 0x7c01a0, -1, 0x6201a0, -1, 0);
}
