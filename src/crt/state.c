#include "gt_crt.h"
#include "heap.h"

/* Menu programs supply their buffer size separately. */
#if defined(PROGRAM_GTOS) || defined(PROGRAM_GTEND)
const int _crt_buf_size = 0x4000;
#endif

void *g_crt_stack_top = 0;
unsigned int g_crt_heap_cur = 0;
HeapBlock *g_crt_heap_end = 0;
int errno = 0;
