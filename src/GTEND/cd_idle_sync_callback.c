#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"
/* CdSyncCallback while the CD is idle: record the interrupt and status, and
   report an opened shell. */



int cd_idle_sync_callback(unsigned char intr, int *result)
{
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    status &= CdlStatShellOpen;
    if (status != 0) {
        status = cd_on_shell_open();
    }
    return status;
}

void spu_set_cd_vol_shift(int shift)
{
    short *spu;
    int v = g_gtend_cd_audio_volume >> shift;
    __asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));
    spu[216] = v;
    spu[217] = v;
}

int cd_read_finish_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_callback);
    CdReadyCallback(0);
    *(char *)&g_gtend_cd_cmd_state = 0;
    return 0;
}

void cd_read_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* A CD interrupt a read did not expect: on a disk error, records whether the
   shell was opened and stops the read. Returns the read's next state. */



int cd_read_disk_error(int intr, int status)
{
    int state;

    if (intr == CdlDiskError) {
        if ((status & CdlStatShellOpen) != 0) {
            *(char *)&g_gtend_cd_error_code = 4;
            cd_on_shell_open();
            state = cd_read_finish_idle();
        } else {
            *(char *)&g_gtend_cd_error_code = 2;
            state = cd_read_stop_to_idle();
        }
    } else {
        state = 5;
    }
    return state;
}

int cd_read_seek(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtend_cd_read_lba;
    *(char *)&g_gtend_cd_error_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtend_cd_cmd_state = 3;
    return 3;
}

int cd_read_stop_to_idle(void)
{
    cd_read_pause();
    *(char *)&g_gtend_cd_cmd_state = 1;
    return 1;
}

int cd_read_stop_to_reseek(void)
{
    cd_read_pause();
    *(char *)&g_gtend_cd_cmd_state = 2;
    return 2;
}
