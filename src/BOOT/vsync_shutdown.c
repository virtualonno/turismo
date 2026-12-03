#include <sys/types.h>
#include <libetc.h>
#include "boot_internal.h"

extern int g_boot_vsync_inited;

int vsync_shutdown(void)
{
    int ret;

    if (g_boot_vsync_inited != 0) {
        g_boot_vsync_inited = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
