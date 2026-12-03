#include "voice.h"
#include "gtos_internal.h"

extern void SpuQuit(void);

void gtos_sound_quit(void)
{
    if (gtos_sound_initialized != 0) {
        gtos_sound_initialized = 0;
        voice_stop_all();
        if (gtos_voice_pool.reverb_configured != 0) {
            spu_set_reverb_mode(0);
            spu_set_reverb_enable(0);
        }
        SpuQuit();
    }
}
