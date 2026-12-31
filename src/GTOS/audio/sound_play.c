#include "gt_config.h"
#include "audio/spu_voice.h"

#if GT_LOCALE_JP
#include "audio/inst_bank.h"
#include "audio/gt_sound.h"

/* Plays smpl at its min_note; vol is 1.14 fixed point, pan 0..127, and a
   negative prio uses smpl->prio. */
void sound_play_sample(struct Sample *smpl, int vol, int pan, int prio)
{
    struct VoiceDesc vp;

    vol *= smpl->vol;
    if (vol < 0) {
        vol += 0x3fff;
    }
    voice_pan_volume(&vp.vol, vol >> 14, pan);
    vp.pitch = voice_note_to_pitch(smpl->min_note << 8, smpl->base_note);
    vp.length = smpl->adsr1;
    vp.adsr = smpl->adsr2_and_len;
    vp.ssa = smpl->spu_off;
    if (prio < 0) {
        vp.prio = smpl->prio;
    } else {
        vp.prio = prio;
    }
    vp.rev = smpl->rev;
    voice_play(0, &vp);
}
#endif
