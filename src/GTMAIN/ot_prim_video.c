#include "ordering_table.h"
#include "video.h"
#include "gtmain_internal.h"

extern struct OtPool g_ot_pool_state;

void ot_pool_rebuild(void)
{
    u_long *ot0 = g_ot_pool_state.ot[0];
    struct OtNode *cur = g_ot_pool_state.head;
    u_long *ot1 = g_ot_pool_state.ot[1];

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

void prim_buf_select_video(int use_back_buf)
{
    DispState *v = &g_gtmain_disp_state;

    prim_buf_select(use_back_buf == 0 ? v->front : v->back);
}
