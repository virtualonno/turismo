#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include "mc_events.h"
#include "vsync_list.h"
#include "gtmain_internal.h"
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

struct VSyncNode *g_gtmain_vsync_cb_list_head = 0;
int g_vsync_list_initialized = 0;
void vsync_list_dispatch_gtend(void);

int vsync_system_init(int mode)
{
    if (g_vsync_list_initialized != 0) {
        return -1;
    }
    g_vsync_list_initialized = 1;
    g_gtmain_vsync_tick_count = 0;
    g_gtmain_vsync_aux_counter = 0;
    ResetGraph(mode);
    g_gtmain_vsync_cb_list_head = 0;
    VSyncCallback(vsync_list_dispatch_gtend);
    return 0;
}

unsigned short g_gtmain_mc_event_flags = 0;

void mc_set_event_flag(unsigned short flag_mask)
{
    g_gtmain_mc_event_flags |= flag_mask;
}

/* Memory-card event handler: HwCARD end of I/O. */

void mc_hw_ioe(void)
{
    mc_set_event_flag(1);
}

/* Memory-card event handler: HwCARD error. */

void mc_hw_error(void)
{
    mc_set_event_flag(2);
}

/* Memory-card event handler: HwCARD time-out. */

void mc_hw_timeout(void)
{
    mc_set_event_flag(4);
}

/* Memory-card event handler: HwCARD new card. */

void mc_hw_new_card(void)
{
    mc_set_event_flag(8);
}

/* Memory-card event handler: SwCARD end of I/O. */

void mc_sw_ioe(void)
{
    mc_set_event_flag(0x10);
}

/* Memory-card event handler: SwCARD error. */

void mc_sw_error(void)
{
    mc_set_event_flag(0x20);
}

/* Memory-card event handler: SwCARD time-out. */

void mc_sw_timeout(void)
{
    mc_set_event_flag(0x40);
}

/* Memory-card event handler: SwCARD new card. */

void mc_sw_new_card(void)
{
    mc_set_event_flag(0x80);
}

/* Memory-card events: opens the eight HwCARD/SwCARD events with their flag handlers. */

struct CardEventHandler {
    int desc;
    int spec;
    void (*func)(void);
};
static struct CardEventHandler mc_event_handlers[8] = {
    { HwCARD, EvSpIOE, mc_hw_ioe },
    { HwCARD, EvSpERROR, mc_hw_error },
    { HwCARD, EvSpTIMOUT, mc_hw_timeout },
    { HwCARD, EvSpNEW, mc_hw_new_card },
    { SwCARD, EvSpIOE, mc_sw_ioe },
    { SwCARD, EvSpERROR, mc_sw_error },
    { SwCARD, EvSpTIMOUT, mc_sw_timeout },
    { SwCARD, EvSpNEW, mc_sw_new_card },
};

void mc_open_events(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_gtmain_mc_event_handles[i] = open_enabled_event(mc_event_handlers[i].desc, mc_event_handlers[i].spec, EvMdINTR, (int)mc_event_handlers[i].func);
    }
}

/* VSync callback list: inserts a node before the first one with a greater prio, so lower prio runs first. */

void vsync_list_add(struct VSyncNode *node)
{
    struct VSyncNode **link;
    struct VSyncNode *cur;
    struct VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtmain_vsync_cb_list_head;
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

/* Memory-card events: closes the eight events mc_open_events opened. */

void mc_close_events(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmain_mc_event_handles[i]);
    }
    ExitCriticalSection();
}
