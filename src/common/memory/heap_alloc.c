#include "system/heap.h"


void *heap_alloc(unsigned int size)
{
    unsigned int aligned;
    HeapBlock *blk;
    HeapBlock *best;

    aligned = (size + 15) & ~15;
    blk = g_crt_heap_end;
    best = 0;
    while (blk != 0) {
        if (!(blk->flag & 1) && blk->size >= aligned) {
            if (best == 0 || blk->size < best->size) {
                best = blk;
            }
        }
        blk = blk->next;
    }
    if (best == 0) {
        return 0;
    }
    heap_split_block(best, aligned);
    best->flag |= 1;
    return best + 1;
}
