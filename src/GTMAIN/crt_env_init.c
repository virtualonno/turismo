#include "gt_crt.h"
#include "gtmain_internal.h"

extern int g_gtmain_crt_atexit_initialized;

void crt_env_init(void)
{
    *(char *)&g_system_dat_buf = 0;
    g_gtmain_crt_atexit_initialized = 1;
}

void crt_init_hook_noop(void)
{
}
