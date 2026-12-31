/* Ordering-table pool: the last tag of one of the two tables. */
#include "../gtos_internal.h"
#include "graphics/ordering_table.h"

u_long *ot_pool_tail(int idx)
{
    return g_ot_pool_state.ot[idx] + g_ot_pool_state.limit - 1;
}
