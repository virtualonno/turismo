#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include "heap.h"
#include "gtmain_internal.h"

/* Sets the race session's globals to their starting values. */

extern int g_gtmain_default_grid_size;
extern int g_gtmain_session_camera_setting;

void init_session_state(void)
{
    struct ViewBasis { int word[5]; };
    int setting;

    setting = *(short *)&g_gtmain_session_camera_setting;
    *(struct ViewBasis *)g_gtmain_camera_view_basis = *(struct ViewBasis *)k_gtmain_view_identity_matrix;
    if (setting == 0) {
        *(short *)&g_gtmain_session_camera_setting = 0xd6;
    }
    frame_rate_mode = 2;
    g_gtmain_pit_menu_stage_flag = 0;
    *(char *)&g_gtmain_race_bgm_track_id = 0;
    *(char *)&g_gtmain_default_grid_size = 6;
}

/* First step of a race session: memory report, display mode, fonts and cleared race state. */

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector(void);
void spu_enable_audio_west(void);
void load_font_page(int);
void show_loading_screen_west(void);
#else
extern char g_gtmain_race_bgm_shuffle_bag[];
extern char g_gtmain_replay_bgm_shuffle_bag[];
void spu_enable_audio(void);
void shuffle_init(char *, int);
#endif

void init_session(void)
{
    unsigned int start = g_crt_heap_end;
    unsigned int size = g_crt_heap_cur;
    unsigned int end = start + size;

    printf("Heap: area = %08X, size = %08X, end = %08X\n", start, size, end);
    printf("Menu: other = %08X\n", 0x28730);
    if (end > 0x801eff00U) {
        printf("Warning: not enough memory.\n");
    }
    printf("GAMESTATUS: %d byte\n", 27560);
#ifdef VERSION_EU
    video_set_mode(33);
#else
    video_set_mode(1);
#endif
    video_set_disp_mask(0);
#ifdef VERSION_WEST
    VSync(0);
    load_font_page(5);
    show_loading_screen_west();
    xa_init_stream_sector();
    spu_enable_audio_west();
#else
    xa_init_stream_sector();
    spu_enable_audio();
    shuffle_init(g_gtmain_race_bgm_shuffle_bag, 5);
    shuffle_init(g_gtmain_replay_bgm_shuffle_bag, 6);
#endif
    clear_opponent_lineup();
    save_default_race_params();
}

static void reset_loaded_race_assets(void)
{
    reset_loaded_sky();
    reset_loaded_course();
    reset_loaded_cars();
}

/* Runs a race and, when it ends with result 2, plays its replay. */

int race_and_replay(void)
{
    int result;

#ifdef VERSION_WEST
    g_gtmain_us_race_finished_flag = 0;
#endif
    replay_mode = 0;
    result = run_race_loop();
    if (result == 2) {
        replay_mode = 1;
        run_race_loop();
    }
    return result;
}
