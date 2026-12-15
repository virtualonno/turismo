#include "gtos_internal.h"

extern int g_gtos_root_screen_child;

void root_screen_set_child(int screen)
{
    g_gtos_root_screen_child = screen;
}

static void shell_xa_mark_playing(void)
{
    *(char *)&g_gtos_option_xa_active = 1;
}

extern char g_gtos_menu_xa_bgm_active_eu[];
static void shell_xa_stop(void);

void shell_xa_play(int track_id)
{
    int active_ptr;
    char bgm_active;
    int xa_track;

    active_ptr = (int)g_gtos_menu_xa_bgm_active_eu;
    bgm_active = *(char *)active_ptr;
    if (bgm_active != 0) {
        shell_xa_stop();
    }
    *(char *)active_ptr = 1;
    xa_track = music_track_from_id(track_id);
    xa_set_track(xa_track, 1);
}

static void shell_xa_stop(void)
{
    *(char *)&g_gtos_option_xa_active = 0;
    cd_pause(1);
}

void shell_xa_poll(void)
{
    int active;

    active = *(char *)&g_gtos_option_xa_active;
    if (active == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
        }
    }
}

extern int g_gtos_root_child_screen_eu;
extern int g_gtos_root_exiting_flag_eu;

int root_screen_update(void)
{
    int exiting;
    int action;
    int timer;

    exiting = *(char *)&g_gtos_root_exiting_flag_eu;
    action = 0;
    if (exiting == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtos_root_child_screen_eu);
        action = 3;
    } else {
        timer = *(unsigned char *)g_gtos_exit_fade_timer_eu - 0x1;
        *(char *)g_gtos_exit_fade_timer_eu = timer;
        if (timer << 0x18 <= 0) {
            action = 7;
        }
    }
    return action;
}

int root_screen_draw(void)
{
    return 0;
}

int root_screen_enter(void)
{
    *(char *)&g_gtos_root_transition_timer = 0x18;
    *(char *)&g_gtos_root_returning_flag = 0;
    return 0;
}

int root_screen_return(void)
{
    *(char *)&g_gtos_root_returning_flag = 1;
    *(char *)&g_gtos_root_transition_timer = 0x18;
    return 0;
}
