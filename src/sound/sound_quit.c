/* Shut down the SPU sound driver, silencing all voices and disabling reverb. */
#include "audio/gt_sound.h"

extern void SpuQuit(void);

void sound_quit(void)
{
    if (g_sound_initialized != 0) {
        g_sound_initialized = 0;
        voice_stop_all();
        if (g_sound_voice_state.reverb_configured != 0) {
            spu_set_reverb_mode(0);
            spu_set_reverb_enable(0);
        }
        SpuQuit();
    }
}
