#include "gtos_internal.h"

static void shell_xa_mark_playing(void)
{
    *(char *)&g_gtos_option_xa_active = 1;
}
