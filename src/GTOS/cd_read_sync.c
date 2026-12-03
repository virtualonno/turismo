/* Blocking CD-ROM sector read: starts the read, waits for it and records the outcome. */
#include "gtos_internal.h"

enum {
    GTOS_CD_SYNC_ERR_OK = 0,
    GTOS_CD_SYNC_ERR_IO = 5
};

int cd_read_sync(int buf, int lba, int size)
{
    int ret;

    cd_set_sector_cb_gtos(0);
    cd_read_start(buf, lba, size);
    if (cd_read_wait() != 0) {
        g_crt_cwd_buf = GTOS_CD_SYNC_ERR_IO;
        ret = -1;
    } else {
        g_crt_cwd_buf = GTOS_CD_SYNC_ERR_OK;
        ret = 0;
    }
    return ret;
}
