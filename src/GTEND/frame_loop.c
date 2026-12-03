/* The frame loop: calls a FrameLoop's callbacks every second vblank; a root counter 2
   event shortly after vblank starts drawing the finished frame. */
#include <sys/types.h>
#include <libapi.h>
#include "frame_loop.h"
#include "vsync_list.h"
#include "psx_hw.h"
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "gtend_internal.h"

#ifdef VERSION_EU
#define DRAW_TIMER_TARGET 0x4e20
#else
#define DRAW_TIMER_TARGET 0x1838
#endif

static int s_gtend_draw_timer_pending = 0;
extern int g_gtend_draw_timer_ticks;
extern int g_gtend_draw_timer_event;
extern int g_gtend_frame_loop_vsync_total;
extern FrameLoop *g_gtend_active_frame_loop;
extern int g_gtend_frame_vblank_count;
void vsync_list_add(CbNode *node);
void vsync_list_remove(CbNode *node);

static void frame_loop_draw_sync_noop(void)
{
}

int draw_timer_handler(void)
{
    g_gtend_draw_timer_ticks += 1;
    disp_draw_ot(1);
    StopRCnt(RCntCNT2);
    SetRCnt(RCntCNT2, DRAW_TIMER_TARGET, RCntMdNOINTR);
    return 0;
}

int draw_timer_start(void)
{
    SetRCnt(RCntCNT2, DRAW_TIMER_TARGET, RCntMdINTR);
    ResetRCnt(RCntCNT2);
    return StartRCnt(RCntCNT2);
}

static void frame_loop_vsync_handler(void)
{
    g_gtend_frame_vblank_count++;
    g_gtend_frame_loop_vsync_total++;
    if (s_gtend_draw_timer_pending != 0) {
        s_gtend_draw_timer_pending--;
        draw_timer_start();
    }
}

int frame_loop_run(FrameLoop *loop)
{
    int vblank_ptr;
    int vsync_node[4];
    int timer_event;
    int draw_timer_pending_ptr;
    int gpu_status;
    int vblank_interval;
    void (*update)(void);
    int done;
    int (*is_done)(void);
    void (*draw)();

    vblank_ptr = (int)(char *)&g_gtend_frame_vblank_count;
    g_gtend_active_frame_loop = loop;
    g_gtend_frame_loop_vsync_total = 0;
    *(int *)vblank_ptr = 0;
    vsync_node[2] = (int)frame_loop_vsync_handler;
    vsync_node[3] = 0;
    vsync_list_add((CbNode *)vsync_node);
    VSync(0);
    disp_reset_envs();
    DrawSyncCallback((int)frame_loop_draw_sync_noop);
    SetRCnt(RCntCNT2, DRAW_TIMER_TARGET, RCntMdNOINTR);
    ResetRCnt(RCntCNT2);
    StopRCnt(RCntCNT2);
    draw_timer_pending_ptr = (int)(char *)&s_gtend_draw_timer_pending;
    *(int *)draw_timer_pending_ptr = 0;
    timer_event = event_open_enable(RCntCNT2, EvSpINT, RCntMdINTR, (int)draw_timer_handler);
    gpu_status = *(volatile int *)GPU_STATUS_ADDR;
    g_gtend_draw_timer_event = timer_event;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (gpu_status >= 0) {
        do {
        } while ((*(volatile int *)GPU_STATUS_ADDR & GPUSTAT_INTERLACE_FIELD) == 0);
    }
    do {
    } while ((*(volatile int *)GPU_STATUS_ADDR & GPUSTAT_INTERLACE_FIELD) != 0);
#else
    if (gpu_status < 0) {
        do {
        } while ((*(volatile int *)GPU_STATUS_ADDR & GPUSTAT_INTERLACE_FIELD) != 0);
    }
    do {
    } while ((*(volatile int *)GPU_STATUS_ADDR & GPUSTAT_INTERLACE_FIELD) == 0);
#endif
    *(volatile int *)vblank_ptr = 0;
    vblank_interval = 2;
    for (;;) {
        disp_begin_frame(0);
        update = loop->update;
        if (update != 0) {
            update();
        }
        is_done = loop->is_done;
        if (is_done != 0) {
            done = is_done();
            if (done != 0) {
                break;
            }
        }
        draw = loop->draw;
        if (draw != 0) {
            draw(0);
        }
        disp_swap_buffers(0);
        *(int *)draw_timer_pending_ptr = vblank_interval;
        do {
        } while ((unsigned char)(*(volatile int *)vblank_ptr < 2) != 0);
        *(int *)vblank_ptr = 0;
    }
    DrawSync(0);
    vsync_list_remove((CbNode *)vsync_node);
    StopRCnt(RCntCNT2);
    event_disable_close(g_gtend_draw_timer_event);
    DrawSyncCallback(0);
    return done;
}
