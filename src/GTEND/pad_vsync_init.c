#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libetc.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "pad_mgr.h"
#include "vsync_list.h"
#include "gtend_internal.h"
#include "player_pad.h"

/* Starts the controllers: clears the pad state and has the BIOS receive
   each port's packets into its own 64-byte buffer. */

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_init(void)
{
    crt_memset(&g_gtend_pad_mgr_buf, 0, 0x60);
    PadInitDirect(((PadDmaBuffers *)g_gtend_pad_dma_bufs)->port[0], ((PadDmaBuffers *)g_gtend_pad_dma_bufs)->port[1]);
    PadStartCom();
}

/* The vertical-blank routine list: started empty with the tick counters cleared,
   and kept in ascending prio as routines are added. */

VSyncNode *g_gtend_vsync_cb_list_head = 0;
int g_gtend_vsync_cb_initialized = 0;
void vsync_list_dispatch_gtend(void);

int vsync_list_init(int mode)
{
    if (g_gtend_vsync_cb_initialized != 0) {
        return -1;
    }
    g_gtend_vsync_cb_initialized = 1;
    g_gtend_session_vsync_ticks = 0;
    g_gtend_global_vsync_ticks = 0;
    ResetGraph(mode);
    g_gtend_vsync_cb_list_head = 0;
    VSyncCallback(vsync_list_dispatch_gtend);
    return 0;
}

void vsync_list_add(VSyncNode *node)
{
    VSyncNode **link;
    VSyncNode *cur;
    VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtend_vsync_cb_list_head;
    cur = *link;
    prio = node->prio;
    prev = 0;
    while (cur != 0) {
        if (prio < cur->prio) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    node->prev = prev;
    node->next = cur;
    if (prev != 0) {
        link = &prev->next;
        prev->next = node;
    }
    if (cur != 0) {
        cur->prev = node;
    }
    *link = node;
    ExitCriticalSection();
}

/* Pad auto-repeat config and DualShock actuator alignment table. */


KeyRepeat g_gtend_pad_repeat_cfg = { 30, 10, 0 };

unsigned char k_gtend_pad_act_align[8] = {
    0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
};
