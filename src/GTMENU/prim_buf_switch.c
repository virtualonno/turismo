#include "gtmenu_internal.h"

extern int g_gtmenu_pkt_end;
extern int g_gtmenu_pkt_pool_idx;

void prim_buf_switch(int pool_index)
{
    int pool_base;
    int v2;

    pool_base = ((int *)&g_gtmenu_pkt_pool_bases)[pool_index];
    v2 = g_gtmenu_pkt_pool_size;
    g_gtmenu_pkt_pool_idx = pool_index;
    g_gtmenu_pkt_ptr = pool_base;
    g_gtmenu_pkt_end = pool_base + v2;
}
