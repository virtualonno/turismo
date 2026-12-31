#include "gt_crt.h"
/* Blocking CD-ROM sector read: starts the read, waits for it and records the outcome. */
#include "../gtos_internal.h"

enum {
    GTOS_CD_SYNC_ERR_OK = 0,
    GTOS_CD_SYNC_ERR_IO = 5
};

int cd_read_sync(unsigned char *buf, int lba, unsigned int size)
{
    int ret;

    cd_set_sector_cb(0);
    cd_read_start(buf, lba, size);
    if (cd_read_wait() != 0) {
        errno = GTOS_CD_SYNC_ERR_IO;
        ret = -1;
    } else {
        errno = GTOS_CD_SYNC_ERR_OK;
        ret = 0;
    }
    return ret;
}
