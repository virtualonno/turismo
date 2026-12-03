#include "gtmain_internal.h"
#include "race_timing.h"


void draw_lap_time_banner(void)
{
    int frames;
    int v2;

    frames = lap_time_display_frames;
    if (frames != 0) {
        v2 = g_gtmain_lap_banner_style_idx;
        draw_lap_record_banner(v2, g_gtmain_lap_time_text_buf);
    }
}


void draw_race_gap_banner(void)
{
    if (gap_display_frames) {
        draw_split_time_delta(gap_text);
    }
}
