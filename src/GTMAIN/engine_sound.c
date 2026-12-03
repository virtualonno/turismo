#include "sound_driver.h"
#include "gtmain_internal.h"

char g_gtmain_spu_driver_tick_count[16] = { 0 };
char sound_initialized[16] = { 0 };
char seq_initialized[16] = { 0 };
struct EnginePitchEntry {
    short div;
    short min;
    short max;
    short vol;
    unsigned int mul;
    int spu_addr;
};
struct EnginePitchChannel {
    char handle;
    signed char idx;
    short volume_words[3];
    unsigned short pitch;
    short ssa;
};
struct EnginePitchState {
    struct EnginePitchEntry *eng;
    short header_words[3];
    short gain;
    int volume_pair;
    struct EnginePitchChannel ch[2];
};

#ifdef VERSION_EU
void engine_sound_set_pitch(struct EnginePitchState *s, int ch_idx, unsigned int rpm)
#else
void engine_sound_set_pitch(struct EnginePitchState *s, int ch_idx, unsigned int rpm, int limit)
#endif
{
    struct EnginePitchEntry *e;
    unsigned int x;

    e = &s->eng[s->ch[ch_idx].idx];
    x = (e->mul * rpm) / (unsigned int)(int)e->div;
    x = ((unsigned int)(int)s->gain * x) >> 12;
    if (x == 0) {
        x = 1;
    }
#ifndef VERSION_EU
    if (limit != 0) {
        unsigned int cur = s->ch[ch_idx].pitch;
        if (x > cur * 2) {
            x = cur * 2;
        } else if (x < cur / 2) {
            x = cur / 2;
        }
    }
#endif
    s->ch[ch_idx].pitch = x;
}

struct EngineVolumeEntry {
    short div;
    short min;
    short max;
    short vol;
    unsigned int mul;
    int spu_addr;
};
struct EngineVolumeChannel {
    signed char handle;
    signed char idx;
    signed char cur_idx;
    char reserved;
    short vol_l;
    short vol_r;
    unsigned short pitch;
    short ssa;
};
struct EngineVolumeState {
    struct EngineVolumeEntry *eng;
    unsigned char count;
    unsigned char prio;
    short base_scale;
    unsigned short rpm;
    short gain;
    short vol_l;
    short vol_r;
    struct EngineVolumeChannel ch[2];
};


#ifdef VERSION_EU
void engine_sound_set_volume(struct EngineVolumeState *s, int ch_idx, int rpm)
#else
void engine_sound_set_volume(struct EngineVolumeState *s, int ch_idx, int rpm, int limit)
#endif
{
    struct EngineVolumeEntry *e;
    int other_idx;
    int ratio;
    int vl;
    int vr;

    e = s->ch[ch_idx].idx + s->eng;
    ratio = 0x4000;
    other_idx = s->ch[(ch_idx + 1) & 1].idx;
    if (other_idx >= 0) {
        struct EngineVolumeEntry *other = other_idx + s->eng;
        if (rpm < e->min) {
            ratio = ((rpm - other->max) << 14) / (e->min - other->max);
        } else if (rpm > e->max) {
            ratio = ((other->min - rpm) << 14) / (other->min - e->max);
        }
    }
    ratio = (gt_sin_tbl[((unsigned int)(ratio << 10) >> 14) & 0xfff] * 0x3fff) >> 12;
    ratio = ((unsigned int)(int)e->vol * (unsigned int)ratio) >> 14;
    vl = ((unsigned int)(int)s->vol_l * (unsigned int)ratio) >> 14;
    vr = ((unsigned int)(int)s->vol_r * (unsigned int)ratio) >> 14;
#ifndef VERSION_EU
    if (limit != 0) {
        int cur_l = s->ch[ch_idx].vol_l;
        int cur_r = s->ch[ch_idx].vol_r;
        if (vl > cur_l + 4096) {
            vl = cur_l + 4096;
        } else if (vl < cur_l - 4096) {
            vl = cur_l - 4096;
        }
        if (vr > cur_r + 4096) {
            vr = cur_r + 4096;
        } else if (vr < cur_r - 4096) {
            vr = cur_r - 4096;
        }
    }
#endif
    s->ch[ch_idx].vol_l = vl;
    s->ch[ch_idx].vol_r = vr;
}

struct EngineUpdateEntry {
    short div;
    short min;
    short max;
    short vol;
    unsigned int mul;
    unsigned int spu_addr;
};
struct EngineUpdateChannel {
    signed char handle;
    signed char idx;
    signed char cur_idx;
    char reserved;
    short vol_l;
    short vol_r;
    unsigned short pitch;
    unsigned short ssa;
};
struct EngineUpdateState {
    struct EngineUpdateEntry *eng;
    unsigned char count;
    unsigned char prio;
    short base_scale;
    unsigned short rpm;
    short gain;
    short vol_l;
    short vol_r;
    struct EngineUpdateChannel ch[2];
};

void voice_set_pitch(signed char *h, unsigned short pitch);
void voice_key_off(signed char *h);
void voice_release(signed char *h);

void engine_sound_update(struct EngineUpdateState *s)
{
    int rpm;
    int i;
    struct EngineUpdateEntry *prev;
    struct EngineUpdateEntry *cur;

    rpm = s->rpm;
#ifndef VERSION_EU
    if (rpm < 200) {
        rpm = 200;
    }
#endif
    prev = 0;
    cur = s->eng;
    for (i = 0; i < (int)s->count; i++, cur++) {
        if (rpm >= cur->min && rpm <= cur->max) {
            s->ch[0].idx = i;
            s->ch[1].idx = -1;
            break;
        }
        if (prev != 0 && rpm > prev->max && rpm < cur->min) {
            s->ch[0].idx = i - 1;
            s->ch[1].idx = i;
            break;
        }
        prev = cur;
    }
    if (s->ch[0].idx == s->ch[1].cur_idx || s->ch[1].idx == s->ch[0].cur_idx) {
        signed char swap_index = s->ch[0].idx;
        s->ch[0].idx = s->ch[1].idx;
        s->ch[1].idx = swap_index;
    }
    for (i = 0; i < 2; i++) {
#ifdef VERSION_EU
        if (s->ch[i].idx >= 0) {
            engine_sound_set_pitch((struct EnginePitchState *)s, i, rpm);
            engine_sound_set_volume((struct EngineVolumeState *)s, i, rpm);
        }
#endif
        if (s->ch[i].idx == s->ch[i].cur_idx && s->ch[i].handle >= 0) {
            if (s->ch[i].idx >= 0) {
#ifndef VERSION_EU
                engine_sound_set_pitch((struct EnginePitchState *)s, i, rpm, 1);
                engine_sound_set_volume((struct EngineVolumeState *)s, i, rpm, 1);
#endif
                voice_set_pitch(&s->ch[i].handle, s->ch[i].pitch);
                voice_set_volume(&s->ch[i].handle, (struct VolPair *)&s->ch[i].vol_l);
            }
        } else {
            if (s->ch[i].handle >= 0) {
                voice_key_off(&s->ch[i].handle);
                voice_release(&s->ch[i].handle);
            }
            if (s->ch[i].idx >= 0) {
                struct VoiceDesc vp;
#ifndef VERSION_EU
                engine_sound_set_pitch((struct EnginePitchState *)s, i, rpm, 0);
                engine_sound_set_volume((struct EngineVolumeState *)s, i, rpm, 0);
#endif
                s->ch[i].ssa = s->eng[s->ch[i].idx].spu_addr >> 3;
                *(unsigned int *)&vp.vol = *(unsigned int *)&s->ch[i].vol_l;
                vp.pitch = s->ch[i].pitch;
                vp.ssa = s->ch[i].ssa;
#ifdef VERSION_EU
                vp.adsr = 0x7000f;
#else
                vp.adsr = 0x3000f;
#endif
                vp.prio = s->prio;
                vp.length = 0;
                vp.rev = 1;
                voice_play(&s->ch[i].handle, &vp);
            }
            s->ch[i].cur_idx = s->ch[i].idx;
        }
    }
}

void engine_sound_init(struct EngineInitState *s, struct EngineInitBank *bank, int idx, int prio)
{
    int i;
    s->prio = prio;
    s->count = bank->entries[idx].count;
    s->ptr = bank->entries[idx].ptr;
    s->gain = 0x1000;
    s->vol_l = 0x3fff;
    s->vol_r = 0x3fff;
    s->base_scale = 0x4000;
    for (i = 0; i < 2; i++) {
        s->ch[i].handle = -1;
        s->ch[i].index = -1;
        s->ch[i].current_index = -1;
    }
}

struct EngineStopChannel {
    signed char handle;
    unsigned char tail_padding[11];
};
struct EngineStopState {
    int header_words[4];
    struct EngineStopChannel ch[2];
};

void voice_key_off(signed char *handle);
void voice_release(signed char *handle);

void engine_sound_stop(struct EngineStopState *s)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (s->ch[i].handle >= 0) {
            voice_key_off(&s->ch[i].handle);
            voice_release(&s->ch[i].handle);
        }
    }
}

struct EnginePriorityChannel {
    signed char handle;
    unsigned char tail_padding[11];
};
struct EnginePriorityState {
    unsigned char lead_padding[5];
    unsigned char prio;
    unsigned char tail_padding[10];
    struct EnginePriorityChannel ch[2];
};

void voice_set_priority(signed char *handle, unsigned char prio);

void engine_sound_set_priority(struct EnginePriorityState *s, unsigned char prio)
{
    int i;
    s->prio = prio;
    for (i = 0; i < 2; i++) {
        if (s->ch[i].handle >= 0) {
            voice_set_priority(&s->ch[i].handle, prio);
        }
    }
}

struct EngineBankSample {
    int header_words[3];
    unsigned int spu_addr;
};
struct EngineBankGroup {
    unsigned int count;
    struct EngineBankSample *samples;
};
struct EngineSampleBank {
    unsigned int magic;
    unsigned int base;
    unsigned int header_size;
    unsigned int spu_base;
    unsigned int sample_data_size;
    unsigned int sample_data_addr;
    struct EngineBankGroup groups[2];
};

struct EngineSampleBank *engine_bank_relocate(struct EngineSampleBank *b, unsigned int spu_addr)
{
    unsigned int delta;
    int i;
    unsigned int j;
    struct EngineBankSample *p;

    if (b->magic != 0x4e474e45) {
        return 0;
    }
    delta = (unsigned int)b - b->base;
    b->base = (unsigned int)b;
    b->sample_data_addr += delta;
    for (i = 0; i < 2; i++) {
        if (b->groups[i].samples != 0) {
            *(unsigned int *)&b->groups[i].samples += delta;
        }
    }
    if (spu_addr != 0) {
        unsigned int sdelta = spu_addr - b->spu_base;
        b->spu_base = spu_addr;
        for (i = 0; i < 2; i++) {
            for (j = 0, p = b->groups[i].samples; j < b->groups[i].count; j++, p++) {
                p->spu_addr += sdelta;
            }
        }
    }
    return b;
}
