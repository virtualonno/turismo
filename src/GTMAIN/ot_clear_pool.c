#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ordering_table.h"
#include "gtmain_internal.h"

extern struct OtPool g_gtmain_ot_pool_state;

void ot_clear_pool(int pool_idx)
{
    struct OtNode *p;
    ClearOTagR(g_gtmain_ot_pool_state.ot[pool_idx], g_gtmain_ot_pool_state.limit);
    p = g_gtmain_ot_pool_state.head;
    while (p != 0) {
        p->cur = p->ot[pool_idx];
        p = p->next;
    }
}
