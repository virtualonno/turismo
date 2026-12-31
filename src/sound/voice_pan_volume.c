/* Compute stereo SPU voice volume pair from master volume and pan (0..127). */
#include "audio/gt_sound.h"

void voice_pan_volume(struct VolPair *dst, int vol, int pan)
{
    dst->l = (voice_pan_table[127 - pan] * vol) >> 14;
    dst->r = (voice_pan_table[pan] * vol) >> 14;
}
