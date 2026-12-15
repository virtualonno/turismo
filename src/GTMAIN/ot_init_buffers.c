/* Ordering tables: gives the OT pool its two tables and clears both. */
#include "gtmain_internal.h"

void ot_pool_init(unsigned long *ot_buf0, unsigned long *ot_buf1, unsigned int limit);

void ot_init_buffers(unsigned long *ot0, unsigned long *ot1, unsigned int limit)
{
    ot_pool_init(ot0, ot1, limit);
    clear_ots(CLEAR_OT_BOTH);
}

