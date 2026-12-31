#include "gt_crt.h"
#include "system/heap.h"

const int _crt_buf_size = 0x4000;

void *g_crt_stack_top = 0;
int errno = 0;
unsigned int g_crt_heap_cur = 0;
HeapBlock *g_crt_heap_end = 0;
