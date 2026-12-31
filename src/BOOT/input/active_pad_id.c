/* Returns the port the active pad was last found on, or -1. */
#include "../boot_internal.h"

static int active_pad_id(void)
{
    return g_boot_active_pad_port;
}

int g_boot_frame_vsync_wait;
