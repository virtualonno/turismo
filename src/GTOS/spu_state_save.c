#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "spu_voice.h"
#include "gtos_internal.h"

int calc_edc();
int spu_set_transfer_addr();
void spu_set_transfer_mode();

/* Original Polyphony name: gtosExit (Test Drive GTMAIN 0x8004c390:
 * "gtosExit(%dbyte): EDC = %08X\n"). */
void gtosExit(GtosSpuState *state)
{
    int i;

    ((int *)state->data)[GTOS_STATE_ELAPSED_SECONDS_OFFSET / 4] += g_gtos_session_vsync_ticks / GTOS_STATE_FRAME_RATE;
    state->magic = GTOS_STATE_MAGIC;
    state->checksum = calc_edc(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    for (i = 0; i < 24; i++) {
        ((volatile SpuVoiceReg *)0x1f801c00)[i].vol_r = 0;
        ((volatile SpuVoiceReg *)0x1f801c00)[i].vol_l = 0;
    }
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
