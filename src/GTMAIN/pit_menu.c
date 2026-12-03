#include <stdio.h>
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "gt_screen_descriptor.h"

extern struct MenuScreen g_gtmain_pit_screen_desc;
extern struct MenuScreen g_gtmain_tune_file_screen_desc;
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;
void race_menu_set_initial_screen(int screen_ptr);
void load_pit_menu_assets(void);
void xa_init_stream_sector(void);
void xa_stop(int);
int race_menu_run_loop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west(void);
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
        race_menu_set_initial_screen((int)&g_gtmain_pit_screen_desc);
    }
    pit_menu_open((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
    load_pit_menu_assets();
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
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
int xa_poll();

#ifdef VERSION_US
extern int g_gtmain_us_xa_poll_state;
int xa_resume_if_active();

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
int xa_resume_if_active();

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
