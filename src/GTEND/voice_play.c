#include <spu_voice.h>
#include "gtend_internal.h"

extern struct SpuVoiceState g_gtend_spu_voice_mgr;

int voice_alloc(int prio);
void voice_start(int idx, struct VoiceDesc *param);

void voice_play(signed char *handle, struct VoiceDesc *param)
{
    int idx = voice_alloc(param->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_gtend_spu_voice_mgr.voices[idx].active = 1;
        g_gtend_spu_voice_mgr.voices[idx].handle = handle;
        voice_start(idx, param);
    }
}
