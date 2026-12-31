#include <sys/types.h>
#include <libspu.h>
#include "system/gtos_state.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"
#include "audio/audio_decls.h"


/* Read and validate persistent game state from SPU RAM, reinitializing on mismatch. */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = compute_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}
