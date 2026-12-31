/* Allocate a voice by priority and queue its playback parameters. */
#include "audio/gt_sound.h"

void voice_play(signed char *handle, struct VoiceDesc *param)
{
    int idx = voice_alloc(param->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_sound_voice_state.voices[idx].active = 1;
        g_sound_voice_state.voices[idx].handle = handle;
        voice_start(idx, param);
    }
}
