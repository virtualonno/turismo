/* Rebase track addresses in a SEQG bank. */
#include "gt_sound.h"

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
                /* byte-pointer cast matches IDO 7.1 unsigned pointer addition */
                *(unsigned char **)&b->entries[i].tracks[j] += delta;
            }
        }
    }
    return b;
}
