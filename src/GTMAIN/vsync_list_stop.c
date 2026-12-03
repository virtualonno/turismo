#include <sys/types.h>
#include <libetc.h>
#include "gtmain_internal.h"

extern int g_gtmain_vsync_mgr_initialized;
int vsync_list_stop(void)
{
    int res;

    if (g_gtmain_vsync_mgr_initialized != 0) {
        g_gtmain_vsync_mgr_initialized = 0;
        VSyncCallback(0);
        res = 0;
    } else {
        res = -1;
    }
    return res;
}
