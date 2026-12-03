#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ot_layer.h"
#include "gtend_internal.h"
#include "disp_state.h"

extern OtPool g_gtend_ot_pool_state;

void ot_pool_clear(int idx)
{
    OtLayer *p;

    ClearOTagR(g_gtend_ot_pool_state.ot_buf[idx], g_gtend_ot_pool_state.limit);
    p = g_gtend_ot_pool_state.head;
    while (p != 0) {
        p->ot = p->ot_buf[idx];
        p = p->next;
    }
}

u_long *ot_pool_tail(int idx)
{
    return (u_long *)(g_gtend_ot_pool_state.ot_buf[idx] + g_gtend_ot_pool_state.limit - 1);
}

/* Puts the front (back 0) or back buffer's display environment. */

extern DispState g_gtend_disp;

void disp_put_disp_env(int use_back)
{
    DispState *ds = &g_gtend_disp;
    int idx = (use_back == 0) ? ds->front : ds->back;

    PutDispEnv(&ds->disp[idx]);
}

/* GPU packet buffers: start filling buffer idx, from its base up to base + size. */

extern int g_gtend_gpu_pkt_limit;
extern int g_gtend_gpu_pkt_buf_idx;

void prim_buf_select(int idx)
{
    int base;
    int size;

    base = g_gtend_gpu_pkt_bufs_buf[idx];
    size = g_gtend_gpu_pkt_buf_size;
    g_gtend_gpu_pkt_buf_idx = idx;
    g_gtend_prim_buf_cur = base;
    g_gtend_gpu_pkt_limit = base + size;
}
