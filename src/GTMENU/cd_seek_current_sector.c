#include <sys/types.h>
#include <libcd.h>
#include "gtmenu_internal.h"

extern unsigned char g_gtmenu_cd_error_state;
extern unsigned char g_gtmenu_cd_active_op;
extern int g_gtmenu_cd_cur_sector_lba;

int cd_seek_current_sector(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtmenu_cd_cur_sector_lba;
    *(char *)&g_gtmenu_cd_error_state = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    g_gtmenu_cd_active_op = 3;
    return 3;
}

int cd_stop_to_idle(void)
{
    cd_pause_stream();
    g_gtmenu_cd_active_op = 1;
    return 1;
}

int cd_stop_for_retry(void)
{
    cd_pause_stream();
    g_gtmenu_cd_active_op = 2;
    return 2;
}
