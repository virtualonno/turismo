#include "gt_config.h"
#if GT_LOCALE_WEST
#include "audio/gt_sound.h"

void seq_set_master_volume(unsigned short vol)
{
    struct GtosSequence *seq;

    g_seq_state.vol = vol;
    for (seq = g_seq_state.head; seq != 0; seq = seq->next) {
        seq_update_volumes(seq);
    }
}
#endif
