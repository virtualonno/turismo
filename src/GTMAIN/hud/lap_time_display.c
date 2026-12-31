/* Supplies the text and countdown for the lap time overlay. */
#include "font/font_decls.h"
#include "../gtmain_internal.h"

static void show_lap_time_banner(int car, int lap, int race_time, int lap_time)
{
    int rate;

    format_race_time(g_gtmain_lap_time_text_buf, lap_time);
    rate = frame_rate;
    g_gtmain_lap_banner_style_idx = 1;
    lap_time_display_frames = rate * 3;
}
