#include "heap.h"


void heap_free(void *ptr)
{
    HeapBlock *blk = (HeapBlock *)ptr - 1;
    HeapBlock *p;

    blk->flag &= ~1;
    p = blk->prev;
    for (;;) {
        if (p == 0 || (p->flag & 1)) {
            break;
        }
        blk = p;
        p = p->prev;
    }
    while ((p = blk->next) != 0 && !(p->flag & 1)) {
        heap_merge_next(blk);
    }
}
