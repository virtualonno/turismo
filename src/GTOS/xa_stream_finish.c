#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"

void cd_idle_sync_cb(unsigned char intr, int *result);
int xa_stream_finish(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&cd_pending_cmd = 0;
    return 0;
}


void xa_mute_and_pause(void)
{
    spu_set_cd_volume(7);
    CdControlF(9, 0);
}


int xa_apply_filter(void)
{
    unsigned char file_num;
    unsigned char v2;
    char filter[2];

    file_num = *(unsigned char *)&g_gtos_xa_filter_file;
    v2 = *(unsigned char *)&g_gtos_xa_filter_channel;
    filter[0] = file_num;
    filter[1] = v2;
    spu_set_cd_volume(0);
    CdControlF(0xd, (int)&filter);
    *(char *)&g_gtos_cd_read_error_flag = 0;
    *(char *)&cd_pending_cmd = 0xb;
    return 0xb;
}


int xa_pause_stop(void)
{
    xa_mute_and_pause();
    *(char *)&cd_pending_cmd = 9;
    return 9;
}


int xa_pause_loop(void)
{
    xa_mute_and_pause();
    *(char *)&cd_pending_cmd = 0xa;
    return 0xa;
}
