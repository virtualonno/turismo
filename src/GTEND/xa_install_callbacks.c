#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"


void xa_install_callbacks(void)
{
    g_gtend_cd_transfer_done = 0;
    CdSyncCallback((int)cd_sync_callback);
    CdReadyCallback(cd_ready_callback);
}

int xa_finish_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_callback);
    CdReadyCallback(0);
    *(char *)&g_gtend_cd_cmd_state = 0;
    return 0;
}


void xa_mute_and_pause(void)
{
    spu_set_cd_vol_shift(7);
    CdControlF(9, 0);
}


int xa_start_filter(void)
{
    unsigned char file_num;
    unsigned char v2;
    char xa_filter[2];

    file_num = *(unsigned char *)&g_gtend_xa_filter_file;
    v2 = *(unsigned char *)&g_gtend_xa_filter_channel;
    xa_filter[0] = file_num;
    xa_filter[1] = v2;
    spu_set_cd_vol_shift(0);
    CdControlF(0xd, (int)&xa_filter);
    g_gtend_cd_transfer_done = 0;
    *(char *)&g_gtend_cd_cmd_state = 0xb;
    return 0xb;
}


int xa_pause_to_idle(void)
{
    xa_mute_and_pause();
    *(char *)&g_gtend_cd_cmd_state = 9;
    return 9;
}


int xa_pause_to_restart(void)
{
    xa_mute_and_pause();
    *(char *)&g_gtend_cd_cmd_state = 0xa;
    return 0xa;
}
