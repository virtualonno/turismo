/* The size of the C runtime heap's largest free block, 0 when no block is free. */
#include "system/heap.h"

unsigned int heap_max_free_block(void)
{
    HeapBlock *blk = g_crt_heap_end;
    unsigned int best = 16;

    while (blk != 0) {
        if ((blk->flag & 1) == 0 && best < blk->size) {
            best = blk->size;
        }
        blk = blk->next;
    }
    return best - 16;
}
