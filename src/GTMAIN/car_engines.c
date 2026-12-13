#include "car_physics.h"
#include "gt_sound.h"
#include "sound_entry_def.h"
#include "gtmain_internal.h"

void car_voice_update(signed char *handle, int id, int vol, int pan, int priority, int pitch)
{
    SoundEntry *entry;
    int p;
    struct VoiceDesc param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0)
#else
    if (g_gtmain_sfx_volume_setting == 0)
#endif
    {
        if (vol != 0) {
            entry = (SoundEntry *)(id * 20 + (int)g_gtmain_sfx_entry_table);
#if defined(VERSION_US) || defined(VERSION_EU)
            vol *= g_gtmain_sfx_volume_setting + 1;
            vol /= 256;
#endif
            if (vol >= 0x4000) {
                vol = 0x3fff;
            }
            voice_pan_volume(&param.vol, (vol * entry->volume) / 0x4000, pan);
            p = voice_note_to_pitch(entry->note << 8, entry->base_note);
            p *= pitch;
            p /= 0x1000;
            if (*handle >= 0) {
                voice_set_pitch(handle, p & 0xffff);
                voice_set_volume(handle, &param.vol);
            } else {
                param.pitch = p;
                param.length = entry->adsr1;
                param.adsr = entry->adsr;
                param.ssa = entry->ssa;
                if (priority < 0) {
                    param.prio = entry->prio;
                } else {
                    param.prio = priority;
                }
                param.rev = entry->rev;
                voice_play(handle, &param);
            }
        } else if (*handle >= 0) {
            voice_key_off(handle);
            voice_release(handle);
        }
    }
}

/* Plays effect id from the race effect table at a volume, pan and voice priority. */

void sfx_play_entry(SoundEntry *entry, int vol, int pan, int prio);

void play_sfx_pan(int id, int vol, int pan, int prio)
{
#ifndef VERSION_WEST
    if (g_gtmain_sfx_volume_setting == 0)
#endif
    {
        sfx_play_entry((void *)(id * 20 + (int)g_gtmain_sfx_entry_table), vol, pan, prio);
    }
}

void sfx_play_stereo(SoundEntry *entry, int stereo);

void play_race_sfx(int sfx_id)
{
    int f;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0) {
        return;
    }
#endif
    f = 0;
    if (sfx_id == 8 || sfx_id == 10) {
        f = 1;
    }
    sfx_play_stereo(g_gtmain_sfx_entry_table + sfx_id * 20, f);
}

extern char g_gtmain_car_slots[];

enum {
    FOREACH_CAR_P1 = 1,
    FOREACH_CAR_P2 = 2
};

void for_each_car(void (*player1)(CarSlot *), void (*player2)(CarSlot *), void (*other)(CarSlot *))
{
    CarSlot *car = (CarSlot *)g_gtmain_car_slots;
    int i;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        switch (car->driver) {
        case FOREACH_CAR_P1:
            if (player1 != 0) player1(car);
            break;
        case FOREACH_CAR_P2:
            if (player2 != 0) player2(car);
            break;
        default:
            if (other != 0) other(car);
            break;
        }
    }
}

void engine_reverb_on(struct EngineSoundState *eng)
{
    voice_set_reverb(&eng->ch[0].handle, 1);
    voice_set_reverb(&eng->ch[1].handle, 1);
}

extern struct EngineSampleBank *g_gtmain_car_engine_inst_ptr_1[];

void init_car_engine(CarSlot *car, int bank)
{
    struct EngineSoundState *eng0;
    struct EngineSampleBank *inst;
    struct EngineSoundState *eng1;
    /* preserves original 8-byte stack frame padding */
    int unused[2];

    eng0 = &car->engine[0];
    inst = g_gtmain_car_engine_inst_ptrs[bank];
    eng1 = &car->engine[1];
    engine_sound_init(eng0, inst, 0, 0);
    engine_reverb_on(eng0);
    engine_sound_init(eng1, g_gtmain_car_engine_inst_ptr_1[bank], 0, 0);
    engine_reverb_on(eng1);
}

void init_player1_engine(CarSlot *car)
{
    init_car_engine(car, 0);
}

void init_player2_engine(CarSlot *car)
{
    init_car_engine(car, 2);
}

static void init_ai_car_engine(CarSlot *car)
{
    struct EngineSoundState *eng0 = &car->engine[0];
    struct EngineSoundState *eng1 = &car->engine[1];

    engine_sound_init(eng0, g_gtmain_car_engine_inst_ptrs[0], 0, 0);
    engine_reverb_on(eng0);
    engine_sound_stop(eng0);
    engine_sound_init(eng1, g_gtmain_car_engine_inst_ptrs[2], 0, 0);
    engine_reverb_on(eng1);
}

void init_car_engines(void)
{
    for_each_car((void (*)(CarSlot *))init_player1_engine, (void (*)(CarSlot *))init_player2_engine, init_ai_car_engine);
}
