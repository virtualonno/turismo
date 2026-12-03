#include "gt_crt.h"
#include "gtos_internal.h"
#include "frame_loop.h"
#include "ordering_table.h"
#include <sys/types.h>

extern struct OtNode g_gtos_fade_ot_node;
void ot_init_and_clear(u_long *ot0, u_long *ot1, unsigned int limit);
int frame_loop_exec(FrameLoop *loop);

void fade_to_black(void)
{
    int loop[10];

    ot_init_and_clear(g_gtos_ot_double_buf, g_gtos_ot_double_buf + 0x5000, 0x1400);
    prim_buf_init(g_gtos_gpu_pkt_pool0, g_gtos_gpu_pkt_pool1, 0x10000);
#ifdef VERSION_US
    disp_init_mode(6);
#elif defined(VERSION_EU)
    disp_init_mode(6 | 0x20);
#else
    disp_init_mode(5);
#endif
    disp_set_vsync(1);
    disp_set_bg_color(0, 0, 0, 0);
    crt_memset(loop, 0, sizeof(loop));
    loop[4] = (int)fade_draw;
    loop[2] = (int)fade_count;
    loop[3] = (int)fade_done;
    loop[7] = (int)fade_vsync;
    g_gtos_fade_ot_node.prio = 0;
    g_gtos_fade_ot_node.len = 0x20;
    ot_pool_insert(&g_gtos_fade_ot_node);
    frame_loop_exec(loop);
}
