#include "boot_internal.h"


int cd_set_sector_handler(int handler)
{
    int prev_cb;
    int v2;

    prev_cb = g_boot_cd_sector_cb;
    if (handler == 0) {
        v2 = (int)cd_read_sector_default_boot;
    } else {
        v2 = handler;
    }
    g_boot_cd_sector_cb = v2;
    return prev_cb;
}

/* Starts reading size bytes from sector lba into dst. */

void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buf(dst, size);
    cd_read_lba(lba);
}

int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_boot_cd_io_state == 0);
}
