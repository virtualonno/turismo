#include "gtos_internal.h"

int mc_format_card(int slot)
{
    int status;

    mc_select_slot(slot);
    status = mc_io_wait();
    if (!(status == 1 || status == 5)) {
        return 0;
    }
    mc_io_format_start();
    return (unsigned char)((mc_io_wait() ^ 1) == 0);
}
