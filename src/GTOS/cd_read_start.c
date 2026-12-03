#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"
/* CD read: sets the destination and size, then starts reading at a sector. */
void cd_read_begin_lba(int start_lba);

void cd_read_start(void *buf, int lba, int size)
{
    cd_read_set_target(buf, size);
    cd_read_begin_lba(lba);
}

int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&cd_pending_cmd == 0);
}

void cd_idle_sync_cb(unsigned char intr, int *result);
int cd_read_finish(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&cd_pending_cmd = 0;
    return 0;
}

void cd_issue_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* A CD read's interrupt other than completion: a disc error stops the read, finishing it when the shell is open. */

int cd_read_pause_stop(void);
void disc_check_reset(void);

int cd_read_on_error(int intr, int status)
{
    int result;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_gtos_cd_drive_ready_state = 4;
            disc_check_reset();
            result = cd_read_finish();
        } else {
            g_gtos_cd_drive_ready_state = 2;
            result = cd_read_pause_stop();
        }
    } else {
        result = 5;
    }
    return result;
}

int cd_read_seek_gtos(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtos_cd_read_cur_lba;
    *(char *)&g_gtos_cd_drive_ready_state = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&cd_pending_cmd = 3;
    return 3;
}

int cd_read_pause_stop(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 1;
    return 1;
}

int cd_read_pause_reseek(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 2;
    return 2;
}
