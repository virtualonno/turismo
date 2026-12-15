#include "gtos_internal.h"

extern int (*g_gtos_cd_sector_callback)(void);

CdSectorCb cd_set_sector_cb(CdSectorCb callback)
{
    CdSectorCb prev_cb;
    CdSectorCb next_cb;

    prev_cb = g_gtos_cd_sector_callback;
    if (callback == 0) {
        next_cb = cd_read_copy_sector;
    } else {
        next_cb = callback;
    }
    g_gtos_cd_sector_callback = next_cb;
    return prev_cb;
}

int cd_read_wait(void)
{
    do {
    } while (cd_is_idle() == 0);
    return *(unsigned char *)&g_gtos_cd_drive_ready_state;
}
