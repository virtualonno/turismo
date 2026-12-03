/* Ordering tables: the last tag of table IDX, where drawing starts. */
#include <sys/types.h>
#include "ordering_table.h"

extern struct OtPool g_ot_pool_state;

u_long *gtmain_ot_last_tag(int idx)
{
    return g_ot_pool_state.ot[idx] + g_ot_pool_state.limit - 1;
}
