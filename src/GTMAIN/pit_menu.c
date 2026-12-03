#include <stdio.h>
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "gt_screen_descriptor.h"

extern struct GTScreenDescriptor tune_pit_screen;
extern struct MenuScreen g_gtmain_tune_file_screen_desc;
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;
void race_menu_set_initial_screen(int screen_ptr);
void load_pit_menu_assets(void);
void xa_init_stream_sector(void);
void xa_stop(int wait);
int race_menu_run_loop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
#endif
#ifdef VERSION_EU
int race_menu_run_loop_eu(void);
#endif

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
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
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

void menu_bgm_stop(void);

void menu_bgm_play(int song_id)
{
    int active_ptr;
    char v2;
    int v3;

    active_ptr = (int)g_gtmain_menu_xa_bgm_active;
    v2 = *(char *)active_ptr;
    if (v2 != 0) {
        menu_bgm_stop();
    }
    *(char *)active_ptr = 1;
    v3 = xa_song_track(song_id);
    xa_set_track(v3, 1);
}

void menu_bgm_stop(void)
{
    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    xa_stop(1);
}

void xa_start_track(void);
int xa_poll(void);

#if defined(VERSION_US) || defined(VERSION_EU)
int xa_resume_if_active(void);
#endif

#ifdef VERSION_US
extern int g_gtmain_us_xa_poll_state;

void menu_bgm_poll(void)
{
    int state;

    state = *(char *)&g_gtmain_us_xa_poll_state;
    if (state == 1) {
        if (xa_poll() == 0) {
            xa_resume_if_active();
        }
    }
}
#endif
#ifdef VERSION_EU
extern int g_gtmain_eu_xa_poll_state;

void menu_bgm_poll(void)
{
    int state;

    state = *(char *)&g_gtmain_eu_xa_poll_state;
    if (state == 1) {
        if (xa_poll() == 0) {
            xa_resume_if_active();
        }
    }
}
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
void menu_bgm_poll(void)
{
    int state;

    state = *(char *)&g_gtmain_menu_xa_bgm_active;
    if (state == 1) {
        if (xa_poll() == 0) {
            xa_start_track();
        }
    }
}
#endif

int race_menu_root_update(void)
{
    int phase;
    int v2;
    int v3;

    phase = *(char *)&g_gtmain_menu_transition_phase;
    v2 = 0;
    if (phase == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtmain_next_menu_screen_ptr);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
        *(char *)g_gtmain_menu_transition_timer = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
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
