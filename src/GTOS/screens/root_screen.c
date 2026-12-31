#include "../gtos_internal.h"

static int s_root_screen_child;
static unsigned char s_root_transition_timer[1];
static char s_root_returning_flag;
static unsigned char s_menu_xa_bgm_active;

asm("\t.globl\tg_gtos_root_transition_timer\n"
    "g_gtos_root_transition_timer = s_root_transition_timer\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\n"
    "g_gtos_exit_fade_timer_eu = s_root_transition_timer\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\n"
    "g_gtos_menu_xa_bgm_active = s_menu_xa_bgm_active\n");

void root_screen_set_child(int screen)
{
    s_root_screen_child = screen;
}

static void shell_xa_mark_playing(void)
{
    s_menu_xa_bgm_active = 1;
}

static void shell_xa_stop(void);

void shell_xa_play(int track_id)
{
    unsigned char *active_ptr;
    signed char bgm_active;
    int xa_track;

    active_ptr = &s_menu_xa_bgm_active;
    bgm_active = *(signed char *)active_ptr;
    if (bgm_active != 0) {
        shell_xa_stop();
    }
    *(signed char *)active_ptr = 1;
    xa_track = music_track_from_id(track_id);
    xa_set_track(xa_track, 1);
}

static void shell_xa_stop(void)
{
    s_menu_xa_bgm_active = 0;
    cd_pause(1);
}

void shell_xa_poll(void)
{
    int active;

    active = (signed char)s_menu_xa_bgm_active;
    if (active == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
        }
    }
}

int root_screen_update(void)
{
    int exiting;
    int action;
    int timer;

    exiting = s_root_returning_flag;
    action = 0;
    if (exiting == 0) {
        menu_stack_push((struct GTScreenDescriptor *)s_root_screen_child);
        action = 3;
    } else {
        timer = s_root_transition_timer[0] - 0x1;
        s_root_transition_timer[0] = timer;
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
    s_root_transition_timer[0] = 0x18;
    s_root_returning_flag = 0;
    return 0;
}

int root_screen_return(void)
{
    s_root_returning_flag = 1;
    s_root_transition_timer[0] = 0x18;
    return 0;
}
