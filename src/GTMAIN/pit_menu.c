#include "gt_config.h"
#include <stdio.h>
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "gt_screen_descriptor.h"

extern struct GTScreenDescriptor tune_pit_screen;
extern struct MenuScreen g_gtmain_tune_file_screen_desc;
void xa_stop(int wait);

int pit_menu(int mode)
{
    signed char *st;
    printf("pit menu in\n");
    g_gtmain_pit_menu_status = mode;
    if (mode == 2) {
        race_menu_set_initial_screen((int)&g_gtmain_tune_file_screen_desc);
    } else {
        race_menu_set_initial_screen((int)&tune_pit_screen);
    }
    pit_menu_open((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
    load_pit_menu_assets();
    xa_init_stream_sector();
    xa_stop(1);
    race_menu_run_loop();
    xa_stop(1);
    st = &g_gtmain_pit_menu_status;
    printf("pit out stat = %d\n", *st);
    return *st;
}

void race_menu_set_initial_screen(int screen_ptr)
{
    g_gtmain_next_menu_screen_ptr = screen_ptr;
}

void menu_bgm_mark_playing(void)
{
    *(char *)&g_gtmain_menu_xa_bgm_active = 1;
}


void menu_bgm_play(int song_id)
{
    int active_ptr;
    char bgm_active;
    int xa_track;

    active_ptr = (int)g_gtmain_menu_xa_bgm_active;
    bgm_active = *(char *)active_ptr;
    if (bgm_active != 0) {
        menu_bgm_stop();
    }
    *(char *)active_ptr = 1;
    xa_track = xa_song_track(song_id);
    xa_set_track(xa_track, 1);
}

void menu_bgm_stop(void)
{
    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    xa_stop(1);
}


#if GT_LOCALE_WEST
void xa_resume_if_active(void);
#endif

#if GT_LOCALE_US
extern int g_gtmain_us_xa_poll_state;
#define MENU_BGM_XA_STATE g_gtmain_us_xa_poll_state
#elif GT_LOCALE_EU
#define MENU_BGM_XA_STATE g_gtmain_eu_xa_poll_state
#else
#define MENU_BGM_XA_STATE g_gtmain_menu_xa_bgm_active
#endif

void menu_bgm_poll(void)
{
    int state;

    state = *(char *)&MENU_BGM_XA_STATE;
    if (state == 1) {
        if (xa_poll() == 0) {
            GTMAIN_XA_RESUME_TRACK();
        }
    }
}

int race_menu_root_update(void)
{
    int phase;
    int action;
    int timer;

    phase = *(char *)&g_gtmain_menu_transition_phase;
    action = 0;
    if (phase == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtmain_next_menu_screen_ptr);
        action = 3;
    } else {
        timer = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
        *(char *)g_gtmain_menu_transition_timer = timer;
        if (timer << 0x18 <= 0) {
            action = 7;
        }
    }
    return action;
}

int race_menu_root_draw(void)
{
    return 0;
}

int race_menu_root_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    *(char *)&g_gtmain_menu_transition_phase = 0;
    return 0;
}

int race_menu_root_exit(void)
{
    *(char *)&g_gtmain_menu_transition_phase = 1;
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}

int race_menu_exit_update(void)
{
    int timer;

    timer = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
    *(char *)g_gtmain_menu_transition_timer = timer;
    return 0 - (unsigned char)(timer << 0x18 < 1) & 7;
}

int race_menu_exit_draw(void)
{
    return 0;
}

int race_menu_exit_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}
