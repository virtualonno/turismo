#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../ot_pool.h"

void gtmenu_ot_reset(int idx)
{
    struct OtNode *cur;

    ClearOTagR(g_gtmenu_ot_pool.ot[idx], g_gtmenu_ot_pool.limit);
    for (cur = g_gtmenu_ot_pool.head; cur != 0; cur = cur->next) {
        cur->cur = cur->ot[idx];
    }
}

void gtmenu_ot_set_buffers(u_long *ot0, u_long *ot1, unsigned int limit)
{
    g_gtmenu_ot_pool.head = 0;
    g_gtmenu_ot_pool.ot[0] = ot0;
    g_gtmenu_ot_pool.ot[1] = ot1;
    g_gtmenu_ot_pool.used = 0;
    g_gtmenu_ot_pool.limit = limit;
}

void gtmenu_ot_assign_slices(void)
{
    u_long *ot0 = g_gtmenu_ot_pool.ot[0];
    struct OtNode *cur = g_gtmenu_ot_pool.head;
    u_long *ot1 = g_gtmenu_ot_pool.ot[1];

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
