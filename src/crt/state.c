#include "gt_config.h"
#include "gt_crt.h"
#include "system/heap.h"

/* Menu programs supply their buffer size separately. */
#if GT_CRT_OWNS_BUF_SIZE
const int _crt_buf_size = 0x4000;
#endif

void *g_crt_stack_top = 0;
unsigned int g_crt_heap_cur = 0;
HeapBlock *g_crt_heap_end = 0;
int errno = 0;
