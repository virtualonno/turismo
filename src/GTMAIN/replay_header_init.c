#include "gt_crt.h"
#include "replay_session_state.h"
#include "lap_times.h"
#include "gtmain_internal.h"
#include "split_mode.h"
#include "race_camera.h"
#include "car_physics.h"
#include "input_stream.h"
#include "game_mode.h"

extern short g_gtmain_p2_car_id;
extern ReplayModeTag g_gtmain_arcade_replay_tag;
extern ReplayModeTag g_gtmain_sim_replay_tag;
extern char g_gtmain_session_settings[];

void init_replay_header(void)
{
    SaveHead *p;

    if (replay_mode == 0) {
        *(int *)g_gtmain_replay_primary_buf = 0;
        p = &((GameState *)g_gtmain_session_settings)->save;
        crt_memset(p->data, 0, 400);
        p->ver = current_course;
        crt_memcpy(p->name, g_gtmain_ai_car_packed_ids, 10);
        p->s0 = g_gtmain_player_car_ids[0];
        p->s1 = g_gtmain_p2_car_id;
        crt_memcpy(p->text0, g_gtmain_player_car_records, 96);
        crt_memcpy(p->text1, g_gtmain_p2_car_record, 96);
        p->car = ((GameState *)g_gtmain_session_settings)->car;
        if (((GameState *)g_gtmain_session_settings)->mode == 1) {
            p->tag = g_gtmain_arcade_replay_tag;
        } else {
            p->tag = g_gtmain_sim_replay_tag;
        }
        p->b815 = *(unsigned char *)&frame_rate_mode;
        p->mode = ((GameState *)g_gtmain_session_settings)->mode;
        p->sub = ((GameState *)g_gtmain_session_settings)->sub;
        p->opt = ((GameState *)g_gtmain_session_settings)->opt;
        p->carid = ((GameState *)g_gtmain_session_settings)->car.colour;
        p->b820 = g_gtmain_player_car_slot_meta[0];
        p->b822 = g_gtmain_configured_car_count;
        p->b823 = *(unsigned char *)&g_gtmain_race_lap_limit;
    }
}

extern int g_gtmain_car0_odometer;
extern char g_gtmain_replay_primary_lap_times[];

void commit_replay_times(void)
{
    if (replay_mode == 0) {
        *(int *)g_gtmain_replay_primary_buf = g_gtmain_car0_finish_time;
        crt_memcpy((int)g_gtmain_replay_primary_lap_times, (int)g_gtmain_lap_times_ms, 0x190);
        g_gtmain_saved_odometer_dist = g_gtmain_car0_odometer;
    }
}

void race_finish_update(void);

#if defined(VERSION_US)
#define start_countdown_frames g_gtmain_us_countdown_frames
#define start_countdown_seconds g_gtmain_us_countdown_secs
#define g_gtmain_race_bgm_track_id g_gtmain_us_race_bgm_track
#elif defined(VERSION_EU)
#define start_countdown_frames g_gtmain_eu_countdown_frames
#define start_countdown_seconds g_gtmain_eu_countdown_secs
#define g_gtmain_race_bgm_track_id g_gtmain_eu_race_bgm_track
#endif

extern short start_countdown_frames;
extern short start_countdown_seconds;
extern char g_gtmain_race_bgm_track_id;

void tick_start_countdown(void)
{
    short frames = start_countdown_frames;
    if (frames != 0) {
        int seconds, previous, sound;

        frames--;
        seconds = frames / frame_rate;
        previous = start_countdown_seconds;
        start_countdown_frames = frames;
        start_countdown_seconds = seconds;
        if (previous != seconds && seconds < 4) {
            sound = 8;
            if (seconds == 0) {
                play_xa_track(g_gtmain_race_bgm_track_id, 1);
                sound = 10;
            }
            play_race_sfx(sound);
        }
    }
}

/* Per-frame finish sequence for races and license tests. */

extern char g_gtmain_car_slots[];

void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode);
void championship_finish_update(void);
void special_event_finish_update(void);
void arcade_finish_update(void);
void time_attack_finish_update(void);
void battle_finish_update(void);

enum {
    RACE_UPD_PHASE_RUNNING = 0,
    RACE_UPD_PHASE_LICENSE_BRIEF = 1,
    RACE_UPD_PHASE_LICENSE_READY = 2,
    RACE_UPD_PHASE_LICENSE_FINISH = 3,
    RACE_UPD_PHASE_LICENSE_RESULT = 4
};

enum {
    RACE_FIN_CAM_ORBIT = 3
};

void race_finish_update(void)
{
    if (g_gtmain_finish_phase != RACE_UPD_PHASE_RUNNING) {
        switch (g_gtmain_active_event_kind) {
        case GAME_MODE_ARCADE:
            arcade_finish_update();
            break;
        case GAME_MODE_TIME_TRIAL:
            time_attack_finish_update();
            break;
        case GAME_MODE_2P_BATTLE:
            battle_finish_update();
            break;
        case GAME_MODE_CHAMPIONSHIP:
            championship_finish_update();
            break;
        case GAME_MODE_LICENSE:
            if (g_gtmain_finish_phase == RACE_UPD_PHASE_LICENSE_FINISH) {
                if (--g_gtmain_finish_phase_timer == -1) {
                    camera_set_mode(g_gtmain_car_slots, g_gtmain_p1_camera_state, RACE_FIN_CAM_ORBIT);
                    g_gtmain_finish_phase = RACE_UPD_PHASE_LICENSE_RESULT;
                    g_gtmain_finish_phase_timer = 0;
                    g_gtmain_mirror_render_enable = 0;
                }
            }
            break;
        case GAME_MODE_SPECIAL_EVENT:
            special_event_finish_update();
            break;
        }
    }
}

/* Race sound for the frame: pausing stops the XA track and the cars' sounds, resuming restarts
   them; while running, the XA track restarts when xa_poll returns 0 and the cars' audio updates. */
void restart_xa_track(void);
void init_car_engines(void);
void stop_car_sounds(void);
void update_all_car_audio(void);
void xa_stop(int wait);
int xa_poll(void);

void update_race_audio(int was_paused, int paused)
{
    if (was_paused != paused) {
        if (was_paused != 0) {
            restart_xa_track();
            init_car_engines();
        } else {
            xa_stop(0);
            stop_car_sounds();
        }
    }
    if (xa_poll() == 0 && paused == 0) {
        restart_xa_track();
    }
    if (paused == 0) {
        update_all_car_audio();
    }
}

extern char g_gtmain_p2_camera_state[];
void camera_update(RaceCamera *cam);
void update_race_cars(void);
void update_player_pads(void);
void update_license_screen(void);
void stop_all_pad_vibration(void);
void update_pause_menu(void);
void update_race_timers(void);
void update_smoke_particles(void);
void race_hud_overlay_update(void);

void race_update(void)
{
    int mode;
    int was_paused;
    int paused;

    update_player_pads();
    mode = g_gtmain_finish_phase;
    was_paused = *(signed char *)&g_gtmain_pause_active;
    switch (mode) {
    case RACE_UPD_PHASE_RUNNING:
        update_pause_menu();
        break;
    case RACE_UPD_PHASE_LICENSE_BRIEF:
    case RACE_UPD_PHASE_LICENSE_READY:
    case RACE_UPD_PHASE_LICENSE_RESULT:
        update_license_screen();
        break;
    }
    paused = *(signed char *)&g_gtmain_pause_active;
    update_race_audio(was_paused, paused);
    if ((was_paused | paused) == 0) {
        tick_start_countdown();
        race_finish_update();
        update_smoke_particles();
        update_race_cars();
        update_race_timers();
        camera_update(g_gtmain_p1_camera_state);
        if (*(unsigned char *)&g_gtmain_active_event_kind == GAME_MODE_2P_BATTLE) {
            camera_update(g_gtmain_p2_camera_state);
            update_split_mode();
        }
        race_hud_overlay_update();
    } else {
        stop_all_pad_vibration();
    }
}

/* The race loop's done test: the race's exit request, or 3 once a replay's
 * input stream has run out. */

int race_is_done(void)
{
    struct CarSlotPair { CarSlot s[2]; };
    int done;

    if (replay_mode != 1 || ((g_gtmain_active_event_kind != GAME_MODE_2P_BATTLE || input_stream_ended(((struct CarSlotPair *)g_gtmain_car_slots)->s[1].input) == 0) && input_stream_ended(((struct CarSlotPair *)g_gtmain_car_slots)->s[0].input) == 0)) {
        done = *(char *)&g_gtmain_session_exit_code;
    } else {
        done = 3;
    }
    return done;
}
