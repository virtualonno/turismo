#include "ot_pool.h"
#include "gtmenu_internal.h"

void gtmenu_ot_init(u_long *ot0, u_long *ot1, unsigned int limit)
{
    gtmenu_ot_set_buffers(ot0, ot1, limit);
    disp_reset_ot(DISP_OT_BOTH);
}
