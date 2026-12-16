#include "gt_config.h"
#include "gtmain_internal.h"
#include "gt_sound.h"
#include "game_mode.h"
#include "region.h"
#include "cd_xa_stop.h"

extern char g_gtmain_xa_music_playing;
extern unsigned char g_cd_lz_abort;

void restart_xa_track(void)
{
    if (AUDIO_SETTING_ENABLED(g_gtmain_bgm_music_setting) && g_gtmain_xa_music_playing != 0) {
        if (xa_repeat == 0 && g_cd_lz_abort != 0) {
            g_gtmain_xa_music_playing = 0;
        } else {
            GTMAIN_XA_RESUME_TRACK();
        }
    }
}

#if GT_LOCALE_WEST
void xa_start_track(void);
#endif

void play_xa_track(int track_id, int loop)
{
    unsigned char bgm_setting;
    int xa_track;

    bgm_setting = g_gtmain_bgm_music_setting;
    *(char *)&g_gtmain_xa_music_playing = 0;
    if (AUDIO_SETTING_ENABLED(bgm_setting) && track_id >= 0) {
        xa_track = xa_song_track(track_id);
        xa_set_track(xa_track, loop);
#if GT_LOCALE_WEST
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
    int track_id;

    place = g_gtmain_car0_finish_place;
    track_id = 0xd;
    if (place == 0) {
        track_id = 0xc;
    }
    play_xa_track(track_id, 0);
}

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

void cd_set_drive_mode(unsigned char mode);

void start_race_sound(void)
{
    int track_id;
    int loop_flag;

    cd_set_drive_mode(0);
    track_id = *(char *)&g_gtmain_active_xa_track_id;
    loop_flag = *(char *)&g_gtmain_xa_play_loop_flag;
    play_xa_track(track_id, loop_flag);
    init_car_engines();
}


void stop_race_sound(void)
{
    stop_car_sounds();
    xa_stop(1);
}
