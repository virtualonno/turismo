#include "heap.h"

struct OtPoolAllocCfg {
    int count;
    void *a;
    void *b;
};
extern struct OtPoolAllocCfg g_gtmenu_ot_pool_cfg;

void alloc_primary_ot_buffers(void)
{
    g_gtmenu_ot_pool_cfg.a = heap_alloc(g_gtmenu_ot_pool_cfg.count * 4);
    g_gtmenu_ot_pool_cfg.b = heap_alloc(g_gtmenu_ot_pool_cfg.count * 4);
}

extern struct OtPoolAllocCfg g_gtmenu_pkt_pool_cfg;

void alloc_secondary_ot_buffers(void)
{
    g_gtmenu_pkt_pool_cfg.a = heap_alloc(g_gtmenu_pkt_pool_cfg.count * 4);
    g_gtmenu_pkt_pool_cfg.b = heap_alloc(g_gtmenu_pkt_pool_cfg.count * 4);
}
