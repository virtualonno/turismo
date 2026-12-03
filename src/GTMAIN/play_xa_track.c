#include "gtmain_internal.h"
#include "gt_sound.h"
#include "game_mode.h"

extern char g_gtmain_xa_music_playing;
extern unsigned char g_cd_lz_abort;

#ifdef VERSION_WEST
int xa_resume_if_active(void);
#endif

void restart_xa_track(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_bgm_music_setting != 0 &&
#else
    if (g_gtmain_bgm_music_setting == 0 &&
#endif
        g_gtmain_xa_music_playing != 0) {
        if (xa_repeat == 0 && g_cd_lz_abort != 0) {
            g_gtmain_xa_music_playing = 0;
        } else {
#ifdef VERSION_WEST
            xa_resume_if_active();
#else
            xa_start_track();
#endif
        }
    }
}

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_start_track(void);
#endif

void play_xa_track(int track_id, int loop)
{
    unsigned char bgm_setting;
    int v2;

    bgm_setting = g_gtmain_bgm_music_setting;
    *(char *)&g_gtmain_xa_music_playing = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (bgm_setting != 0 && track_id >= 0)
#else
    if (bgm_setting == 0 && track_id >= 0)
#endif
    {
        v2 = xa_song_track(track_id);
        xa_set_track(v2, loop);
#if defined(VERSION_US) || defined(VERSION_EU)
        xa_start_track();
#else
        xa_play_track();
#endif
        *(char *)&g_gtmain_xa_music_playing = 1;
        if (loop != 0) {
            *(char *)&g_gtmain_active_xa_track_id = track_id;
        } else {
            *(char *)&g_gtmain_active_xa_track_id = -1;
        }
        *(char *)&g_gtmain_xa_play_loop_flag = loop;
    }
}

void play_finish_track(void)
{
    unsigned short place;
    int v2;

    place = g_gtmain_car0_finish_place;
    v2 = 0xd;
    if (place == 0) {
        v2 = 0xc;
    }
    play_xa_track(v2, 0);
}

extern char g_gtmain_race_bgm_shuffle_bag[];
void load_car_banks(void);
struct Shuffle;
unsigned char shuffle_next(struct Shuffle *shuffle);

void init_race_music(void)
{
    int val;

    load_car_banks();
    val = -1;
    switch (*(unsigned char *)&g_gtmain_active_event_kind) {
    case GAME_MODE_ARCADE:
    case GAME_MODE_TIME_TRIAL:
    case GAME_MODE_2P_BATTLE:
    case GAME_MODE_CHAMPIONSHIP:
        val = 10;
        break;
    case GAME_MODE_SPECIAL_EVENT:
        val = 11;
        break;
    }
    *(char *)&g_gtmain_active_xa_track_id = val;
    *(char *)&g_gtmain_xa_play_loop_flag = 0;
    g_gtmain_race_bgm_track_id = shuffle_next(replay_mode == 1 ? g_gtmain_race_bgm_shuffle_bag + 16 : g_gtmain_race_bgm_shuffle_bag);
    g_gtmain_xa_music_playing = 0;
    spu_set_reverb_volume(0x1999, 0x1999);
}

void init_car_engines();
void cd_set_drive_mode(unsigned char mode);

void start_race_sound(void)
{
    int track_id;
    int v2;

    cd_set_drive_mode(0);
    track_id = *(char *)&g_gtmain_active_xa_track_id;
    v2 = *(char *)&g_gtmain_xa_play_loop_flag;
    play_xa_track(track_id, v2);
    init_car_engines();
}

void stop_car_sounds();
void xa_stop(int);

void stop_race_sound(void)
{
    stop_car_sounds();
    xa_stop(1);
}
