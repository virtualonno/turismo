#include "gt_crt.h"
#include "gtmain_internal.h"


void clear_smoke_particles(void)
{
    crt_memset((int)g_gtmain_flare_alloc_bitmap, 0, 0x10);
}
