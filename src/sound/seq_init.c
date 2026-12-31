/* Sequencer driver initialization and tick rate configuration. */
#include "audio/gt_sound.h"
#include "gt_crt.h"

int g_seq_initialized = 0;

void seq_driver_init(void)
{
    int i;
    struct GtosSeqSlot *p;

    if (g_seq_initialized == 0) {
        crt_memset(&g_seq_state, 0, sizeof(g_seq_state));
        g_seq_state.head = 0;
        g_seq_state.vol = 0x3fff;
        g_seq_state.next_slot = 0;
        p = g_seq_state.slots;
        for (i = 0; i < 25; i++, p++) {
            p->handle = -1;
        }
        seq_set_rate(60);
        g_seq_initialized = 1;
    }
}

void seq_set_rate(int tick_rate)
{
    g_seq_state.rate = tick_rate;
}
