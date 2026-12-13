#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "psx_hw.h"
#include "spu_voice.h"
#include "gtos_internal.h"

unsigned int calc_edc(const unsigned char *buf, unsigned int len);
int spu_set_transfer_addr(int addr);
void spu_set_transfer_mode(int mode);

/* Updates the elapsed session time, mutes SPU voices, and writes session state to SPU RAM. */
void gtosExit(GtosSpuState *state)
{
    int i;

    state->elapsed_seconds += g_gtos_session_vsync_ticks / GTOS_STATE_FRAME_RATE;
    state->magic = GTOS_STATE_MAGIC;
    state->checksum = calc_edc((const unsigned char *)state, (unsigned long)&((GtosSpuState *)0)->checksum);
    i = 0;
    do {
        volatile SpuVoiceReg *voice = (volatile SpuVoiceReg *)SPU_REG_BASE + i++;
        voice->vol_r = 0;
        voice->vol_l = 0;
    } while (i < 24);
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
