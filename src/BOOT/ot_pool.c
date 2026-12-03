#include "boot_internal.h"
#include "ordering_table.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"

/* Starts the ordering-table pool empty, over two tables of len entries each. */

struct OtNode;

extern struct OtPool g_boot_ot_pool_state;

void ot_pool_init(u_long *ot0, u_long *ot1, unsigned int limit)
{
    g_boot_ot_pool_state.head = 0;
    g_boot_ot_pool_state.ot[0] = ot0;
    g_boot_ot_pool_state.ot[1] = ot1;
    g_boot_ot_pool_state.used = 0;
    g_boot_ot_pool_state.limit = limit;
}

extern DispState g_boot_disp;

enum {
    BOOT_OT_BUF_FRONT = 0,
    BOOT_OT_BUF_BACK = 1,
    BOOT_OT_BUF_BOTH = 2
};

void ot_clear_disp(int buffer_select)
{
    DispState *v = &g_boot_disp;
    int i;

    switch (buffer_select) {
    case BOOT_OT_BUF_FRONT:
        ot_pool_clear(v->front);
        break;
    case BOOT_OT_BUF_BACK:
        ot_pool_clear(v->back);
        break;
    case BOOT_OT_BUF_BOTH:
        for (i = 0; i < 2; i++) {
            ot_pool_clear(i);
        }
        break;
    }
}


void ot_pool_layout(void)
{
    u_long *ot0 = g_boot_ot_pool_state.ot[0];
    struct OtNode *cur = g_boot_ot_pool_state.head;
    u_long *ot1 = g_boot_ot_pool_state.ot[1];

    while (cur != 0) {
        int len = cur->len;
        cur->cur = ot0;
        cur->ot[0] = ot0;
        cur->ot[1] = ot1;
        ot0 += len;
        ot1 += cur->len;
        cur = cur->next;
    }
}

void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

void disp_begin_frame(int buf_sel)
{
    ot_clear_disp(buf_sel);
    disp_reset_prim_buf(buf_sel);
}

/* Exchanges the front and back buffers and puts their environments; wait 1 waits for
   the vsync, 2 also for drawing to end first. */



enum {
    BOOT_DISP_SWAP_VSYNC = 1,
    BOOT_DISP_SWAP_DRAW_AND_VSYNC = 2
};

void disp_swap_buffers(int wait)
{
    DispState *disp = &g_boot_disp;
    int back = disp->back;
    int front = disp->front;

    disp->front = back;
    disp->back = front;
    switch (wait) {
    case BOOT_DISP_SWAP_DRAW_AND_VSYNC:
        DrawSync(0);
        /* fall through */
    case BOOT_DISP_SWAP_VSYNC:
        disp_wait_vsync();
    }
    disp_apply_envs();
    if (disp->disp_mask == 0) {
        disp_set_mask(1);
    }
}

/* Draws the ordering tables of the display state's front or back buffer. */



void disp_draw_ot(int back)
{
    DispState *disp = &g_boot_disp;
    int idx;

    if (back == 0) {
        idx = disp->front;
    } else {
        idx = disp->back;
    }
    ot_pool_draw(idx);
}
