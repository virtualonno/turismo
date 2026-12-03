/* Sequencer: a sequence restarted at the head of the playing list with its volume reapplied to every track. */
#include "sequencer.h"
#include "gtmain_internal.h"

extern struct GtosSequencer g_gtmain_seq_engine_state;


void seq_list_add(struct GtosSequence *s)
{
    s->next = g_gtmain_seq_engine_state.head;
    g_gtmain_seq_engine_state.head = s;
}

void seq_update_volumes(struct GtosSequence *s)
{
    int i;
    int vol;
    struct GtosSeqTrack *t;

    vol = (g_gtmain_seq_engine_state.vol * s->vol) >> 14;
    s->cur_vol = vol;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * vol) >> 14;
    }
}

void seq_play(struct GtosSequence *s)
{
    seq_list_remove(s);
    seq_update_volumes(s);
    seq_list_add(s);
}
