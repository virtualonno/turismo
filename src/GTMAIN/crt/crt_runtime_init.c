#include "system/heap.h"
#include "gt_crt.h"
#include "../gtmain_internal.h"

void crt_runtime_init(void)
{
    heap_init();
    crt_env_init();
    crt_init_hook_noop();
}
