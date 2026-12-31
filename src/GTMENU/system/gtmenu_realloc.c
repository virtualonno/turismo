#include "system/heap.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"

void *gtmenu_realloc(void *ptr, unsigned int size)
{
    HeapBlock *blk;
    unsigned int old_size;
    unsigned int aligned;
    HeapBlock *next;

    if (ptr == 0)
        return heap_alloc(size);

    aligned = size + 15;
    aligned &= ~15U;
    blk = (HeapBlock *)ptr - 1;
    old_size = blk->size;
    if (old_size != aligned) {
        if (aligned >= old_size) {
            next = blk->next;
            if (next == 0 || (next->flag & 1) || old_size + next->size + sizeof(*blk) < aligned) {
                ptr = heap_alloc(aligned);
                if (ptr == 0)
                    return 0;
                crt_memcpy(ptr, blk + 1, old_size);
                return ptr;
            }
            heap_merge_next(blk);
        }
        heap_split_block(blk, aligned);
    }
    return ptr;
}
