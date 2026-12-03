#include "car_physics.h"
#include "gt_crt.h"
#include "lap_time_list.h"
#include "lap_times.h"
#include "race_font.h"
#include "total_time.h"
#include "gtmain_internal.h"

/* Raw and formatted total race time. */

char *format_race_time(char *buf, unsigned int time_ms);

void reset_total_time(void)
{
    if (replay_mode == 0) {
        set_total_time(-1);
    } else {
        format_race_time(&g_gtmain_car_staging_buf_1[0x1e000], total_time_ms);
    }
}

void set_total_time(int time_ms)
{
    if (replay_mode == 0) {
        total_time_ms = time_ms;
        format_race_time(&g_gtmain_car_staging_buf_1[0x1e000], time_ms);
    }
}

/* Total time on the race HUD. */

void font_draw_mono_string(int ot, int x, int y, char *s);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
extern char g_gtmain_hud_total_time_str[16];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char total_time_label[];
#else
const char total_time_label[12] = "Total Time";
#endif

void draw_total_time(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
    font_print_string(ot, x, y, (int)total_time_label);
    font_draw_mono_string(ot, x, y + 10, g_gtmain_hud_total_time_str);
}

/* Reset the race lap-time list and peak speed. */

void reset_lap_times(void)
{
    int replay = replay_mode;
    g_gtmain_session_max_speed = 0;
    g_gtmain_recorded_lap_count = 0;
    if (replay == 0) {
        int i;
        for (i = 0; i < LAP_TIME_CAPACITY; i++) {
            g_gtmain_lap_times_ms[i] = -1;
        }
    }
}

/* Append a time to the race lap-time list. */

void add_lap_time(int time_ms)
{
    int count = g_gtmain_recorded_lap_count;
    if (count < LAP_TIME_CAPACITY) {
        g_gtmain_lap_times_ms[count++] = time_ms;
    }
    g_gtmain_recorded_lap_count = count;
}

/* Update the live time in the current lap's slot. */

void set_current_lap_time(int time_ms)
{
    int replay = replay_mode;
    int idx = g_gtmain_recorded_lap_count;

    if (replay == 0 && idx < LAP_TIME_CAPACITY) {
        g_gtmain_lap_times_ms[idx] = time_ms;
    }
}

/* Lap time list on the race HUD. */

extern short g_gtmain_race_lap_limit;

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

void clear_distance_checkpoint_times(void)
{
    crt_memset((int)g_gtmain_dist_checkpoint_times, 0, 0x14);
}

extern short g_gtmain_lap_banner_style_idx;
extern short lap_time_display_frames;
extern char g_gtmain_lap_time_text_buf[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_dist_checkpoint_times[];
extern int frame_rate;
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void start_speed_test_goal(void);
struct CarPhys;
void car_mark_finished(struct CarPhys *car);

void record_distance_checkpoint(int player, int index, int value)
{
    int showTime;
    CarSlot *entry;
    int mode;
    int update;
    int scale;

    if (player == 0) {
        *(int *)(g_gtmain_dist_checkpoint_times + index * 4) = value;
        if (g_gtmain_active_event_kind == 5) {
            showTime = 0;
            entry = (CarSlot *)g_gtmain_car_slots;
            mode = *(unsigned char *)&g_gtmain_active_stage_phase;
            update = 0;
            switch (index) {
            case 4:
                if (mode == 1)
                    update = 1;
                /* fall through */
            case 3:
                if (mode == 0)
                    update = 1;
                /* fall through */
            case 2:
                showTime = 1;
                break;
            }
            if (update) {
                entry->finish_time = value;
                add_lap_time(value);
                update_total_record(value);
                start_speed_test_goal();
                car_mark_finished(&entry->phys);
            } else if (showTime) {
                format_race_time(g_gtmain_lap_time_text_buf, value);
                scale = frame_rate;
                g_gtmain_lap_banner_style_idx = 0;
                lap_time_display_frames = scale * 3;
            }
        }
    }
}
