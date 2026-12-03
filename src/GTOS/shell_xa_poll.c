#include "gtos_internal.h"


void shell_xa_poll(void)
{
    int active;

    active = *(char *)&g_gtos_option_xa_active;
    if (active == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
        }
    }
}
