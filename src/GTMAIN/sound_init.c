/* The sound driver's start: the SPU initialised at full master volume and the driver's state
   cleared, with its tick rate set to 60. */
#include <spu_voice.h>
#include "gt_crt.h"

extern int sound_initialized;
extern struct SpuVoiceState g_gtmain_spu_driver_state;

void SpuInit(void);
void spu_set_transfer_mode(int mode);
void sound_set_rate(int rate);

void sound_init(void)
{
    if (sound_initialized == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&g_gtmain_spu_driver_state, 0, sizeof(g_gtmain_spu_driver_state));
        g_gtmain_spu_driver_state.last_voice = 23;
        sound_set_rate(60);
        sound_initialized = 1;
    }
}

void sound_set_rate(int rate)
{
    g_gtmain_spu_driver_state.rate = rate;
    g_gtmain_spu_driver_state.scale = (rate << 8) / 60;
}
