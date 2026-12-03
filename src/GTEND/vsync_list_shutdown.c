#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

extern int g_gtend_vsync_cb_initialized;
int vsync_list_shutdown(void)
{
    int ret;

    if (g_gtend_vsync_cb_initialized != 0) {
        g_gtend_vsync_cb_initialized = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
