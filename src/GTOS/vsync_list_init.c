#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "vsync_node.h"
#include "gtos_internal.h"
#include "vsync_list_init.h"

VSyncNode *g_gtos_vsync_cb_head = 0;
int g_vsync_list_initialized = 0;

int vsync_list_init(int mode)
{
    if (g_vsync_list_initialized != 0) {
        return -1;
    }
    g_vsync_list_initialized = 1;
    g_gtos_session_vsync_ticks = 0;
    g_gtos_global_vsync_ticks = 0;
    ResetGraph(mode);
    g_gtos_vsync_cb_head = 0;
    VSyncCallback(vsync_cb_dispatch);
    return 0;
}

unsigned short g_gtos_mc_event_mask = 0;

void mc_event_set_flag(unsigned short flag)
{
    g_gtos_mc_event_mask |= flag;
}
