/* Hands the game state to GTOS through SPU RAM. */
#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "psx_hw.h"
#include "boot_internal.h"

extern int g_boot_session_vsync_ticks;
void spu_set_transfer_mode(int);

void store_gtos_state(GtosSpuState *state)
{
    int elapsed_seconds;
    int i;
    int base;

    elapsed_seconds = g_boot_session_vsync_ticks / GTOS_STATE_FRAME_RATE;
    state->magic = GTOS_STATE_MAGIC;
    *(int *)&state->data[GTOS_STATE_ELAPSED_SECONDS_OFFSET] += elapsed_seconds;
    state->checksum = state_checksum((unsigned char *)state, offsetof(GtosSpuState, checksum));
    i = 0;
    base = SPU_REG_BASE;
    do {
        int off = i * (SPU_VREG_COUNT * 2);
        *(short *)(SPU_REG_BASE + SPU_VREG_VOL_R * 2 + off) = 0;
        *(short *)(off + base + SPU_VREG_VOL_L * 2) = 0;
        i++;
    } while (i < SPU_VOICE_COUNT);
    spu_set_transfer_addr(GTOS_STATE_SPU_ADDR);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}

unsigned char g_boot_pad_poll_buf[0x80];
