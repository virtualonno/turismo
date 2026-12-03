/* Remove a sequence from the sequencer and its playback slots. */
#include "sequence.h"

extern struct GtosSequencer g_gtmenu_seq_engine_state;

void seq_stop(struct GtosSequence *seq)
{
    int i;
    struct GtosSeqSlot *p;
    seq_unlink(seq);
    for (i = 0, p = g_gtmenu_seq_engine_state.slots; i < 25; i++, p++) {
        if (p->seq == seq) {
            p->seq = 0;
        }
    }
}
