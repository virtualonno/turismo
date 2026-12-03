#include "gtos_internal.h"

void sound_play_stereo(int sample, int is_stereo)
{
    int pitch;
    int v2;
    int v3;

    if (is_stereo == 0) {
        pitch = 0x4000;
        v3 = 0x40;
        v2 = sample;
    } else {
        sound_play_sample(sample, 0x4000, 0, 0);
        v2 = sample + 0x14;
        pitch = 0x4000;
        v3 = 0x7f;
    }
    sound_play_sample(v2, pitch, v3, 0);
}
