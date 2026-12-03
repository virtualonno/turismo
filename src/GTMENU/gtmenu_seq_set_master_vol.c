#if defined(VERSION_US) || defined(VERSION_EU)
#include "sequencer.h"

extern struct GtosSequencer g_gtmenu_seq_engine_state;

void gtmenu_seq_update_volume_gtmenu(struct GtosSequence *s);

void gtmenu_seq_set_master_vol(unsigned short vol)
{
    struct GtosSequence *seq;

    g_gtmenu_seq_engine_state.vol = vol;
    for (seq = g_gtmenu_seq_engine_state.head; seq != 0; seq = seq->next) {
        gtmenu_seq_update_volume_gtmenu(seq);
    }
}
#endif
