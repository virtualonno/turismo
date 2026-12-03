#include "sequencer.h"
#include "gt_crt.h"

extern char seq_initialized[];
extern struct GtosSequencer g_gtmain_seq_engine_state;

void seq_set_rate(int tick_rate);

void seq_driver_init(void)
{
    int i;
    struct GtosSeqSlot *p;

    if (*(int *)seq_initialized == 0) {
        crt_memset(&g_gtmain_seq_engine_state, 0, sizeof(g_gtmain_seq_engine_state));
        g_gtmain_seq_engine_state.head = 0;
        g_gtmain_seq_engine_state.vol = 0x3fff;
        g_gtmain_seq_engine_state.next_slot = 0;
        p = g_gtmain_seq_engine_state.slots;
        for (i = 0; i < 25; i++, p++) {
            p->handle = -1;
        }
        seq_set_rate(60);
        *(int *)seq_initialized = 1;
    }
}

extern int g_gtmain_seq_engine_tick_rate;

void seq_set_rate(int tick_rate)
{
    *(short *)&g_gtmain_seq_engine_tick_rate = tick_rate;
}
