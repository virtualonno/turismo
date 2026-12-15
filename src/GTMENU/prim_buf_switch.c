#include "gtmenu_internal.h"

extern int g_gtmenu_pkt_end;
extern int g_gtmenu_pkt_pool_idx;

void prim_buf_switch(int pool_index)
{
    int pool_base;
    int pool_size;

    pool_base = ((int *)&g_gpu_pkt_bases)[pool_index];
    pool_size = g_gpu_pkt_pool_size;
    g_gtmenu_pkt_pool_idx = pool_index;
    g_gpu_pkt_ptr = pool_base;
    g_gtmenu_pkt_end = pool_base + pool_size;
}
