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
void shell_xa_stop();

void shell_xa_play(int track_id)
{
    int active_ptr;
    char v2;
    int v3;

    active_ptr = (int)g_gtos_menu_xa_bgm_active_eu;
    v2 = *(char *)active_ptr;
    if (v2 != 0) {
        shell_xa_stop();
    }
    *(char *)active_ptr = 1;
    v3 = music_track_from_id(track_id);
    xa_set_track(v3, 1);
}

void shell_xa_stop(void)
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
    int v2;
    int v3;

    exiting = *(char *)&g_gtos_root_exiting_flag_eu;
    v2 = 0;
    if (exiting == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtos_root_child_screen_eu);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtos_exit_fade_timer_eu - 0x1;
        *(char *)g_gtos_exit_fade_timer_eu = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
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
