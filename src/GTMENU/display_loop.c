#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include "disp_state.h"
#include "display_loop.h"
#include "vsync_node.h"
#include "gtmenu_internal.h"

extern int g_gtmenu_disp_vsync_mode;

void disp_set_vsync_mode(int mode)
{
    g_gtmenu_disp_vsync_mode = mode;
}

/* Display: set both draw environments' background clear and its colour. */


extern DispState g_disp_state;

void disp_set_clear_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *disp = &g_disp_state;
    int i;

    for (i = 0; i < 2; i++) {
        disp->draw[i].isbg = isbg;
        disp->draw[i].r0 = r;
        disp->draw[i].g0 = g;
        disp->draw[i].b0 = b;
    }
}

void loop_default_vsync_hook(void)
{
}

int loop_vsync_trampoline(void)
{
    int ticks;
    int v2;

    ticks = g_gtmenu_loop_frame_ticks;
    v2 = g_gtmenu_loop_vsync_hook;
    g_gtmenu_loop_frame_ticks = ticks + 1;
    g_gtmenu_loop_vblank_count += 1;
    return ((int (*)())v2)();
}

/* The menu's frame loop: calls a LoopHooks table's routines around each
   frame's draw and flip until its is_done hook returns nonzero. */

extern LoopHooks *g_gtmenu_loop_hooks_ptr;

#ifdef VERSION_WEST
void loop_default_vsync_hook(void);
#endif

int run_display_loop(LoopHooks *hooks)
{
    volatile int *ticks;
    void (*vsync_hook)(void);
    DispState *disp;
    struct VSyncNode node;
    int ret;

    ticks = (volatile int *)&g_gtmenu_loop_frame_ticks;
    vsync_hook = hooks->vblank;
    disp = &g_disp_state;
    g_gtmenu_loop_hooks_ptr = hooks;
    g_gtmenu_loop_vblank_count = 0;
    if (vsync_hook == 0) {
#ifdef VERSION_WEST
        vsync_hook = loop_default_vsync_hook;
#else
        vsync_hook = loop_default_vsync_hook;
#endif
    }
    g_gtmenu_loop_vsync_hook = (int)vsync_hook;
    *ticks = 0;
    node.fn = (void (*)(void))loop_vsync_trampoline;
    node.prio = 0;
    vsync_cb_register(&node);
    VSync(0);
    disp_reset_and_apply();
    for (;;) {
        if (hooks->frame_start != 0) {
            hooks->frame_start();
        }
        if (hooks->no_ot == 0) {
            disp_begin_frame(0);
        }
        if (hooks->update != 0) {
            hooks->update();
        }
        if (hooks->is_done != 0) {
            ret = hooks->is_done();
            if (ret != 0) {
                break;
            }
        }
        if (hooks->draw != 0) {
            hooks->draw(0);
        }
        if (hooks->reset_gpu == 0) {
            DrawSync(0);
        }
        if (hooks->draw_end != 0) {
            hooks->draw_end();
        }
        do {
        } while (*ticks < disp->vsync);
        if (hooks->wait_vblank != 0) {
            *ticks = 0;
            while (*ticks == 0) {
                if (hooks->idle != 0) {
                    hooks->idle();
                }
            }
        }
        *ticks = 0;
        if (hooks->reset_gpu != 0) {
            ResetGraph(1);
        }
        if (hooks->pre_flip != 0) {
            hooks->pre_flip();
        }
        disp_swap_buffers(0);
        if (hooks->post_flip != 0) {
            hooks->post_flip();
        }
        if (hooks->no_ot == 0) {
            disp_draw_ot(1);
        }
    }
    DrawSync(0);
    vsync_cb_unregister(&node);
    return ret;
}
