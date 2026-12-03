#include "gtmenu_internal.h"
#include "cd_read_async.h"

extern unsigned char g_gtmenu_cd_active_op;
int cd_is_idle_gtmenu(void)
{
    return (unsigned char)(*(unsigned char *)&g_gtmenu_cd_active_op == 0);
}

/* Start reading size bytes from a disc sector into dst. */


void cd_begin_read_sectors(void *dst, int sector, int size)
{
    cd_set_read_buffer(dst, size);
    cd_read_start_sector(sector);
}
