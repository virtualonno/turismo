#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "gtos_internal.h"
#include "gt_crt.h"
#include "frame_loop.h"
#include "ordering_table.h"

int fade_frame = 0;

static RECT g_gtos_screen_clear_rect = { 0, 0, 640, 480 };
RECT g_gtos_movie_disp_rects[4] = {
    { 0, 0, 320, 240 },
    { 0, 240, 320, 240 },
    { 480, 0, 320, 240 },
    { 480, 240, 320, 240 },
};
short g_gtos_movie_decode_vram_xy[4][2] = {
    { 0, 0 },
    { 0, 240 },
    { 320, 0 },
    { 320, 240 },
};
extern int g_gtos_fade_ot_ptr;
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void fade_draw(void)
{
    unsigned int *ot;

    ot = add_tpage_prim((unsigned int *)g_gtos_fade_ot_ptr, 0x40);
    draw_rect_poly(ot, (unsigned int *)&g_gtos_screen_clear_rect, 0x2101010);
}

void fade_count(void)
{
    fade_frame += 1;
}

extern int fade_frame;

int fade_done(void)
{
    return fade_frame >= 36;
}

int fade_vsync(void)
{
    return VSync(0);
}

extern struct OtNode g_gtos_fade_ot_node;
void ot_init_buffers(u_long *ot0, u_long *ot1, unsigned int limit);
int frame_loop_exec(FrameLoop *loop);

void fade_to_black(void)
{
    int loop[10];

    ot_init_buffers(g_gtos_ot_double_buf, g_gtos_ot_double_buf + 0x5000, 0x1400);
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
