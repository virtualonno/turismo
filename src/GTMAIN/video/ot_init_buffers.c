/* Ordering tables: gives the OT pool its two tables and clears both. */
#include "../gtmain_internal.h"
#include "graphics/ordering_table.h"


void ot_init_buffers(unsigned long *ot0, unsigned long *ot1, unsigned int limit)
{
    ot_pool_init(ot0, ot1, limit);
    clear_ots(CLEAR_OT_BOTH);
}

