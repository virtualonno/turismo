/* Ordering tables: the last tag of table IDX, where drawing starts. */
#include "../gtmain_internal.h"
#include <sys/types.h>
#include "graphics/ordering_table.h"
#include "graphics/graphics_decls.h"

u_long *gtmain_ot_last_tag(int idx)
{
    return g_ot_pool_state.ot[idx] + g_ot_pool_state.limit - 1;
}
