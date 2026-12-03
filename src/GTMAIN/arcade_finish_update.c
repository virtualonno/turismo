#include "gtmain_internal.h"

extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern int frame_rate;
extern int replay_mode;
extern unsigned short g_gtmain_car0_finish_place;
extern unsigned char g_gtmain_mirror_render_enable;
extern unsigned char g_gtmain_session_exit_code;
void play_xa_track(int, int);
void finish_input_recording(void);
int choice_box_update_input(void);

enum {
    ARCADE_FINISH_BANNER_WIN = 6,
    ARCADE_FINISH_BANNER_LOSE = 7,
    ARCADE_FINISH_STANDINGS_REVEAL = 8,
    ARCADE_FINISH_STANDINGS_WAIT = 9
};

void arcade_finish_update(void)
{
    int count = g_gtmain_finish_phase_timer;
    int state = g_gtmain_finish_phase;
    int fps = frame_rate;
    switch (state) {
    case ARCADE_FINISH_BANNER_WIN:
    case ARCADE_FINISH_BANNER_LOSE:
        count--;
        if (count == 0) {
            if (replay_mode == 1) {
                g_gtmain_session_exit_code = 3;
            } else {
                play_xa_track(g_gtmain_car0_finish_place == 0 ? 18 : 16, 1);
                g_gtmain_finish_phase = ARCADE_FINISH_STANDINGS_REVEAL;
                g_gtmain_mirror_render_enable = 0;
                finish_input_recording();
            }
        }
        break;
    case ARCADE_FINISH_STANDINGS_REVEAL:
        count++;
        if (count >= 56) {
            g_gtmain_finish_phase = ARCADE_FINISH_STANDINGS_WAIT;
        }
        break;
    case ARCADE_FINISH_STANDINGS_WAIT:
        count++;
        if (count >= fps * 15 + 56 || choice_box_update_input() >= 0) {
            g_gtmain_session_exit_code = 2;
        }
        break;
    }
    g_gtmain_finish_phase_timer = count;
}

void draw_race_standings(int ot, int y, int rows);
void draw_lap_time_banner(void);
void draw_caption(int ot, int y, int color, int index);
void draw_race_times(int ot);
/* Original captures $v0 into result from draw_race_hud(ot). */
int draw_race_hud();
void draw_championship_start_caption(int ot, int y, int stage, int second_line);
#ifdef VERSION_EU
void draw_result_banner_eu(int ot, int caption, int bar_color);
#else
void draw_result_banner(int ot, int caption, int shade);
#endif
void draw_choice_footer_bar(int ot);

int arcade_draw(void)
{
    short mode = g_gtmain_finish_phase;
    int ot = g_gtmain_ot_cur_prio2_hud;
    int result;
    switch (mode) {
    case ARCADE_FINISH_BANNER_LOSE:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    case ARCADE_FINISH_BANNER_WIN:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    default:
        result = 0;
        break;
    case ARCADE_FINISH_STANDINGS_REVEAL:
    case ARCADE_FINISH_STANDINGS_WAIT:
        draw_race_standings(ot, 0x44, (*(unsigned short *)&g_gtmain_finish_phase_timer << 16) >> 19);
#ifdef VERSION_EU
        draw_result_banner_eu(ot, 0xf, 0x70);
#else
        draw_result_banner(ot, 0xf, 0x70);
#endif
        draw_choice_footer_bar(ot);
        result = 1;
        break;
    }
    if (result == 0) {
        draw_championship_start_caption(ot, 0x44, *(unsigned char *)&g_gtmain_active_stage_phase, 0);
        draw_race_times(ot);
        draw_lap_time_banner();
        result = draw_race_hud(ot);
    }
    return result;
}
