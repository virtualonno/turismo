/* Link a sequence into the active list and reapply master/sequence volumes. */
#include "audio/gt_sound.h"

void seq_link(struct GtosSequence *s)
{
    s->next = g_seq_state.head;
    g_seq_state.head = s;
}

void seq_update_volumes(struct GtosSequence *s)
{
    int i;
    int vol;
    struct GtosSeqTrack *t;

    vol = (g_seq_state.vol * s->vol) >> 14;
    s->cur_vol = vol;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * vol) >> 14;
    }
}

void seq_play(struct GtosSequence *s)
{
    seq_unlink(s);
    seq_update_volumes(s);
    seq_link(s);
}
