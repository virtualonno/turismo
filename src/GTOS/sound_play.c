#include "spu_voice.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "inst_bank.h"
#include "voice.h"


void pan_volume(short *dst, int vol, int pan);
struct VoiceDesc;
void gtos_voice_play(signed char *handle, struct VoiceDesc *desc);

/* Plays smpl at its min_note; vol is 1.14 fixed point, pan 0..127, and a
   negative prio uses smpl->prio. */
void sound_play_sample(struct Sample *smpl, int vol, int pan, int prio)
{
    struct VoiceParam vp;

    vol *= smpl->vol;
    if (vol < 0) {
        vol += 0x3fff;
    }
    pan_volume(&vp.vol, vol >> 14, pan);
    vp.pitch = note_to_spu_pitch(smpl->min_note << 8, smpl->base_note);
    vp.adsr1 = smpl->adsr1;
    vp.adsr = smpl->adsr2_and_len;
    vp.ssa = smpl->spu_off;
    if (prio < 0) {
        vp.prio = smpl->prio;
    } else {
        vp.prio = prio;
    }
    vp.rev = smpl->rev;
    gtos_voice_play(0, &vp);
}
#endif
