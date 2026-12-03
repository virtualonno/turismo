/* Reads the disc from a sector on: seeks, sets the read mode and runs CdlReadN, checks each
   sector's position and hands it to the sector handler until the handler is done. */
#include <sys/types.h>
#include <libcd.h>
#include <libapi.h>

enum {
    BOOT_CD_READ_IDLE = 0,
    BOOT_CD_READ_FINISH_IDLE = 1,
    BOOT_CD_READ_SEEK = 2,
    BOOT_CD_READ_SET_MODE = 3,
    BOOT_CD_READ_START = 4,
    BOOT_CD_READ_WAIT_ACK = 5,
    BOOT_CD_READ_READING = 6,
    BOOT_CD_READ_PAUSE_SEEK = 7,
    BOOT_CD_READ_PAUSE_STOP = 8
};

enum {
    BOOT_CD_REQ_NONE = 0,
    BOOT_CD_REQ_RESEEK = 1,
    BOOT_CD_REQ_STOP = 2
};

extern unsigned char g_boot_cd_intr_status;
extern unsigned char g_boot_cd_pending_cmd;
extern unsigned char g_boot_cd_err_code;
extern unsigned char g_boot_cd_io_state;
extern int g_boot_cd_setmode_param;
int cd_read_sector_default_boot(void);
int (*g_boot_cd_sector_cb)(void) = cd_read_sector_default_boot;
extern int g_boot_cd_result;
extern unsigned int g_boot_cd_read_rem;
extern int g_boot_cd_lba;
extern char *g_boot_cd_read_dst;
int cd_toc_step_boot();
int cd_set_idle();
int cd_handle_error_boot(int intr, int status);
int cd_seek_sector_boot();
int cd_pause_to_stop_boot();
int cd_pause_to_seek_boot();
void cd_read_ready_cb_boot(unsigned char status, int *res);

void cd_read_sync_cb_boot(unsigned char status, int *res)
{
    int result;
    int state;
    int cmd;

    g_boot_cd_intr_status = status;
    result = *res;
    g_boot_cd_result = result;
    if (status != CdlComplete) {
        cd_handle_error_boot(status, result);
        return;
    }
    state = g_boot_cd_io_state;
    cmd = g_boot_cd_pending_cmd;
    if (state != BOOT_CD_READ_WAIT_ACK) {
        g_boot_cd_pending_cmd = BOOT_CD_REQ_NONE;
        switch (cmd) {
        case BOOT_CD_REQ_RESEEK:
            if (state == BOOT_CD_READ_READING) {
                state = BOOT_CD_READ_PAUSE_SEEK;
            } else {
                state = BOOT_CD_READ_SEEK;
            }
            break;
        case BOOT_CD_REQ_STOP:
            if (state == BOOT_CD_READ_READING) {
                state = BOOT_CD_READ_PAUSE_STOP;
            } else {
                state = BOOT_CD_READ_FINISH_IDLE;
            }
            break;
        }
    }
    switch (state) {
    case BOOT_CD_READ_FINISH_IDLE:
        state = cd_set_idle();
        break;
    case BOOT_CD_READ_SEEK:
        state = cd_seek_sector_boot();
        break;
    case BOOT_CD_READ_SET_MODE:
        *(unsigned char *)&g_boot_cd_setmode_param = CdlModeSpeed | CdlModeSize1;
        CdControlF(CdlSetmode, (u_char *)&g_boot_cd_setmode_param);
        state = BOOT_CD_READ_START;
        break;
    case BOOT_CD_READ_START:
        CdReadyCallback((CdlCB)cd_read_ready_cb_boot);
        CdControlF(CdlReadN, 0);
        state = BOOT_CD_READ_WAIT_ACK;
        break;
    case BOOT_CD_READ_WAIT_ACK:
        state = BOOT_CD_READ_READING;
        break;
    case BOOT_CD_READ_PAUSE_SEEK:
        state = cd_pause_to_seek_boot();
        break;
    case BOOT_CD_READ_PAUSE_STOP:
        state = cd_pause_to_stop_boot();
        break;
    }
    g_boot_cd_io_state = state;
}

void cd_read_ready_cb_boot(unsigned char status, int *res)
{
    int header[32];
    int result;
    int cmd;

    g_boot_cd_intr_status = status;
    result = *res;
    cmd = g_boot_cd_pending_cmd;
    g_boot_cd_result = result;
    if (status != CdlDataReady) {
        cd_handle_error_boot(status, result);
        return;
    }
    if (cmd == BOOT_CD_REQ_RESEEK) {
        goto pause_to_seek;
    }
    if (cmd == BOOT_CD_REQ_STOP) {
        goto pause_to_stop;
    }
    {
        int lba;
        CdGetSector(header, 3);
        lba = g_boot_cd_lba;
        if (lba != CdPosToInt((CdlLOC *)header)) {
            g_boot_cd_err_code = 3;
        pause_to_seek:
            cd_pause_to_seek_boot();
            return;
        }
        lba++;
        g_boot_cd_lba = lba;
        if (g_boot_cd_sector_cb() != 0) {
        pause_to_stop:
            cd_pause_to_stop_boot();
        }
    }
}

int cd_read_sector_default_boot(void)
{
    unsigned int rem = g_boot_cd_read_rem;
    char *dst = g_boot_cd_read_dst;
    unsigned int chunk = 2048;

    if (rem < 2048) {
        chunk = (rem + 3) & ~3;
    }
    CdGetSector(dst, chunk >> 2);
    dst += chunk;
    rem -= chunk;
    g_boot_cd_read_dst = dst;
    g_boot_cd_read_rem = rem;
    return rem == 0;
}

int cd_state_can_read_boot(int state)
{
    int can_read;

    if (state == 0 || (unsigned char)((unsigned int)(state - 0x1) < 8) != 0) {
        can_read = 1;
    } else {
        can_read = 0;
    }
    return can_read;
}

void cd_read_lba(int lba)
{
    if (cd_toc_step_boot() != 0) {
        g_boot_cd_err_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_state_can_read_boot(g_boot_cd_io_state) != 0) {
        int state = 1;
        g_boot_cd_lba = lba;
        if (g_boot_cd_io_state == 0) {
            CdSyncCallback(cd_read_sync_cb_boot);
            CdReadyCallback(0);
            cd_seek_sector_boot();
            state = 0;
        }
        g_boot_cd_pending_cmd = state;
    } else {
        g_boot_cd_err_code = 1;
    }
    ExitCriticalSection();
}
