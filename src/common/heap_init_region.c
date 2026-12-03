#include "heap.h"
#include "gt_crt.h"

/* Starts the C runtime heap: the region at base, cleared, becomes one free block. */


void heap_init_region(HeapBlock *base, unsigned int size)
{
    g_crt_heap_end = base;
    g_crt_heap_cur = size;
    if (size < 16) {
        size = 0;
    } else {
        size -= 16;
    }
    crt_memset(g_crt_heap_end, 0, g_crt_heap_cur);
    g_crt_heap_end->prev = 0;
    g_crt_heap_end->next = 0;
    g_crt_heap_end->size = size;
    g_crt_heap_end->flag &= ~1;
}

extern char end[];
extern unsigned int g_boot_saved_sp;
extern unsigned int g_crt_heap_buf;

void heap_init(void)
{
    unsigned int start;
    unsigned int top;
    int size;

    start = (((unsigned int)(end + 15)) & ~15) | 0x80000000;
    top = ((g_boot_saved_sp - g_crt_heap_buf) & ~15) | 0x80000000;
    size = top - start;
    if (size < 0) {
        size = 0;
    }
    heap_init_region((void *)start, size);
}
