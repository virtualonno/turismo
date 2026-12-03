#include "gtmenu_internal.h"

int mc_format_slot(int slot)
{
    int status;

    mc_select_slot(slot);
    status = mc_wait_idle_gtmenu();
    if (!(status == 1 || status == 5)) {
        return 0;
    }
    mc_format_card();
    return (unsigned char)((mc_wait_idle_gtmenu() ^ 1) == 0);
}
