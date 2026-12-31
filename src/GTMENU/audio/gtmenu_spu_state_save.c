#include <sys/types.h>
#include <libspu.h>
#include "system/gtos_state.h"
#include "hw/psx_hw.h"
#include "spu_voice.h"
#include "../gtmenu_internal.h"
#include "audio/audio_decls.h"


/* Silence SPU voices, update elapsed playtime and checksum, and write state to SPU RAM. */
void gtosExit(GtosSpuState *state)
{
    int i;

    state->magic = GTOS_STATE_MAGIC;
    state->elapsed_seconds += g_gtmenu_vsync_session_frames / GTOS_STATE_FRAME_RATE;
    state->checksum = compute_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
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
