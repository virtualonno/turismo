#include "spu_voice.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "inst_bank.h"
#include "gt_sound.h"

int sample_volume = 0x4000;

void sound_play_sample(struct Sample *smpl, int vol, int pan, int prio)
{
    struct VoiceParam vp;

    if (sample_volume != 0) {
        vol *= sample_volume;
        vol /= 0x4000;
        voice_pan_volume(&vp.vol, (vol * smpl->vol) / 0x4000, pan);
        vp.pitch = voice_note_to_pitch(smpl->min_note << 8, smpl->base_note);
        vp.adsr1 = smpl->adsr1;
        vp.adsr = smpl->adsr2_and_len;
        vp.ssa = smpl->spu_off;
        if (prio < 0) {
            vp.prio = smpl->prio;
        } else {
            vp.prio = prio;
        }
        vp.rev = smpl->rev;
        voice_play(0, (struct VoiceDesc *)&vp);
    }
}
#endif
