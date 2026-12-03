#include <sys/types.h>
#include <libetc.h>
#include "gtos_internal.h"

extern int g_gtos_vsync_cb_initialized;
int vsync_list_stop(void)
{
    int ret;

    if (g_gtos_vsync_cb_initialized != 0) {
        g_gtos_vsync_cb_initialized = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
