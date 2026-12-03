#include <sys/types.h>
#include <libetc.h>
#include "gtmenu_internal.h"

int g_gtmenu_vsync_list_head = 0;
int g_gtmenu_vsync_installed = 0;
void vsync_cb_dispatch(void);
/* Original calls ResetGraph() with no argument, leaving $a0 untouched across the call. */
void ResetGraph();

int vsync_mgr_init(void)
{
    if (g_gtmenu_vsync_installed != 0) {
        return -1;
    }
    g_gtmenu_vsync_installed = 1;
    g_gtmenu_vsync_session_frames = 0;
    g_gtmenu_vsync_tick_counter = 0;
    ResetGraph();
    g_gtmenu_vsync_list_head = 0;
    VSyncCallback(vsync_cb_dispatch);
    return 0;
}

unsigned short g_gtmenu_mc_event_bits = 0;

void mc_event_set_flag(unsigned short flag_bits)
{
    g_gtmenu_mc_event_bits |= flag_bits;
}
