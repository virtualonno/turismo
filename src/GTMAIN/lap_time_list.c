#include "lap_times.h"
#include "lap_time_list.h"
#include "gtmain_internal.h"
#include "race_font.h"
/* Lap time list on the race HUD. */

extern int g_gtmain_race_lap_limit;
void font_draw_mono_string(int ot, int x, int y, char *s);
int font_set_face();
int font_set_tint();
int font_print_string();
int format_race_time();

void draw_lap_time_list(int ot, int x, int y)
{
    int count;
    int start;
    int i;
    char text[32];
    int time_ms;
#if defined(VERSION_US) || defined(VERSION_EU)
    extern char g_gtmain_str_hud_lap_time[];
#endif

    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_lap_time);
#else
    font_print_string(ot, x, y, "Lap Time");
#endif
    count = *(short *)&g_gtmain_race_lap_limit;
    start = g_gtmain_recorded_lap_count;
    if (count == 0)
        count = 100;
    if (start >= count)
        start = count - 1;
    start -= 2;
    if (start < 0)
        start = 0;
    if (count >= 3)
        count = 3;
    for (i = 0; i < count; i++) {
        time_ms = g_gtmain_lap_times_ms[start + i];
        format_race_time(text, time_ms);
        y += 10;
        font_draw_mono_string(ot, x, y, text);
    }
}


void reset_total_record(void)
{
    if (replay_mode != 1) {
        *(char *)&g_gtmain_new_total_record_flag = 0;
    }
    format_race_time(&g_gtmain_car_staging_buf_1[0x1e010], g_gtmain_best_total_record_ms);
}


void update_total_record(int time)
{
    int record;

    record = g_gtmain_best_total_record_ms;
    if (record == 0 || (unsigned char)((unsigned int)time < record) != 0) {
        g_gtmain_best_total_record_ms = time;
        format_race_time(g_gtmain_hud_total_record_str, time);
        *(char *)&g_gtmain_new_total_record_flag = 1;
    }
}

/* The record total time on the race HUD. */

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_hud_total_record[];
#endif

void draw_total_record(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_total_record);
#else
    font_print_string(ot, x, y, "Total Record");
#endif
    font_draw_mono_string(ot, x, y + 0xa, g_gtmain_hud_total_record_str);
}

/* Clearing the new-fastest-lap mark and setting the fastest lap's text. */


void reset_fastest_lap(void)
{
    if (replay_mode != 1) {
        *(char *)&g_gtmain_new_best_lap_flag = 0;
    }
    format_race_time(&g_gtmain_car_staging_buf_1[0x1e020], g_gtmain_best_lap_record_ms);
}

/* Keeping the race's fastest lap: its time, its text and the new-record mark. */


void update_fastest_lap(int time)
{
    int record;

    record = g_gtmain_best_lap_record_ms;
    if (record == 0 || (unsigned char)((unsigned int)time < record) != 0) {
        g_gtmain_best_lap_record_ms = time;
        format_race_time((int)g_gtmain_hud_fastest_lap_str, time);
        *(char *)&g_gtmain_new_best_lap_flag = 1;
    }
}

/* The fastest lap on the race HUD. */


#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_hud_fastest_lap[];
#endif

void draw_fastest_lap(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_fastest_lap);
#else
    font_print_string(ot, x, y, "Fastest Lap");
#endif
    font_draw_mono_string(ot, x, y + 0xa, g_gtmain_hud_fastest_lap_str);
}
