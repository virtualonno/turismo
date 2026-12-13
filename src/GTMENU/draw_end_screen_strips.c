#include "gtmenu_internal.h"
#include "ot_pool.h"
#include "display_loop.h"
#include "gt_crt.h"

/* Upload a TIM to the given CLUT and pixel positions in VRAM. */

void upload_tim_default(int clut_xy, int pixel_xy, int *tim)
{
    upload_tim_image(tim, clut_xy, -1, pixel_xy, -1, 1);
}

void draw_end_screen_strips(unsigned int *ot, int xy, unsigned int uv, int tpage)
{
    int x;
    unsigned int rgb;
    int y;

    x = (int)((unsigned int)xy << 16) >> 16;
    rgb = 0x808080;
    y = xy >> 0x10;
    emit_sprt_prim(ot, xy, uv, 0xf00100, rgb);
    emit_tpage_prim(ot, tpage | 0x2c0);
    emit_sprt_prim(ot, ((x + 256) & 0xffff) | ((unsigned int)y << 16), uv, 0xf00040, rgb);
    emit_tpage_prim(ot, (tpage + 2) | 0x2c0);
}

static struct OtNode end_screen_ot;

void end_screen_draw(int ot)
{
    draw_end_screen_strips(end_screen_ot.cur, 0, 0x3fe80000, 0xa);
}

int g_gtmenu_end_screen_ticks = 0;

void end_screen_tick(void)
{
    g_gtmenu_end_screen_ticks += 1;
}

int end_screen_is_done(void)
{
    return (unsigned char)(g_gtmenu_end_screen_ticks < 0x1f4) ^ 1;
}

#ifdef VERSION_EU
void disp_set_vsync_mode(int);
#endif

static void run_end_screen(char *work_mem)
{
    LoopHooks hooks;
    char *p;

    g_gtmenu_end_screen_ticks = 0;
    model_lod_square_dists(128);
    p = work_mem + 2064;
    cd_load_file_retry("endscrn.tim", p, 0, 0);
    upload_tim_default(0x00ff0280, 640, p);
#ifdef VERSION_EU
    disp_set_video_mode(33);
#else
    disp_set_video_mode(1);
#endif
    disp_reset_and_apply();
    gtmenu_ot_init((u_long *)work_mem, &((u_long *)work_mem)[2], 2);
    prim_buf_init(work_mem + 16, work_mem + 1040, 1024);
    disp_begin_frame(0);
    crt_memset(&hooks, 0, sizeof(hooks));
    hooks.draw = end_screen_draw;
    hooks.update = end_screen_tick;
    hooks.is_done = end_screen_is_done;
#ifdef VERSION_EU
    disp_set_vsync_mode(1);
#else
    disp_set_vsync_mode(1);
#endif
    disp_set_clear_color(1, 0, 0, 0);
    end_screen_ot.prio = 0;
    end_screen_ot.len = 2;
    gtmenu_ot_insert(&end_screen_ot);
    disp_set_mask(0);
    run_display_loop(&hooks);
}

/* Return through _crt_return with the $sp, $ra and $s0 the player state carries
   in place of those the startup saved. */

extern unsigned int g_boot_saved_sp;
extern unsigned int g_boot_saved_ra;
extern unsigned int g_boot_saved_regs[];
int _crt_return();

void handoff_state_and_reboot(char *state)
{
    unsigned int *boot = (unsigned int *)state;
    unsigned int sp;
    unsigned int ra;

    sp = boot[5];
    ra = boot[6];
    g_boot_saved_sp = sp;
    g_boot_saved_ra = ra;
    crt_memcpy(g_boot_saved_regs, &boot[7], 4);
    _crt_return(0);
}
