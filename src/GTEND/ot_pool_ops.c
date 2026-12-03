#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ot_layer.h"
#include "gtend_internal.h"

OtPool g_gtend_ot_pool_state;

void ot_pool_clear(int buf_index)
{
    OtLayer *p;

    ClearOTagR(g_gtend_ot_pool_state.ot_buf[buf_index], g_gtend_ot_pool_state.limit);
    p = g_gtend_ot_pool_state.head;
    while (p != 0) {
        p->ot = p->ot_buf[buf_index];
        p = p->next;
    }
}

int *ot_pool_tail(int buf_index)
{
    return (int *)(g_gtend_ot_pool_state.ot_buf[buf_index] + g_gtend_ot_pool_state.limit - 1);
}
