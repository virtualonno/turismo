/* Mini-CRT runtime stack and allocator state. */
#include "system/heap.h"

void *g_crt_stack_top = 0;
unsigned int g_crt_heap_cur = 0;
HeapBlock *g_crt_heap_end = 0;
int errno = 0;

unsigned long long k_gtmain_crt_pow10_u64_table[] = {
    1000000000000000000ULL,
    100000000000000000ULL,
    10000000000000000ULL,
    1000000000000000ULL,
    100000000000000ULL,
    10000000000000ULL,
    1000000000000ULL,
    100000000000ULL,
    10000000000ULL,
    1000000000ULL,
    100000000ULL,
    10000000ULL,
    1000000ULL,
    100000ULL,
    10000ULL,
    1000ULL,
    100ULL,
    10ULL,
    1ULL,
};

unsigned int g_crt_heap_buf = 0x10000;
int g_gtmain_crt_atexit_initialized = 0;
