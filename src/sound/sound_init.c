/* Sound driver initialization: SPU setup at full master volume and 60 Hz tick rate. */
#include "gt_sound.h"
#include "gt_crt.h"

int g_sound_initialized = 0;

void SpuInit(void);
void spu_set_transfer_mode(int mode);

void sound_init(void)
{
    if (g_sound_initialized == 0) {
        volatile struct SpuRegs *spu = (volatile struct SpuRegs *)SPU_REG_BASE;
        SpuInit();
        spu->mvol_l = 0x3fff;
        spu->mvol_r = 0x3fff;
        spu_set_transfer_mode(0);
        crt_memset(&g_sound_voice_state, 0, sizeof(g_sound_voice_state));
        g_sound_voice_state.last_voice = 23;
        sound_set_rate(60);
        g_sound_initialized = 1;
    }
}

void sound_set_rate(int rate)
{
    g_sound_voice_state.rate = rate;
    g_sound_voice_state.scale = (rate << 8) / 60;
}
