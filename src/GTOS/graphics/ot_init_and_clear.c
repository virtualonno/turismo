/* Ordering tables: gives the pool its two tables and clears both. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"
#include "../gtos_internal.h"
#include "graphics/ordering_table.h"


void ot_init_buffers(u_long *ot0, u_long *ot1, unsigned int limit)
{
    ot_pool_init(ot0, ot1, limit);
    disp_clear_ot(DISP_BOTH);
}
