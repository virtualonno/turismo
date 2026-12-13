#include "heap.h"
#include "ot_pool.h"
#include "gtmenu_internal.h"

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

void init_menu_ot_pools(int ot_len, int prim_buf_size)
{
    /* The three layer nodes precede the OT and primitive buffer configs. */
    struct OtPoolAllocCfg *ot = &g_gtmenu_ot_pool_cfg;
    struct OtPoolAllocCfg *prim = ot + 1;
    struct OtNode *node;

    g_gtmenu_ot_pool_cfg.count = ot_len;
    alloc_primary_ot_buffers();
    gtmenu_ot_init(g_gtmenu_ot_pool_cfg.a, g_gtmenu_ot_pool_cfg.b, g_gtmenu_ot_pool_cfg.count);
    prim->count = prim_buf_size;
    alloc_secondary_ot_buffers();
    prim_buf_init(prim->a, prim->b, prim->count);

    node = (struct OtNode *)ot - 3;
    node->len = 1;
    node->prio = 0;
    gtmenu_ot_insert(node);
    node = (struct OtNode *)ot - 2;
    node->len = 1024;
    node->prio = 1;
    gtmenu_ot_insert(node);
    node = (struct OtNode *)ot - 1;
    node->len = 128;
    node->prio = 2;
    gtmenu_ot_insert(node);
}

extern char g_gtmenu_ot_layer2_node[];
extern char g_gtmenu_ot_layer1_node[];
extern char g_gtmenu_ot_layer0_node[];
extern void *g_gtmenu_ot_pool_bufs[];

static void free_menu_ot_pools(void)
{
    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer2_node);
    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer1_node);
    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer0_node);
    heap_free(g_gtmenu_ot_pool_bufs[4]);
    heap_free(g_gtmenu_ot_pool_bufs[3]);
    heap_free(g_gtmenu_ot_pool_bufs[1]);
    heap_free(g_gtmenu_ot_pool_bufs[0]);
}
