#include "gtos_internal.h"

extern int (*g_gtos_cd_sector_callback)(void);

int cd_set_sector_cb_gtos(int callback)
{
    int (*v1)(void);
    int (*v2)(void);

    v1 = g_gtos_cd_sector_callback;
    if (callback == 0) {
        v2 = cd_read_copy_sector;
    } else {
        v2 = (int (*)(void))callback;
    }
    g_gtos_cd_sector_callback = v2;
    return (int)v1;
}


int cd_read_wait(void)
{
    do {
    } while (cd_is_idle() == 0);
    return *(unsigned char *)&g_gtos_cd_drive_ready_state;
}
