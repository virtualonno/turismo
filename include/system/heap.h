#ifndef HEAP_H
#define HEAP_H

/* A block of the C runtime heap: this header, on a list in address order,
   followed by size bytes of storage. Bit 0 of flag marks the block in use.
   Field layout matches the allocator diagnostic print format:
   "HeapBlock %08X: prev = %08X, next = %08X, size = %08X, flag = %08X\n". */
typedef struct HeapBlock {
    struct HeapBlock *prev;
    struct HeapBlock *next;
    unsigned int size;
    unsigned int flag;
} HeapBlock;

extern HeapBlock *g_crt_heap_end;
extern unsigned int g_crt_heap_cur;
extern unsigned int g_crt_heap_buf;
extern char end[];
extern unsigned int g_boot_saved_sp;

void heap_init(void);
void heap_init_region(HeapBlock *base, unsigned int size);
void *heap_alloc(unsigned int size);
void heap_free(void *ptr);
void heap_split_block(HeapBlock *blk, unsigned int size);
void heap_merge_next(HeapBlock *blk);
unsigned int heap_max_free_block(void);

#endif
