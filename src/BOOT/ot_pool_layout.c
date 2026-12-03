#include "boot_internal.h"

#include "ordering_table.h"

extern struct OtPool g_boot_ot_pool_state;

void ot_pool_layout(void)
{
    u_long *ot0 = g_boot_ot_pool_state.ot[0];
    struct OtNode *cur = g_boot_ot_pool_state.head;
    u_long *ot1 = g_boot_ot_pool_state.ot[1];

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
