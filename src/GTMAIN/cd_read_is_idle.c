#include <sys/types.h>
#include <libcd.h>
#include "gtmain_internal.h"

enum {
    GTMAIN_CD_CMD_IDLE = 0,
    GTMAIN_CD_CMD_STOPPING = 1,
    GTMAIN_CD_CMD_RETRYING = 2,
    GTMAIN_CD_CMD_SEEKING = 3
};

int cd_read_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_gtmain_cd_active_cmd_state == GTMAIN_CD_CMD_IDLE);
}

int cd_copy_sector_cb();

int cd_set_sector_cb(int callback)
{
    int prev_cb;
    int v2;

    prev_cb = g_gtmain_cd_ready_handler;
    if (callback == 0) {
        v2 = (int)cd_copy_sector_cb;
    } else {
        v2 = callback;
    }
    g_gtmain_cd_ready_handler = v2;
    return prev_cb;
}
asm("\t.globl\tcd_set_sector_cb_gtos\ncd_set_sector_cb_gtos = cd_set_sector_cb\n");

/* Starts an asynchronous CD read of size bytes from sector lba into dst. */
int cd_set_read_buffer(int dst_buf, int byte_len);
void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buffer(dst, size);
    cd_read_from_sector(lba);
}

int cd_read_wait(void)
{
    do {
    } while (cd_read_is_idle() == 0);
    return *(unsigned char *)&g_gtmain_cd_status_code;
}

int cd_read_finish(void)
{
    CdSyncCallback((int)cd_default_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_IDLE;
    return 0;
}

void cd_read_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

int cd_read_stop_async(void);
int cd_reset_disc_state();
int cd_read_handle_error(int intr_status, int cd_status)
{
    int next_state;

    if (intr_status == 5) {
        if ((cd_status & 0x10) != 0) {
            *(char *)&g_gtmain_cd_status_code = 4;
            cd_reset_disc_state();
            next_state = cd_read_finish();
        } else {
            *(char *)&g_gtmain_cd_status_code = 2;
            next_state = cd_read_stop_async();
        }
    } else {
        next_state = 5;
    }
    return next_state;
}

int cd_read_seek_gtmain(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtmain_cd_read_lba;
    *(char *)&g_gtmain_cd_status_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_SEEKING;
    return 3;
}

int cd_read_stop_async(void)
{
    cd_read_pause();
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_STOPPING;
    return 1;
}

int cd_read_retry_async(void)
{
    cd_read_pause();
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_RETRYING;
    return 2;
}
