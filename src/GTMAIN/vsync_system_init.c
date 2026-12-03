#include "vsync_list.h"
#include "gtmain_internal.h"
#include "mc_events.h"

struct VSyncNode *g_gtmain_vsync_cb_list_head = 0;
int g_gtmain_vsync_mgr_initialized = 0;
void vsync_list_dispatch_gtend(void);
void ResetGraph(void);
void VSyncCallback(void (*)(void));

int vsync_system_init(void)
{
    if (g_gtmain_vsync_mgr_initialized != 0) {
        return -1;
    }
    g_gtmain_vsync_mgr_initialized = 1;
    g_gtmain_vsync_tick_count = 0;
    g_gtmain_vsync_aux_counter = 0;
    ResetGraph();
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
