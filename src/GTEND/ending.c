#include "credits.h"
#include "gtend_internal.h"
#include "player_pad.h"
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

/* Builds a POLY_FT4 textured quad from a screen and a texture rectangle and links it
   into an ordering table. */

/* GP0 raw-texture POLY_FT4 command byte (XORed with the caller's color word). */
#define GP0_POLY_FT4_RAW_CMD 0x2d000000

void add_textured_rect(void *ot, unsigned int xy, unsigned int wh, unsigned short uv0,
                       unsigned int duv, unsigned int tpage, unsigned int clut, unsigned int color)
{
    POLY_FT4 *p;
    int x0, w, u0, y0, du, h, tex_v;
    unsigned int ft4_cmd, col, dv, ot_next, link;
    unsigned short tp, cl;

    x0 = xy << 16;
    x0 >>= 16;
    w = wh << 16;
    w >>= 16;
    u0 = uv0 << 16;
    u0 >>= 16;
    ft4_cmd = GP0_POLY_FT4_RAW_CMD;
    y0 = xy >> 16;
    du = ((short *)&duv)[0];
    col = *(unsigned int *)&color;
    h = wh >> 16;
    tp = tpage;
    cl = clut;
    tex_v = uv0 >> 16;
    dv = ((unsigned short *)&duv)[1];

    p = (POLY_FT4 *)g_gtend_prim_buf_cur;
    g_gtend_prim_buf_cur = (unsigned int *)(p + 1);
    link = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");

    setlen(p, 9);
    *(unsigned int *)&p->r0 = col ^ ft4_cmd;
    p->clut = cl;
    p->tpage = tp;
    setXYWH(p, x0, y0, w, h);
    setUVWH(p, u0, tex_v, du, dv);
}

/* The ending's draw pass: the credit text, the ready movie frame as a quad that fades in
   and out with the roll, the credit rectangles; sets the done flag when the fade-out ends. */
#include "ot_layer.h"

extern OtLayer g_gtend_ending_ot_layer;
extern unsigned int g_gtend_movie_frame_count;
extern int g_gtend_ending_done;
extern int credits_fade;
void credits_draw_text(OtLayer *layer);
void credits_roll(OtLayer *layer);

void ending_draw(void)
{
    int frame;
    credits_draw_text(&g_gtend_ending_ot_layer);
    frame = ending_movie_ready_frame();
    if (frame >= 0) {
        int level = credits_remaining_scroll();
        unsigned int color;
        if (level < 64) {
            level *= 2;
            goto make_col;
        } else if (g_gtend_movie_frame_count < 16) {
            level = g_gtend_movie_frame_count * 8;
            if (credits_fade != 0) {
                level -= credits_fade;
                if (level < 0) {
                    level = 0;
                }
            }
            goto make_col;
        } else if (credits_fade != 0) {
            level = 128 - credits_fade;
            if (level < 0) {
                level = 0;
            }
        make_col:
            {
                unsigned int c = (unsigned char)level;
                color = c;
                color |= c << 8;
                color |= c << 16;
                color |= 0x01000000;
            }
        } else {
            color = 0x01808080;
        }
        {
            int tpage = (frame == 0) ? 0x0a : 0x1a;
            add_textured_rect(g_gtend_ending_ot_layer.ot, 0x00300020, 0x013e01fe, 0, 0x009f00ff, tpage | 0x320, 0, color);
        }
    }
    credits_roll(&g_gtend_ending_ot_layer);
#ifdef VERSION_EU
    if (credits_fade >= 250) {
#else
    if (credits_fade >= 300) {
#endif
        g_gtend_ending_done = 1;
    }
}

/* The ending's per-frame update: feeds the movie, reads the pad; START skips to the fade-out. */
void ending_update(void)
{
    ending_movie_update();
    pad_update();
    if ((((PadState *)ending_pad_read())->trig & 8) != 0) {
        credits_phase = CREDITS_FADE;
    }
}

/* The frame loop's finished test for the ending. */

int ending_is_done(void)
{
    return g_gtend_ending_done;
}

/* Waits one second: 60 vblanks, 50 in Europe. */

void wait_one_second(void)
{
    int frame;

    frame = 0;
    do {
        VSync(0);
        ++frame;
#if defined(VERSION_EU)
    } while ((unsigned char)(frame < 0x32) != 0);
#else
    } while ((unsigned char)(frame < 0x3c) != 0);
#endif
}

/* Waits for the next vblank; nothing calls it. */

static int ending_wait_vblank(int vblank_mode, int pass_first, int pass_second, int pass_third)
{
    return VSync(0);
}

/* Clears the 640x480 display to black over four vblanks. */

extern RECT k_gtend_clear_screen_rect;

void clear_screen(void)
{
    int frame;

    disp_put_draw_env(0);
    frame = 0;
    do {
        ClearImage(&k_gtend_clear_screen_rect, 0, 0, 0);
        VSync(0);
        ++frame;
    } while ((unsigned char)(frame < 4) != 0);
}

/* The ending: the credits roll over the ending movie in the frame loop until the
   fade-out ends, then the movie stops and its buffers are freed. */
#include "frame_loop.h"
#include "heap.h"
#include "gt_crt.h"

extern KeyRepeat g_gtend_pad_repeat_cfg;
extern char g_gtend_gpu_packet_pool[];
extern char g_gtend_ot_buffer[];
void credits_layout_build(void);
void credits_reset(void);
void ot_pool_init(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
void prim_buf_init(int buf0, int buf1, int size);
void disp_set_mode(int);
int cd_poll_disc_ready(void);
void cd_set_speed_mode(unsigned char mode);
void ending_movie_init(void);
void ending_movie_open(int movie);
void disp_set_vsync_mode(int);
int ot_layer_add(OtLayer *layer);
void disp_set_mask(int on);
void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b);
void ending_pad_reset(void);
void font_init_alias(int);
void movie_request_stop(void);
void movie_close(void);

void ending_run(void)
{
    FrameLoop loop;
    int i;

    credits_layout_build();
    credits_reset();
    g_gtend_pad_repeat_cfg.delay = 30;
    g_gtend_pad_repeat_cfg.repeat = 10;
    ot_pool_init((unsigned long *)g_gtend_ot_buffer, (unsigned long *)(g_gtend_ot_buffer + 0x80), 32);
    prim_buf_init((int)g_gtend_gpu_packet_pool, (int)(g_gtend_gpu_packet_pool + 0x4000), 0x4000);
#if defined(VERSION_EU)
    disp_set_mode(46);
#elif defined(VERSION_US)
    disp_set_mode(14);
#else
    disp_set_mode(13);
#endif
    while (cd_poll_disc_ready() != 0) {
    }
    cd_set_speed_mode(128);
    for (i = 0; i < 4; i++) {
        g_gtend_movie_ring_bufs[i] = heap_alloc(30240);
    }
    g_gtend_movie_rl_buf = heap_alloc(0x40000);
    g_gtend_movie_slice_buf = heap_alloc(0x14000);
    ending_movie_init();
    ending_movie_open(9);
    crt_memset(&loop, 0, sizeof(loop));
    loop.draw = ending_draw;
    loop.update = ending_update;
    loop.is_done = ending_is_done;
    disp_set_vsync_mode(4);
    g_gtend_ending_ot_layer.priority = 0;
    g_gtend_ending_ot_layer.ot_len = 32;
    ot_layer_add(&g_gtend_ending_ot_layer);
    VSync(0);
    disp_set_mask(0);
    clear_screen();
    disp_set_bg_color(0, 0, 0, 0);
    ending_pad_reset();
    font_init_alias(15);
    g_gtend_ending_done = 0;
    frame_loop_run(&loop);
    movie_request_stop();
    movie_close();
    heap_free(g_gtend_movie_slice_buf);
    heap_free(g_gtend_movie_rl_buf);
    for (i = 0; i < 4; i++) {
        heap_free(g_gtend_movie_ring_bufs[i]);
    }
    wait_one_second();
}

/* The frame loop: calls a FrameLoop's callbacks every second vblank; a root counter 2
   event shortly after vblank starts drawing the finished frame. */
#include <libapi.h>
#include "vsync_list.h"
#include "psx_hw.h"

#ifdef VERSION_EU
#define DRAW_TIMER_TARGET 0x4e20
#else
#define DRAW_TIMER_TARGET 0x1838
#endif

static int s_gtend_draw_timer_pending = 0;
int g_gtend_draw_timer_ticks = 0;
/* 4-byte zero word in .data after g_gtend_draw_timer_ticks across all three regional builds. */
static int s_gtend_draw_timer_pad = 0;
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
