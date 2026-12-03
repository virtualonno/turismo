#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "gt_crt.h"
#include "gtend_internal.h"

void spu_set_transfer_mode();

/* Original Polyphony name: gtosInit (Test Drive GTMAIN 0x8004c2e0:
 * "gtosInit(%dbyte): %08X %08X: Data initialized\n"). */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = gtos_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}
