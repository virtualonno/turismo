#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"
#include "gtmain_internal.h"
void spu_set_transfer_mode();

#include "psx_hw.h"

#if defined(VERSION_US)
extern int g_gtmain_us_vsync_tick_count;
#define TICK_COUNT g_gtmain_us_vsync_tick_count
#elif defined(VERSION_EU)
extern int g_gtmain_eu_vsync_tick_count;
#define TICK_COUNT g_gtmain_eu_vsync_tick_count
#else
#define TICK_COUNT g_gtmain_vsync_tick_count
#endif

/* Original Polyphony name: gtosExit (Test Drive GTMAIN 0x8004c390:
 * "gtosExit(%dbyte): EDC = %08X\n"). */
void gtosExit(int state_buf)
{
    GtosSpuState *state = (GtosSpuState *)state_buf;
    int i;
    int elapsed = TICK_COUNT / GTOS_STATE_FRAME_RATE;
    int total = ((int *)state->data)[GTOS_STATE_ELAPSED_SECONDS_OFFSET / 4];
    state->magic = GTOS_STATE_MAGIC;
    ((int *)state->data)[GTOS_STATE_ELAPSED_SECONDS_OFFSET / 4] = elapsed + total;
    state->checksum = compute_edc_checksum((void *)state, offsetof(GtosSpuState, checksum));
    i = 0;
    do {
        short *voice = (volatile short *)(SPU_REG_BASE + (i * SPU_VREG_COUNT * sizeof(short)));
        ++i;
        voice[SPU_VREG_VOL_R] = 0;
        voice[SPU_VREG_VOL_L] = 0;
    } while (i < SPU_VOICE_COUNT);
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(0);
    SpuWrite((unsigned char *)state_buf, 0xb3c0);
    SpuIsTransferCompleted(1);
}
