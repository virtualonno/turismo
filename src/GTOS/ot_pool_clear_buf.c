#include "ordering_table.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"

struct OtPool g_gtos_ot_pool_state;

void ot_pool_clear_buf(int buf_index)
{
    struct OtNode *p;

    ClearOTagR(g_gtos_ot_pool_state.ot[buf_index], g_gtos_ot_pool_state.limit);
    p = g_gtos_ot_pool_state.head;
    while (p != 0) {
        p->cur = p->ot[buf_index];
        p = p->next;
    }
}

