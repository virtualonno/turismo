#include "psx_hw.h"
#include <sys/types.h>
#include <libgte.h>
#include "archive_io.h"
#include "car_physics.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "inst_bank.h"
#include "gt_sound.h"
#include "vector_math.h"
#include "gtmain_internal.h"
#include "game_mode.h"

void stop_car_sound(CarSlot *car)
{
    int pitch;

    engine_sound_stop(&car->engine[0]);
    engine_sound_stop(&car->engine[1]);
    pitch = 0x1000;
    car_voice_update(&car->skid_voice_handle, 0x15, 0, 0x40, 0, pitch);
    car_voice_update(&car->turbo_voice_handle, 0x18, 0, 0x40, 0, pitch);
}

void stop_car_sounds(void)
{
    for_each_car(stop_car_sound, stop_car_sound, stop_car_sound);
}

enum {
    AUDIO_VIEW_EXTERNAL = 0,
    AUDIO_VIEW_CHASE = 1,
    AUDIO_VIEW_COCKPIT = 2
};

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

typedef struct {
    unsigned char lead_padding[0xbc];
    short mat[16];
    unsigned char paddc[0xc];
    int dir[2];
    int speed;
} CamAudio;

void car_voice_update(signed char *handle, int id, int vol, int pan, int priority, int pitch);
void play_sfx_pan(int id, int vol, int pan, int prio);
void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in);
int short_vector_dot(int *vec_a, int *vec_b);
int vec2_normalize_q12(DVECTOR *dst, DVECTOR *src);
void engine_sound_update(struct EngineSoundState *s);
void engine_sound_set_priority(struct EngineSoundState *s, unsigned char prio);

void update_car_audio(ScratchBuf *scratch, CarSlot *car, int car_index, int prio)
{
    struct EngineSoundState *eng1;
    struct EngineSoundState *eng2;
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

    vol = car->camera_scale;
#if defined(VERSION_US) || defined(VERSION_EU)
    master_vol = g_sfx_master_volume;
#endif
    is_player = car->driver;
    eng1 = &car->engine[0];
    eng2 = &car->engine[1];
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

        cam = (CamAudio *)g_gtmain_active_camera_ptr;
        shift1 = vector_scale_to_short(&scratch->pos_dir, car->camera_delta);
        dist = short_vector_normalize(&scratch->pos_dir, &scratch->pos_dir);
        /* Retail GT bug: vector_scale_to_short() returns negative shift when
         * scaling small vectors up, and the retail binary omits unary negation
         * here (emitting MIPS `srav` directly on the negative shift count,
         * which hardware masks mod 32). Writing `(shift1 & 31)` emits an extra
         * `andi` under GCC 2.7.2, so the retail spelling is retained verbatim. */
        if (shift1 >= 0) {
            dist = (dist << shift1) >> 4;
        } else {
            dist = (dist >> shift1) >> 4;
        }

        shift2 = vector_scale_to_short(&scratch->vel_dir, &car->delta.x);
        car_speed = short_vector_normalize(&scratch->vel_dir, &scratch->vel_dir);
        vel_dir_dot = short_vector_dot(&scratch->pos_dir, &scratch->vel_dir);
        /* Same retail negative-shift `srav` omission as shift1 above. */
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

        matrix_mul_svec(&scratch->pos_dir, cam->mat, &scratch->pos_dir);
        scratch->dv.vx = scratch->pos_dir.vx;
        scratch->dv.vy = scratch->pos_dir.vz;
        vec2_normalize_q12(&scratch->dv, &scratch->dv);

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

    eng1->gain = pitch;
    eng2->gain = pitch;

    switch ((unsigned short)car->camera_visibility) {
    case AUDIO_VIEW_EXTERNAL:
        player_eng_vol = (vol * 1228) >> 12;
        main_eng_vol = (vol * 2457) >> 12;
        whine_vol = (vol * 737) >> 12;
        break;
    case AUDIO_VIEW_CHASE:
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
    case AUDIO_VIEW_COCKPIT:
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

    rpm = car->phys.rpm;
    if (is_player) {
        int t_pitch;
        int r;

        eng1->rpm = (player_eng_vol != 0) ? rpm : 0;
        voice_pan_volume((struct VolPair *)&eng1->vol_l, player_eng_vol, pan);
        engine_sound_set_priority(eng1, prio + 1);
        engine_sound_update(eng1);

        r = (car->phys.spool_peak << 12) / 6144;
        t_pitch = (r * pitch) >> 12;
        if (t_pitch == 0) {
            whine_vol = 0;
        } else if (t_pitch < 0x1000) {
            whine_vol = (whine_vol * t_pitch) >> 12;
        }
        car_voice_update(&car->turbo_voice_handle, 24, whine_vol, pan, prio + 2, t_pitch);
    }

    eng2->rpm = (main_eng_vol != 0) ? rpm : 0;
    voice_pan_volume((struct VolPair *)&eng2->vol_l, main_eng_vol, pan);
    engine_sound_set_priority(eng2, prio);
    engine_sound_update(eng2);

    if (is_player || replay == 1) {
        int v = (vol * 3072) >> 12;
        car_voice_update(&car->skid_voice_handle, 21, (car->skid_volume_sum * v) / 0x4000, pan, prio + 4, pitch);
    }

    if (replay == 0 && car->phys.impact_timer == frame_rate) {
        int s = car->phys.impact << 3;
        if (s >= 0x1000) {
            s = 0x1000;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        play_sfx_pan(13, (vol * s) >> 12, pan, prio + 3);
#else
        play_sfx_pan(13, (vol * s) >> 12, pan, prio + 3);
#endif
    }
}

void update_all_car_audio(void)
{
    int node;
    int v2;
    int v3;
    int v4;

    node = g_gtmain_car_render_sort_head;
    v2 = 0;
    v3 = 8;
    v4 = PSX_SCRATCHPAD_ADDR;
    if (node != 0) {
        do {
            update_car_audio(v4, node, v2, v3);
            node = *(int *)node;
            ++v2;
            v3 += 5;
        } while (node != 0);
    }
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_west_bgm_volume;
extern unsigned char g_gtmain_west_sfx_volume;
extern short g_gtmain_spu_cd_volume_us;

void spu_enable_audio_west(void)
{
    unsigned short *spu;

    g_sfx_master_volume = (g_gtmain_west_sfx_volume << 14) / 255;
    g_gtmain_spu_cd_volume_us = (g_gtmain_west_bgm_volume * 32767) / 255;
    do {
        spu = (unsigned short *)SPU_REG_BASE;
    } while (0);
    spu[SPU_REG_SPUCNT] = (spu[SPU_REG_SPUCNT] & ~SPUCNT_CD_REVERB) | SPUCNT_CD_MIX;
}
#else

void spu_enable_audio(void)
{
    unsigned short *spu;
    unsigned int v;

    do {
        spu = (volatile unsigned short *)SPU_REG_BASE;
    } while (0);
    v = spu[SPU_REG_SPUCNT];
    g_gtmain_spu_cd_volume = 0x7fff;
    spu[SPU_REG_SPUCNT] = (v & ~SPUCNT_CD_REVERB) | SPUCNT_CD_MIX;
}
#endif

extern char g_gtmain_common_inst_bank_hdr[];

void load_race_sfx_bank(int bank_index)
{
    gtmain_load_inst_bank((int)g_gtmain_common_inst_bank_hdr, 0x1010, (int)g_gtmain_race_prim_pool_0, 0x500, bank_index);
}

/* Loads the sound archive's instrument bank 2, its samples at SPU address 0x2c800. */

static void load_extra_inst_bank(struct InstBank *bank, int buf, int buf_size)
{
    gtmain_load_inst_bank(bank, 0x2c800, buf, buf_size, 2);
}

static void reset_engine_bank_cache(void)
{
    g_gtmain_car_engine_loaded_ids[0] = -1;
    g_gtmain_car_engine_loaded_ids[1] = -1;
    g_gtmain_car_engine_loaded_ids[2] = -1;
    g_gtmain_car_engine_loaded_ids[3] = -1;
}

/* Loads engine sound bank `index` of the sound archive into the race primitive pool,
   copies its head to bank, relocates both to spu_addr and uploads its samples there. */
struct EngineSampleBank *load_engine_audio_bank(struct EngineSampleBank *bank, int spu_addr, int header, int base_sector, int index)
{
    int path;
    struct EngineSampleBank *loaded;

    path = sound_archive_path();
    loaded = (struct EngineSampleBank *)archive_read_entry((char *)path, (ArchiveHeader *)header, base_sector, index, g_gtmain_race_prim_pool_0, 0);
    crt_memcpy(bank, loaded, loaded->header_size);
    engine_bank_relocate(loaded, spu_addr);
    engine_bank_relocate(bank, spu_addr);
    spu_dma_upload(bank->spu_base, (unsigned char *)loaded->sample_data_addr, loaded->sample_data_size);
    return bank;
}

/* Race sound: loads the instrument banks of the player's car, and of the second
   player's in a 2P battle, when the cars change. */

/* Two instrument bank ids at +0x176 of each 386-byte car record. */
typedef struct {
    unsigned short engine;
    unsigned char between_banks_padding[8];
    unsigned short exhaust;
    unsigned char next_spec_prefix[sizeof(CarSpec) - 12];
} CarBankIds;

struct EngineSampleBank;
extern char g_gtmain_car_engine_inst_buf[];

struct EngineSampleBank *load_engine_audio_bank(struct EngineSampleBank *bank, int spu_addr, int header, int base_sector, int index);
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
int sound_archive_path(void);

void load_car_banks(void)
{
    int ids[4];
    char buf[4096];
    int header;
    int count;
    int changed;
    int i;
    CarBankIds *first = (CarBankIds *)&((CarSpec *)g_gtmain_car_specs)->engine_bank_id;
    unsigned short *exhaust = &first->exhaust;

    ids[0] = first->engine;
    ids[1] = *exhaust;
    if (g_gtmain_active_event_kind == GAME_MODE_2P_BATTLE) {
        CarBankIds *second = first + 1;
        count = 4;
        ids[2] = second->engine;
        ids[3] = second->exhaust;
    } else {
        count = 3;
        ids[2] = 54;
        ids[3] = -1;
    }

    changed = 0;
    for (i = 0; i < 4; i++) {
        if (i < count && g_gtmain_car_engine_loaded_ids[i] != ids[i]) {
            changed = 1;
        }
        g_gtmain_car_engine_loaded_ids[i] = ids[i];
    }

    if (changed) {
        int stream;
        int spu_addr;
        int offset;

        stream = archive_read_header(sound_archive_path(), &header, buf, 4096);
        spu_addr = 0x2c800;
        offset = 0;
        for (i = 0; i < count; i++) {
            struct InstBank *res;

            g_gtmain_car_engine_inst_ptrs[i] = (struct EngineSampleBank *)(g_gtmain_car_engine_inst_buf + offset);
            res = (struct InstBank *)load_engine_audio_bank(g_gtmain_car_engine_inst_buf + offset, spu_addr, stream, header, ids[i] + 3);
            offset += (res->header_size + 3) & ~3;
            spu_addr += (res->spu_data_size + 15) & ~15;
        }
    }
}
