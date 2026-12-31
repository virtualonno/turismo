/* Remove a sequence from the active sequencer list and release its voice slots. */
#include "audio/gt_sound.h"

void seq_stop(struct GtosSequence *s)
{
    int i;
    struct GtosSeqSlot *p;
    seq_unlink(s);
    for (i = 0, p = g_seq_state.slots; i < 25; i++, p++) {
        if (p->seq == s) {
            p->seq = 0;
        }
    }
}
