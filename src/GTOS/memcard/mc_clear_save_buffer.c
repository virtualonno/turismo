#include "gt_crt.h"
#include "../gtos_internal.h"

void mc_clear_save_buffer(void)
{
    crt_memset((int)g_gtos_mc_save_area, 0, 0x1f000);
}
