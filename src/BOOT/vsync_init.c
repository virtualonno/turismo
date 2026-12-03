/* VSync hooks: starts an empty hook list and installs vsync_dispatch as the VSync callback. */
#include <sys/types.h>
#include <libetc.h>
#include "vsync_hook.h"
#include "boot_internal.h"

struct VSyncNode *g_boot_vsync_list_head = 0;
int g_boot_vsync_inited = 0;
/* boot_internal.h declares vsync_init(void); unprototyped ResetGraph() keeps caller's $a0 from vsync_init(1). */
int ResetGraph();

int vsync_init(void)
{
    if (g_boot_vsync_inited != 0) {
        return -1;
    }
    g_boot_vsync_inited = 1;
    g_boot_session_vsync_ticks = 0;
    g_boot_global_vsync_ticks = 0;
    ResetGraph();
    g_boot_vsync_list_head = 0;
    VSyncCallback(vsync_dispatch);
    return 0;
}
