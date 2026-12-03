#include "spu_voice.h"
#include "voice.h"
#include "gt_crt.h"

void SpuInit(void);
void spu_set_transfer_mode(int mode);
void gtos_sound_set_rate(int rate);

void gtos_sound_init(void)
{
    if (gtos_sound_initialized == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&gtos_voice_pool, 0, sizeof(gtos_voice_pool));
        gtos_voice_pool.last_voice = 23;
        gtos_sound_set_rate(60);
        gtos_sound_initialized = 1;
    }
}

void gtos_sound_set_rate(int rate)
{
    gtos_voice_pool.rate = rate;
    gtos_voice_pool.scale = (rate << 8) / 60;
}
