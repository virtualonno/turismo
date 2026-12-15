#include "gt_config.h"
#include "car_physics.h"
#include "total_time.h"
#include "lap_times.h"
#include "race_timing.h"
#include "gtmain_internal.h"

extern short g_gtmain_car0_lap_count;
extern char g_gtmain_car_slots[];

void update_race_timers(void)
{
    CarSlot *player = (CarSlot *)g_gtmain_car_slots;
    int count = g_gtmain_car0_lap_count;
    int limit = g_gtmain_race_lap_limit;

    if (count != 0)
        --count;
    if (limit == 0)
        limit = 100;
    if (count < limit) {
#if GT_LOCALE_EU
        set_total_time(g_gtmain_race_clock_ticks);
        set_current_lap_time(g_gtmain_race_clock_ticks - player->phys.lap_start_time);
#else
        set_total_time((unsigned int)g_gtmain_race_clock_ticks / 3);
        set_current_lap_time((unsigned int)g_gtmain_race_clock_ticks / 3 - player->phys.lap_start_time);
#endif
    }
    if (g_gtmain_finish_phase == 0) {
        int value = player->phys.speedometer;
        if (g_gtmain_session_max_speed < value)
            g_gtmain_session_max_speed = value;
    }
    if (lap_time_display_frames != 0)
        --lap_time_display_frames;
    if (gap_display_frames != 0)
        --gap_display_frames;
}

void draw_lap_time_banner(void)
{
    int frames;
    int style_idx;

    frames = lap_time_display_frames;
    if (frames != 0) {
        style_idx = g_gtmain_lap_banner_style_idx;
        draw_lap_record_banner(style_idx, g_gtmain_lap_time_text_buf);
    }
}

void draw_race_gap_banner(void)
{
    if (gap_display_frames) {
        draw_split_time_delta(gap_text);
    }
}
