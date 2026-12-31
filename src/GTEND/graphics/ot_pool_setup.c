/* Reset the ordering-table pool: no layers, the two frame buffers' tables, and
   room for `limit` entries. */

#include "../ot_layer.h"
#include "../gtend_internal.h"

GtendOtPool g_gtend_ot_pool_state;

void ot_pool_setup(unsigned long *ot0, unsigned long *ot1, unsigned int limit)
{
    g_gtend_ot_pool_state.head = 0;
    g_gtend_ot_pool_state.ot_buf[0] = ot0;
    g_gtend_ot_pool_state.ot_buf[1] = ot1;
    g_gtend_ot_pool_state.used = 0;
    g_gtend_ot_pool_state.limit = limit;
}
