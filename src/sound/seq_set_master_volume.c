#if defined(VERSION_US) || defined(VERSION_EU)
#include "gt_sound.h"

void seq_set_master_volume(unsigned short vol)
{
    struct GtosSequence *seq;

    g_seq_state.vol = vol;
    for (seq = g_seq_state.head; seq != 0; seq = seq->next) {
        seq_update_volumes(seq);
    }
}
#endif
