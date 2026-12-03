#include "gtend_internal.h"

extern void SpuQuit(void);
void sound_stop_all_voices_gtend(void);

void sound_driver_quit(void)
{
    if (g_gtend_spu_driver_ready != 0) {
        g_gtend_spu_driver_ready = 0;
        sound_stop_all_voices_gtend();
        if (g_gtend_spu_reverb_active != 0) {
            spu_reverb_set_mode(0);
            spu_reverb_set_enable(0);
        }
        SpuQuit();
    }
}
