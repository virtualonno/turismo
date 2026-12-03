#include "ordering_table.h"
#include "gtmain_internal.h"

extern struct OtPool g_gtmain_ot_pool_state;

void ot_pool_rebuild(void)
{
    u_long *ot0 = g_gtmain_ot_pool_state.ot[0];
    struct OtNode *cur = g_gtmain_ot_pool_state.head;
    u_long *ot1 = g_gtmain_ot_pool_state.ot[1];

    while (cur != 0) {
        int len = cur->len;
        cur->cur = ot0;
        cur->ot[0] = ot0;
        cur->ot[1] = ot1;
        ot0 += len;
        ot1 += cur->len;
        cur = cur->next;
    }
}
