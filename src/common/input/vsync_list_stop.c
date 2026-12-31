#include <sys/types.h>
#include <libetc.h>
#include "input/input_decls.h"

int vsync_list_stop(void)
{
    int ret;

    if (g_vsync_list_initialized != 0) {
        g_vsync_list_initialized = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
