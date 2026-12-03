#include "gtmain_internal.h"
#include "car_physics.h"

extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern unsigned char g_gtmain_session_exit_code;
extern char g_gtmain_mirror_render_enable;
extern int replay_mode;
extern int frame_rate;
void finish_input_recording(void);
void snapshot_race_standings(void);
void sort_championship_standings(void);
int choice_box_update_input(void);
int choice_box_confirm_pressed(void);

enum {
    CHAMP_FINISH_QUALIFY_BANNER = 6,
    CHAMP_FINISH_QUALIFY_REVEAL = 7,
    CHAMP_FINISH_QUALIFY_WAIT = 8,
    CHAMP_FINISH_RACE_BANNER = 9,
    CHAMP_FINISH_RACE_STANDINGS = 10,
    CHAMP_FINISH_POINTS_BEFORE = 11,
    CHAMP_FINISH_POINTS_AFTER = 12,
    CHAMP_FINISH_WAIT_CHOICE = 13
};

enum {
    CHAMP_DRAW_QUALIFY_BANNER = 0,
    CHAMP_DRAW_QUALIFY_REVEAL = 1,
    CHAMP_DRAW_QUALIFY_WAIT = 2,
    CHAMP_DRAW_RACE_BANNER = 3,
    CHAMP_DRAW_RACE_STANDINGS = 4,
    CHAMP_DRAW_POINTS_BEFORE = 5,
    CHAMP_DRAW_POINTS_AFTER = 6,
    CHAMP_DRAW_WAIT_CHOICE = 7
};

void championship_finish_update(void)
{
    int count = g_gtmain_finish_phase_timer;
    int fps = frame_rate;
    int confirm = 0;
    int choice;

    if ((count >> 3) >= 6) {
        confirm = choice_box_confirm_pressed();
    }
    switch (g_gtmain_finish_phase) {
    case CHAMP_FINISH_QUALIFY_BANNER:
        if (--count == 0) {
            if (replay_mode == 1) {
                g_gtmain_session_exit_code = 3;
            } else {
                g_gtmain_finish_phase = CHAMP_FINISH_QUALIFY_REVEAL;
                g_gtmain_mirror_render_enable = 0;
                finish_input_recording();
            }
        }
        break;
    case CHAMP_FINISH_QUALIFY_REVEAL:
        if (++count >= 48) {
            g_gtmain_finish_phase = CHAMP_FINISH_QUALIFY_WAIT;
        }
        break;
    case CHAMP_FINISH_RACE_BANNER:
        if (--count == 0) {
            finish_input_recording();
            g_gtmain_finish_phase = CHAMP_FINISH_RACE_STANDINGS;
            g_gtmain_mirror_render_enable = 0;
        }
        break;
    case CHAMP_FINISH_RACE_STANDINGS:
        if (confirm != 0 || ++count >= fps * 5) {
            snapshot_race_standings();
            g_gtmain_finish_phase = CHAMP_FINISH_POINTS_BEFORE;
            count = 0;
        }
        break;
    case CHAMP_FINISH_POINTS_BEFORE:
        if (confirm != 0 || ++count >= fps * 5) {
            sort_championship_standings();
            g_gtmain_finish_phase = CHAMP_FINISH_POINTS_AFTER;
            count = 0;
        }
        break;
    case CHAMP_FINISH_POINTS_AFTER:
        if (confirm != 0 || ++count >= fps * 5) {
            g_gtmain_finish_phase = CHAMP_FINISH_WAIT_CHOICE;
        }
        break;
    case CHAMP_FINISH_QUALIFY_WAIT:
    case CHAMP_FINISH_WAIT_CHOICE:
        choice = choice_box_update_input();
        if (choice >= 0) {
            if (choice != 0) {
                g_gtmain_session_exit_code = 1;
            } else {
                g_gtmain_session_exit_code = 2;
            }
        }
        break;
    }
    g_gtmain_finish_phase_timer = count;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#else
const unsigned char replay_label[8] = "REPLAY";
const unsigned char next_label[8] = "NEXT";
#endif
void draw_race_standings(int ot, int y, int rows);
#ifdef VERSION_EU
void draw_result_banner(int ot, int caption, int bar_color);
#else
void draw_result_banner(int ot, int caption, int shade);
#endif
void draw_two_choice_boxes(void *ot, void *left_label, void *right_label);
void draw_choice_footer_bar(int ot);

void championship_result_draw(void *ot, int page, int prompt)
{
    int cnt = g_gtmain_finish_phase_timer >> 3;
    if (page == 0) {
        draw_race_standings(ot, 64, cnt);
    } else {
        draw_championship_standings(ot, 64, cnt, page - 1);
    }
#ifdef VERSION_EU
    draw_result_banner(ot, 15, 112);
#else
    draw_result_banner(ot, 15, 112);
#endif
    if (prompt != 0 && cnt >= 6) {
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_two_choice_boxes(ot, g_gtmain_loc_string_block + 0x16ed, g_gtmain_loc_string_block + 0x1689);
#else
        draw_two_choice_boxes(ot, replay_label, next_label);
#endif
    }
    draw_choice_footer_bar(ot);
}

extern void *g_gtmain_ot_cur_prio2_hud;
extern char g_gtmain_car_slots[];
extern int g_gtmain_active_stage_phase;
extern unsigned char g_gtmain_active_series_or_license_class;
void draw_wheel_icon(unsigned int *ot, int x, int y, CarSlot *car);
void draw_lap_time_banner(void);
void draw_caption(int ot, int y, int color, int index);
void draw_race_times(int ot);
int draw_race_hud(int ot);
void draw_championship_start_caption(int ot, int y, int stage, int second_line);

void championship_draw(void)
{
    int shown;
    void *ot;
    unsigned char stage;
    int event;

    ot = g_gtmain_ot_cur_prio2_hud;
    switch ((short)(g_gtmain_finish_phase - 6)) {
    case CHAMP_DRAW_QUALIFY_BANNER: case CHAMP_DRAW_RACE_BANNER:
        draw_caption(ot, 0x44, 0x808080, 1);
        shown = 0;
        break;
    case CHAMP_DRAW_QUALIFY_REVEAL: case CHAMP_DRAW_QUALIFY_WAIT:
        championship_result_draw(ot, 0, 1);
        shown = 1;
        break;
    case CHAMP_DRAW_RACE_STANDINGS:
        championship_result_draw(ot, 0, 0);
        shown = 1;
        break;
    case CHAMP_DRAW_POINTS_BEFORE:
        championship_result_draw(ot, 1, 0);
        shown = 1;
        break;
    case CHAMP_DRAW_POINTS_AFTER:
        championship_result_draw(ot, 2, 0);
        shown = 1;
        break;
    case CHAMP_DRAW_WAIT_CHOICE:
        championship_result_draw(ot, 2, 1);
        shown = 1;
        break;
    default:
        shown = 0;
        break;
    }
    if (shown == 0) {
        stage = *(unsigned char *)&g_gtmain_active_stage_phase;
        draw_championship_start_caption(ot, 0x44, stage, (stage ^ 2) == 0);
        draw_race_times(ot);
        draw_lap_time_banner();
        draw_race_hud(ot);
        event = g_gtmain_active_series_or_license_class;
        if (event < 22) {
            if (event >= 19)
                draw_wheel_icon(ot, 0xd8, 0xc0, g_gtmain_car_slots);
        }
    }
}

void start_speed_test_goal(void)
{
    g_gtmain_finish_phase = CHAMP_FINISH_QUALIFY_BANNER;
    g_gtmain_finish_phase_timer = frame_rate * 3;
}

int start_max_speed_finish_gtmain(void)
{
    int count;

    count = frame_rate * 3;
    g_gtmain_finish_phase = CHAMP_FINISH_QUALIFY_REVEAL;
    g_gtmain_finish_phase_timer = count;
    return count;
}

int special_event_finish(void)
{
    if (*(unsigned char *)&g_gtmain_active_stage_phase == 2)
        return start_max_speed_finish_gtmain();
    return 2;
}

void special_event_finish_update(void)
{
    int step = g_gtmain_finish_phase;
    if (step >= 8) {
        return;
    }
    if (step < 6) {
        return;
    }
    {
        short count = g_gtmain_finish_phase_timer - 1;
        g_gtmain_finish_phase_timer = count;
        if (count == -1) {
            g_gtmain_session_exit_code = 3;
        }
    }
}
