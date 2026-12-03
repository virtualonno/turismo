#include "sound_driver.h"
#include "vector_math.h"

/* Speed of sound in per-tick fixed-point units for Doppler pitch = (c_sound + v_cam) / (c_sound + v_car) (Q12). */
#ifdef VERSION_EU
#define DOPPLER_C_SOUND_2VBLANK 0xd998
#define DOPPLER_C_SOUND_1VBLANK 0x6ccc
#else
#define DOPPLER_C_SOUND_2VBLANK 0xb554
#define DOPPLER_C_SOUND_1VBLANK 0x5aaa
#endif

typedef struct {
    SVECTOR pos_dir; /* normalized position direction, then camera-rotated direction for pan */
    SVECTOR vel_dir; /* normalized velocity direction */
    DVECTOR dv;
} ScratchBuf;

struct EngState {
    unsigned char lead_padding[8];
    short rpm;
    short pitch;
    struct VolPair vol;
    short channel_state[12];
};

typedef struct {
    unsigned char lead_padding[0x1a];
    short driver; /* 0 computer, 1 and 2 players, 3 ghost (CarSlot.driver) */
    unsigned char pad1c[0x2e];
    short f4a;
    short pad4c;
    short rpm;
    short after_rpm_padding;
    short f52;
    short after_shift_padding;
    short before_turbo_padding;
    unsigned short f58;
    unsigned char pad5a[0x7ee];
    struct EngState eng1;
    struct EngState eng2;
    unsigned char before_vol_padding[4];
    int vol;
    int pos[3];
    signed char f8ac;
    signed char f8ad;
    unsigned short f8ae;
    unsigned short view_mode;
    unsigned char before_vel_padding[0x5e];
    int vel[3];
} CarAudio;

typedef struct {
    unsigned char lead_padding[0xbc];
    short mat[16];
    unsigned char paddc[0xc];
    int dir[2];
    int speed;
} CamAudio;

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_sfx_master_volume;
#endif
extern int replay_mode;
extern int frame_rate_mode;
extern CamAudio *g_gtmain_active_camera_ptr;
extern int frame_rate;

void car_voice_update(signed char *handle, int id, int vol, int pan, int priority, int pitch);
void play_sfx_pan(int id, int vol, int pan, int prio);
void play_sfx_pan_west(int id, int vol, int pan, int prio);
void rotate_vector_short();
int short_vector_dot(int *vec_a, int *vec_b);
int dvector_normalize(DVECTOR *dst, DVECTOR *src);
struct EngineUpdateState;
void engine_sound_update(struct EngineUpdateState *s);
struct EnginePriorityState;
void engine_sound_set_priority(struct EnginePriorityState *s, unsigned char prio);

void update_car_audio(ScratchBuf *scratch, CarAudio *car, int car_index, int prio)
{
    struct EngState *eng1;
    struct EngState *eng2;
    int pitch;
    int replay;
    int is_player;
    int vol;
#if defined(VERSION_US) || defined(VERSION_EU)
    int master_vol;
#endif
    int pan;
    int player_eng_vol;
    int main_eng_vol;
    int whine_vol;
    int rpm;

    vol = car->vol;
#if defined(VERSION_US) || defined(VERSION_EU)
    master_vol = g_sfx_master_volume;
#endif
    is_player = car->driver;
    eng1 = &car->eng1;
    eng2 = &car->eng2;
    replay = replay_mode;
#if defined(VERSION_US) || defined(VERSION_EU)
    vol = (vol * master_vol) / 0x4000;
#endif
    is_player = (is_player == 1 || is_player == 2);
    if (vol == 0) {
        return;
    }

    if (!is_player || replay == 1) {
        CamAudio *cam;
        int shift1;
        int dist;
        int shift2;
        int car_speed;
        int vel_dir_dot;
        int v_car;
        int cam_speed;
        int v_cam;
        int c_sound;
        int dx;

        cam = g_gtmain_active_camera_ptr;
        shift1 = vector_scale_to_short(&scratch->pos_dir, car->pos);
        dist = short_vector_normalize(&scratch->pos_dir, &scratch->pos_dir);
        if (shift1 >= 0) {
            dist = (dist << shift1) >> 4;
        } else {
            dist = (dist >> shift1) >> 4;
        }

        shift2 = vector_scale_to_short(&scratch->vel_dir, car->vel);
        car_speed = short_vector_normalize(&scratch->vel_dir, &scratch->vel_dir);
        vel_dir_dot = short_vector_dot(&scratch->pos_dir, &scratch->vel_dir);
        if (shift2 >= 0) {
            car_speed = (car_speed << shift2) >> 4;
        } else {
            car_speed = (car_speed >> shift2) >> 4;
        }
        v_car = (car_speed * vel_dir_dot) >> 12;

        cam_speed = cam->speed;
        v_cam = (cam_speed * short_vector_dot(&scratch->pos_dir, cam->dir)) >> 12;
        c_sound = (frame_rate_mode == 2) ? DOPPLER_C_SOUND_2VBLANK : DOPPLER_C_SOUND_1VBLANK;
        pitch = c_sound + v_cam;
        {
            int num = pitch << 12;
            pitch = num / (c_sound + v_car);
        }

        rotate_vector_short(&scratch->pos_dir, cam->mat, &scratch->pos_dir);
        scratch->dv.vx = scratch->pos_dir.vx;
        scratch->dv.vy = scratch->pos_dir.vz;
        dvector_normalize(&scratch->dv, &scratch->dv);

        dx = scratch->dv.vx;
        if (dist <= 0x7fff) {
            dx = (dx * (dist >> 3)) >> 12;
        }
        pan = (dx >> 5) + 64;
        if (pan < 0) {
            pan = 0;
        }
        if (pan >= 128) {
            pan = 127;
        }
    } else {
        pan = 0x40;
        pitch = 0x1000;
#if defined(VERSION_US) || defined(VERSION_EU)
        vol = master_vol;
#else
        vol = 0x4000;
#endif
    }

    eng1->pitch = pitch;
    eng2->pitch = pitch;

    switch (car->view_mode) {
    case 0:
        player_eng_vol = (vol * 1228) >> 12;
        main_eng_vol = (vol * 2457) >> 12;
        whine_vol = (vol * 737) >> 12;
        break;
    case 1:
#if defined(VERSION_US) || defined(VERSION_EU)
        player_eng_vol = (master_vol * 1720) >> 12;
        main_eng_vol = (master_vol * 2211) >> 12;
        whine_vol = player_eng_vol;
#else
        player_eng_vol = (0x4000 * 1720) >> 12;
        main_eng_vol = (0x4000 * 2211) >> 12;
        whine_vol = player_eng_vol;
#endif
        break;
    case 2:
#if defined(VERSION_US) || defined(VERSION_EU)
        player_eng_vol = (master_vol * 2457) >> 12;
        main_eng_vol = (master_vol * 1228) >> 12;
        whine_vol = (master_vol * 2457) >> 12;
#else
        player_eng_vol = (0x4000 * 2457) >> 12;
        main_eng_vol = (0x4000 * 1228) >> 12;
        whine_vol = (0x4000 * 2457) >> 12;
#endif
        break;
    default:
        player_eng_vol = vol;
        main_eng_vol = vol;
        whine_vol = vol;
        break;
    }

    rpm = car->rpm;
    if (is_player) {
        int t_pitch;
        int r;

        eng1->rpm = (player_eng_vol != 0) ? rpm : 0;
        voice_pan_volume(&eng1->vol, player_eng_vol, pan);
        engine_sound_set_priority(eng1, prio + 1);
        engine_sound_update(eng1);

        r = (car->f58 << 12) / 6144;
        t_pitch = (r * pitch) >> 12;
        if (t_pitch == 0) {
            whine_vol = 0;
        } else if (t_pitch < 0x1000) {
            whine_vol = (whine_vol * t_pitch) >> 12;
        }
        car_voice_update(&car->f8ad, 24, whine_vol, pan, prio + 2, t_pitch);
    }

    eng2->rpm = (main_eng_vol != 0) ? rpm : 0;
    voice_pan_volume(&eng2->vol, main_eng_vol, pan);
    engine_sound_set_priority(eng2, prio);
    engine_sound_update(eng2);

    if (is_player || replay == 1) {
        int v = (vol * 3072) >> 12;
        car_voice_update(&car->f8ac, 21, (car->f8ae * v) / 0x4000, pan, prio + 4, pitch);
    }

    if (replay == 0 && car->f4a == frame_rate) {
        int s = car->f52 << 3;
        if (s >= 0x1000) {
            s = 0x1000;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        play_sfx_pan_west(13, (vol * s) >> 12, pan, prio + 3);
#else
        play_sfx_pan(13, (vol * s) >> 12, pan, prio + 3);
#endif
    }
}
