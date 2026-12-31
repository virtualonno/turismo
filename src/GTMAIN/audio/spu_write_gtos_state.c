#include "gt_config.h"
#include <sys/types.h>
#include <libspu.h>
#include "system/gtos_state.h"
#include "../gtmain_internal.h"
#include "hw/psx_hw.h"
#include "audio/audio_decls.h"
#include "../gtmain_data_externs.h"

#if GT_LOCALE_US
#define TICK_COUNT g_gtmain_us_vsync_tick_count
#elif GT_LOCALE_EU
#define TICK_COUNT g_gtmain_eu_vsync_tick_count
#else
#define TICK_COUNT g_gtmain_vsync_tick_count
#endif

/* Serialize SPU driver state with its EDC checksum into the handoff buffer. */
void gtosExit(GtosSpuState *state)
{
    int i;
    int elapsed = TICK_COUNT / GTOS_STATE_FRAME_RATE;
    int total = state->elapsed_seconds;
    state->magic = GTOS_STATE_MAGIC;
    state->elapsed_seconds = elapsed + total;
    state->checksum = calc_edc((void *)state, offsetof(GtosSpuState, checksum));
    i = 0;
    do {
        short *voice = (short *)(SPU_REG_BASE + (i * SPU_VREG_COUNT * sizeof(short)));
        ++i;
        voice[SPU_VREG_VOL_R] = 0;
        voice[SPU_VREG_VOL_L] = 0;
    } while (i < SPU_VOICE_COUNT);
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(0);
    SpuWrite((unsigned char *)state, 0xb3c0);
    SpuIsTransferCompleted(1);
}
