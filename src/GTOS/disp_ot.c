#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"
#include "ordering_table.h"
#include "gtos_internal.h"

/* Display: clears the front, back or both ordering tables. */

void disp_clear_ot(int which)
{
    DispState *ds = &g_disp_state;
    int i;

    switch (which) {
    case DISP_FRONT:
        ot_pool_clear_buf(ds->front);
        break;
    case DISP_BACK:
        ot_pool_clear_buf(ds->back);
        break;
    case DISP_BOTH:
        for (i = 0; i < 2; i++) {
            ot_pool_clear_buf(i);
        }
        break;
    }
}

/* Ordering-table pool: lays the nodes' slices out over both tables in list order. */

extern struct OtPool g_ot_pool_state;

void ot_pool_layout(void)
{
    u_long *ot0 = g_ot_pool_state.ot[0];
    struct OtNode *cur = g_ot_pool_state.head;
    u_long *ot1 = g_ot_pool_state.ot[1];

    while (cur != 0) {
        cur->cur = ot0;
        cur->ot[0] = ot0;
        ot0 += cur->len;
        cur->ot[1] = ot1;
        ot1 += cur->len;
        cur = cur->next;
    }
}

/* Display: resets the GPU and puts both buffers' environments. */

void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

/* Display: starts a frame in the front or back buffer by clearing its
   ordering table. */

void disp_begin_frame(int which)
{
    disp_clear_ot(which);
    disp_select_prim_buf(which);
}

/* Display: swaps the front and back buffers, optionally waiting first, and
   shows the display if it is still masked. */

/* What a flip waits for before putting the new environments. */
#define FLIP_WAIT_VSYNC 1
#define FLIP_WAIT_DRAW 2

void disp_swap_buffers(int wait)
{
    DispState *ds = &g_disp_state;
    int back = ds->back;
    int front = ds->front;

    ds->front = back;
    ds->back = front;
    switch (wait) {
    case FLIP_WAIT_DRAW:
        DrawSync(0);
        /* fall through */
    case FLIP_WAIT_VSYNC:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (ds->disp_mask == 0) {
        disp_set_mask(1);
    }
}
#undef FLIP_WAIT_VSYNC
#undef FLIP_WAIT_DRAW

/* Display: draws the front or back buffer's ordering table. */

void disp_draw_ot(int which)
{
    DispState *ds = &g_disp_state;
    int index;

    if (which == DISP_FRONT)
        index = ds->front;
    else
        index = ds->back;
    ot_pool_draw_buf(index);
}
