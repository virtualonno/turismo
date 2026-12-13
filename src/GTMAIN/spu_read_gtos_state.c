#include <sys/types.h>
#include <libspu.h>
#include "gt_crt.h"
#include "gtmain_internal.h"
void spu_set_transfer_mode(int mode);

/* bytes the stored checksum covers; the checksum word follows them */
#if defined(VERSION_US) || defined(VERSION_EU)
#define SUM_SIZE 0xb398
#else
#define SUM_SIZE 0xb394
#endif

/* Load and validate persisted SPU driver state from the handoff buffer. */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(GTOS_STATE_SPU_ADDR);
    spu_set_transfer_mode(0);
    SpuRead((unsigned char *)state, 0xb3c0);
    SpuIsTransferCompleted(1);
    edc = calc_edc((int)state, SUM_SIZE);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, 0xb3c0);
        state->magic = GTOS_STATE_MAGIC;
    }
}