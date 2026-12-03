#include "sequencer.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

extern struct GtosSequencer g_gtmenu_seq_engine_state;


void gtmenu_seq_driver_init(void)
{
    int i;
    struct GtosSeqSlot *p;

    if (g_gtmenu_seq_driver_ready == 0) {
        crt_memset(&g_gtmenu_seq_engine_state, 0, sizeof(g_gtmenu_seq_engine_state));
        g_gtmenu_seq_engine_state.head = 0;
        g_gtmenu_seq_engine_state.vol = 0x3fff;
        g_gtmenu_seq_engine_state.next_slot = 0;
        p = g_gtmenu_seq_engine_state.slots;
        for (i = 0; i < 25; i++, p++) {
            p->handle = -1;
        }
        gtmenu_seq_set_rate(60);
        g_gtmenu_seq_driver_ready = 1;
    }
}

extern int g_gtmenu_seq_tick_rate;

void gtmenu_seq_set_rate(int rate)
{
    *(short *)&g_gtmenu_seq_tick_rate = rate;
}
