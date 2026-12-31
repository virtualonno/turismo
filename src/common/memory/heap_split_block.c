#include "system/heap.h"

void heap_split_block(HeapBlock *blk, unsigned int size)
{
    HeapBlock *next;
    HeapBlock *old_next;

    if (blk->size < size + 32) {
        return;
    }
    next = (HeapBlock *)((char *)blk + size + 16);
    *next = *blk;
    old_next = blk->next;
    blk->next = next;
    next->prev = blk;
    blk->size = size;
    next->size -= 16;
    next->size -= size;
    next->flag &= ~1;
    if (old_next != 0) {
        old_next->prev = next;
    }
}
