#include "sequence.h"
#include "sequence_bank.h"

void seq_stop(struct GtosSequence *s)
{
    int i;
    struct GtosSeqSlot *p;
    seq_unlink(s);
    for (i = 0, p = g_gtos_sequencer.slots; i < 25; i++, p++) {
        if (p->seq == s) {
            p->seq = 0;
        }
    }
}

void seq_unlink(struct GtosSequence *p)
{
    struct GtosSequence *prev = 0;
    struct GtosSequence *q = g_gtos_sequencer.head;
    while (q) {
        if (q == p) {
            if (prev) {
                prev->next = q->next;
            } else {
                g_gtos_sequencer.head = q->next;
            }
            return;
        }
        prev = q;
        q = q->next;
    }
}

#define READ_DELTA(tr) do { int b = *(tr)->ptr++; (tr)->delta = b; if (b & 0x80) { (tr)->delta &= 0x7f; do { b = *(tr)->ptr; (tr)->delta = (b & 0x7f) + ((tr)->delta << 7); (tr)->ptr++; } while (b & 0x80); } } while (0)

void seq_init(struct GtosSequence *s, struct SeqHdr *hdr, struct InstBank *inst)
{
    int i;
    struct GtosSeqTrack *t;

    seq_unlink(s);
    s->next = 0;
    s->vol = hdr->vol;
    s->cur_vol = (g_gtos_sequencer.vol * hdr->vol) >> 14;
    s->inst = inst;
    s->step = 480000000 / (int)g_gtos_sequencer.rate;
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

/* Maintain the active sequence list and its scaled track volumes. */

static void seq_link(struct GtosSequence *s)
{
    s->next = g_gtos_sequencer.head;
    g_gtos_sequencer.head = s;
}

void seq_update_volume(struct GtosSequence *s)
{
    int i;
    int v;
    struct GtosSeqTrack *t;

    v = (g_gtos_sequencer.vol * s->vol) >> 14;
    s->cur_vol = v;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * v) >> 14;
    }
}

void seq_start(struct GtosSequence *s)
{
    seq_unlink(s);
    seq_update_volume(s);
    seq_link(s);
}

/* Track pointers are absolute addresses for the bank at its old base. */

struct SeqBank *seq_bank_relocate(struct SeqBank *b)
{
    unsigned int delta;
    unsigned int i;
    int j;

    if (b->magic != SEQ_BANK_MAGIC) {
        return 0;
    }
    delta = (unsigned int)b - b->base;
    b->base = (unsigned int)b;
    for (i = 0; i < b->count; i++) {
        for (j = 0; j < 16; j++) {
            if (b->entries[i].tracks[j] != 0) {
                *(unsigned char **)&b->entries[i].tracks[j] += delta;
            }
        }
    }
    return b;
}
