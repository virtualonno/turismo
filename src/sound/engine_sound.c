#include "gt_config.h"
#include "gt_race_manifests.h"
#include "gt_sound.h"

extern short gt_sin_tbl[];

#if GT_LOCALE_EU
void engine_sound_set_pitch(struct EngineSoundState *s, int ch_idx, unsigned int rpm)
#else
void engine_sound_set_pitch(struct EngineSoundState *s, int ch_idx, unsigned int rpm, int limit)
#endif
{
    struct EngineSampleEntry *e;
    unsigned int x;

    e = &s->eng[s->ch[ch_idx].idx];
    x = (e->mul * rpm) / (unsigned int)(int)e->div;
    x = ((unsigned int)(int)s->gain * x) >> 12;
    if (x == 0) {
        x = 1;
    }
#if !GT_LOCALE_EU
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

#if GT_LOCALE_EU
void engine_sound_set_volume(struct EngineSoundState *s, int ch_idx, int rpm)
#else
void engine_sound_set_volume(struct EngineSoundState *s, int ch_idx, int rpm, int limit)
#endif
{
    struct EngineSampleEntry *e;
    int other_idx;
    int ratio;
    int vl;
    int vr;

    e = s->ch[ch_idx].idx + s->eng;
    ratio = 0x4000;
    other_idx = s->ch[(ch_idx + 1) & 1].idx;
    if (other_idx >= 0) {
        struct EngineSampleEntry *other = other_idx + s->eng;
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
#if !GT_LOCALE_EU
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

void engine_sound_update(struct EngineSoundState *s)
{
    int rpm;
    int i;
    struct EngineSampleEntry *prev;
    struct EngineSampleEntry *cur;

    rpm = s->rpm;
#if !GT_LOCALE_EU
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
#if GT_LOCALE_EU
        if (s->ch[i].idx >= 0) {
            engine_sound_set_pitch(s, i, rpm);
            engine_sound_set_volume(s, i, rpm);
        }
#endif
        if (s->ch[i].idx == s->ch[i].cur_idx && s->ch[i].handle >= 0) {
            if (s->ch[i].idx >= 0) {
#if !GT_LOCALE_EU
                engine_sound_set_pitch(s, i, rpm, 1);
                engine_sound_set_volume(s, i, rpm, 1);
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
                union {
                    struct VoiceDesc desc;
                    unsigned int vol_word;
                } vp;
#if !GT_LOCALE_EU
                engine_sound_set_pitch(s, i, rpm, 0);
                engine_sound_set_volume(s, i, rpm, 0);
#endif
                s->ch[i].ssa = s->eng[s->ch[i].idx].spu_addr >> 3;
                /* Original: EngineSoundChannel in include/gt_sound.h holds adjacent short vol_l/vol_r; IDO 7.1 requires a single 32-bit lw/sw copy here. */
                vp.vol_word = *(unsigned int *)&s->ch[i].vol_l;
                vp.desc.pitch = s->ch[i].pitch;
                vp.desc.ssa = s->ch[i].ssa;
                vp.desc.adsr = ENGINE_SOUND_ADSR_INIT;
                vp.desc.prio = s->prio;
                vp.desc.length = 0;
                vp.desc.rev = 1;
                voice_play(&s->ch[i].handle, &vp.desc);
            }
            s->ch[i].cur_idx = s->ch[i].idx;
        }
    }
}

void engine_sound_init(struct EngineSoundState *s, struct EngineSampleBank *bank, int idx, int prio)
{
    int i;
    s->prio = prio;
    s->count = bank->groups[idx].count;
    s->eng = bank->groups[idx].samples;
    s->gain = 0x1000;
    s->vol_l = 0x3fff;
    s->vol_r = 0x3fff;
    s->base_scale = 0x4000;
    for (i = 0; i < 2; i++) {
        s->ch[i].handle = -1;
        s->ch[i].idx = -1;
        s->ch[i].cur_idx = -1;
    }
}

void engine_sound_stop(struct EngineSoundState *s)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (s->ch[i].handle >= 0) {
            voice_key_off(&s->ch[i].handle);
            voice_release(&s->ch[i].handle);
        }
    }
}

void engine_sound_set_priority(struct EngineSoundState *s, unsigned char prio)
{
    int i;
    s->prio = prio;
    for (i = 0; i < 2; i++) {
        if (s->ch[i].handle >= 0) {
            voice_set_priority(&s->ch[i].handle, prio);
        }
    }
}

struct EngineSampleBank *engine_bank_relocate(struct EngineSampleBank *b, unsigned int spu_addr)
{
    unsigned int delta;
    int i;
    unsigned int j;
    struct EngineSampleEntry *p;

    if (b->magic != 0x4e474e45) {
        return 0;
    }
    delta = (unsigned int)b - b->base;
    b->base = (unsigned int)b;
    b->sample_data_addr += delta;
    for (i = 0; i < 2; i++) {
        if (b->groups[i].samples != 0) {
            *(struct EngineSampleEntry * volatile *)&b->groups[i].samples = (struct EngineSampleEntry *)((char *)*(struct EngineSampleEntry * volatile *)&b->groups[i].samples + delta);
        }
    }
    if (spu_addr != 0) {
        unsigned int sdelta = spu_addr - b->spu_base;
        b->spu_base = spu_addr;
        for (i = 0; i < 2; i++) {
            for (j = 0, p = b->groups[i].samples; j < b->groups[i].count; j++, p++) {
                /* Original: group count is 0 whenever samples is null. */
                p->spu_addr += sdelta;
            }
        }
    }
    return b;
}
