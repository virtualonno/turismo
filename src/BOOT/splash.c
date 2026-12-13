/* Boot splash screens: draws and crossfades the splash pages while gtos.exe loads. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "cd_load.h"
#include "player_pad.h"
#include "gt_crt.h"
#include "ordering_table.h"
#include "boot_internal.h"
#include "frame_loop.h"

static struct OtNode g_boot_splash_ot_node;

static int k_boot_splash_stage_sentinel[4] = {
    0,
    (int)draw_splash_page0,
    (int)draw_splash_page1,
    0,
};
int g_boot_splash_stage_idx = 0;
int g_boot_splash_frame_timer = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
RECT vram_clear_rect = { 0, 0, 640, 512 };
#endif

extern unsigned int k_boot_splash_main_gtzip[];
extern unsigned int k_boot_splash_sub_gtzip[];
extern KeyRepeat g_boot_key_repeat_default;
extern char g_boot_prim_buf_0[0x8000];
extern char g_boot_prim_buf_1[0x8000];
extern char g_boot_ot_buf[0x100];
int boot_frame_loop_run(FrameLoop *loop);
#if defined(VERSION_EU)
extern char k_boot_splash_eu_warning_gtzip[];
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
void show_region_screen(void);
#endif

int splash_fill_black(void)
{
    return add_fullscreen_fill(g_boot_splash_ot_node.cur, 0);
}

void draw_splash_page0(int xy, unsigned int rgb)
{
    draw_splash_tiles((unsigned int *)g_boot_splash_ot_node.cur, xy, 0x7fe80000, 10, rgb);
}

void draw_splash_page1(int xy, unsigned int rgb)
{
    draw_splash_tiles((unsigned int *)g_boot_splash_ot_node.cur, xy, 0x7ff40000, 13, rgb);
}

/* Draws one splash stage at level and the next at 0x80 - level, or black
   when there is no stage. */
void splash_crossfade(int (*stage)(int, int), int (*next)(int, int), int level)
{
    int next_level;
    int gray;
    int next_gray;

    next_level = 0x80 - level;
    if (stage != 0) {
        gray = level & 0xff;
        stage(0, gray | gray << 8 | gray << 0x10 | 0x3000000);
    }
    if (next != 0) {
        next_gray = next_level & 0xff;
        next(0, next_gray | next_gray << 8 | next_gray << 0x10 | 0x1000000);
    }
    if (stage == 0) {
        splash_fill_black();
    }
}

void splash_draw(void)
{
    int a = g_boot_splash_frame_timer;
    int alpha;
    int idx;

    if (a >= 30) {
        a = 0;
    } else {
        a = (a * 128) / 30;
    }
    alpha = 128 - a;
    idx = g_boot_splash_stage_idx;
    splash_crossfade(k_boot_splash_stage_sentinel[idx], k_boot_splash_stage_sentinel[idx + 1], alpha);
}

void splash_update(void)
{
    cd_load_poll();
    switch (++g_boot_splash_frame_timer) {
    case 30:
        g_boot_splash_stage_idx++;
        break;
    case 150:
        g_boot_splash_frame_timer = 0;
        break;
    }
}

int splash_is_done(void)
{
    if ((k_boot_splash_stage_sentinel + 1)[g_boot_splash_stage_idx] == 0 && g_boot_splash_frame_timer >= 34) {
        return 1;
    }
    return 0;
}

int splash_vsync(void)
{
    return VSync(0);
}

#if defined(VERSION_EU)
void show_region_screen(void)
{
    int i;

    disp_set_mode(37);
    VSync(0);
    disp_set_mask(0);
    load_gtzip_tim(-1, 0, (GtZip *)k_boot_splash_eu_warning_gtzip);
    load_gtzip_tim(-1, 0x01000000, (GtZip *)k_boot_splash_eu_warning_gtzip);
    VSync(0);
    disp_apply_envs();
    disp_set_mask(1);
    for (i = 0; i < 150; i++) {
        cd_load_poll();
        VSync(0);
    }
    for (i = 0; i < 3; i++) {
        cd_load_poll();
        ClearImage(&vram_clear_rect, 0, 0, 0);
        DrawSync(0);
        VSync(0);
    }
}
#elif defined(VERSION_US)
void show_region_screen(void)
{
    int unused[4]; /* kept: this unused local gives the routine its 16-byte stack frame */
}
#endif

void show_boot_splash(void)
{
    int ctx[10];

    g_boot_key_repeat_default.delay = 30;
    g_boot_key_repeat_default.repeat = 10;
    ot_init(g_boot_ot_buf, g_boot_ot_buf + 128, 32);
    prim_buf_init(g_boot_prim_buf_0, g_boot_prim_buf_1, 0x8000);
#if defined(VERSION_US)
    show_region_screen();
    disp_set_mode(6);
#elif defined(VERSION_EU)
    show_region_screen();
    disp_set_mode(38);
#else
    disp_set_mode(5);
#endif
    crt_memset(ctx, 0, 40);
    ctx[4] = (int)splash_draw;
    ctx[2] = (int)splash_update;
    ctx[3] = (int)splash_is_done;
    ctx[7] = (int)splash_vsync;
    disp_set_vsync(1);
    disp_set_bg_color(0, 0, 0, 0);
    g_boot_splash_ot_node.prio = 0;
    g_boot_splash_ot_node.len = 32;
    boot_ot_insert(&g_boot_splash_ot_node);
#if defined(VERSION_EU)
    VSync(0);
    disp_set_mask(0);
    VSync(2);
#endif
    load_gtzip_tim(0x01ff0280, 640, (GtZip *)k_boot_splash_sub_gtzip);
    load_gtzip_tim(0x01ff0340, 832, (GtZip *)k_boot_splash_main_gtzip);
    g_boot_splash_frame_timer = 0;
    g_boot_splash_stage_idx = 0;
    boot_frame_loop_run(ctx);
}

unsigned int *g_boot_prim_buf_cur;
