#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "spu_voice.h"
#include "gtmenu_internal.h"

void spu_set_transfer_mode(int mode);

/* Silence SPU voices, update elapsed playtime and checksum, and write state to SPU RAM. */
void gtosExit(GtosSpuState *state)
{
    int i;

    state->magic = GTOS_STATE_MAGIC;
    state->elapsed_seconds += g_gtmenu_vsync_session_frames / GTOS_STATE_FRAME_RATE;
    state->checksum = compute_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    for (i = 0; i < 24; i++) {
        ((volatile SpuVoiceReg *)0x1f801c00)[i].vol_r = 0;
        ((volatile SpuVoiceReg *)0x1f801c00)[i].vol_l = 0;
    }
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
