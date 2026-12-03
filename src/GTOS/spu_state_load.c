#include <sys/types.h>
#include <libspu.h>
int calc_edc();
int spu_set_transfer_addr(int addr);
void spu_set_transfer_mode(int mode);

#include "gtos_state.h"
#include "gt_crt.h"

/* Original Polyphony name: gtosInit (Test Drive GTMAIN 0x8004c2e0). */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = calc_edc(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}
