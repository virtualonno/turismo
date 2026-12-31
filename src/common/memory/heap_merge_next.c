#include "system/heap.h"

void heap_merge_next(HeapBlock *blk)
{
    HeapBlock *next = blk->next;
    HeapBlock *nn;

    if (next != 0) {
        nn = next->next;
        if (nn != 0) {
            nn->prev = blk;
        }
        blk->next = nn;
        blk->size += next->size + 16;
    }
}
