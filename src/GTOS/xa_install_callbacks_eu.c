#ifdef VERSION_EU
#include <sys/types.h>
#include <libcd.h>
extern int g_gtos_cd_ready_done_flag_eu;
void xa_stream_sync_cb(unsigned char intr, int *result);
void xa_stream_ready_cb(unsigned char status, unsigned char *result);

void xa_install_callbacks_eu(void)
{
    *(char *)&g_gtos_cd_ready_done_flag_eu = 0;
    CdSyncCallback((int)xa_stream_sync_cb);
    CdReadyCallback((int)xa_stream_ready_cb);
}
#endif
