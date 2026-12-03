#include "spu_voice.h"
#include "gtmenu_internal.h"

extern void SpuQuit(void);

void spu_driver_quit(void)
{
    if (g_gtmenu_spu_driver_ready != 0) {
        g_gtmenu_spu_driver_ready = 0;
        spu_silence_voices();
        if (g_gtmenu_spu_voice_state.reverb_configured != 0) {
            spu_set_reverb_preset(0);
            spu_set_reverb_enable(0);
        }
        SpuQuit();
    }
}
