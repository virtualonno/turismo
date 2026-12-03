#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"


void xa_install_callbacks_jp(void)
{
    *(char *)&g_gtos_cd_read_error_flag = 0;
    CdSyncCallback((int)xa_stream_sync_cb);
    CdReadyCallback((int)xa_stream_ready_cb);
}
