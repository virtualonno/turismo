#include "sound_driver.h"

extern struct SpuVoiceState g_gtmain_spu_driver_state;

int gtmain_voice_alloc(int prio);
void gtmain_voice_start(int idx, struct VoiceDesc *param);

void voice_play(signed char *handle, struct VoiceDesc *param)
{
    int idx = gtmain_voice_alloc(param->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_gtmain_spu_driver_state.voices[idx].active = 1;
        g_gtmain_spu_driver_state.voices[idx].handle = handle;
        gtmain_voice_start(idx, param);
    }
}
