/* Unlink and initialize a sequence instance from a SEQG header and instrument bank. */
#include "audio/gt_sound.h"

void seq_unlink(struct GtosSequence *p)
{
    struct GtosSequence *prev = 0;
    struct GtosSequence *q = g_seq_state.head;
    while (q) {
        if (q == p) {
            if (prev) {
                prev->next = q->next;
            } else {
                g_seq_state.head = q->next;
            }
            return;
        }
        prev = q;
        q = q->next;
    }
}

void seq_open(struct GtosSequence *s, struct SeqHdr *hdr, void *inst)
{
    int i;
    struct GtosSeqTrack *t;

    seq_unlink(s);
    s->next = 0;
    s->vol = hdr->vol;
    s->cur_vol = (g_seq_state.vol * hdr->vol) >> 14;
    s->inst = (struct InstBank *)inst;
    s->step = 480000000 / (int)g_seq_state.rate;
    s->acc = s->step;
    s->tempo = hdr->tempo;
    for (i = 0; i < 16; i++) {
        struct GtosSeqTrack *cur = &s->trk[i];
        t = &s->trk[i];
        s->trk[i].ptr = (unsigned char *)hdr->tracks[i];
        READ_DELTA(t);
        cur->vol = 0x4000;
        cur->cur_vol = s->cur_vol;
        cur->pitch = 0;
        cur->pan = 0;
        cur->prog = 0;
        cur->sp = -1;
    }
}
