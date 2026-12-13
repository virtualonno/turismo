#include <sys/types.h>
#include <libspu.h>
#include "gtend_internal.h"
#include "gtos_state.h"
#include "psx_hw.h"
void spu_set_transfer_mode(int mode);

typedef struct {
    short volumeLeft;
    short volumeRight;
    short other[6];
} SpuVoiceRegisters;

/* Updates elapsed session time and checksum, mutes SPU voices, and saves state to SPU RAM. */
void gtosExit(GtosSpuState *state)
{
    int elapsed;
    int i;

#ifdef VERSION_EU
    elapsed = g_gtend_session_vsync_ticks / 50;
#else
    elapsed = g_gtend_session_vsync_ticks / 60;
#endif
    state->magic = GTOS_STATE_MAGIC;
    state->elapsed_seconds += elapsed;
    state->checksum = gtos_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    i = 0;
    do {
        volatile SpuVoiceRegisters *voice = (volatile SpuVoiceRegisters *)SPU_REG_BASE + i++;
        voice->volumeRight = 0;
        voice->volumeLeft = 0;
    } while (i < 24);
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
