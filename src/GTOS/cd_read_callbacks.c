#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "cd_read_callbacks.h"

enum {
    GTOS_CD_READ_IDLE = 0,
    GTOS_CD_READ_FINISH = 1,
    GTOS_CD_READ_SEEK = 2,
    GTOS_CD_READ_SET_MODE = 3,
    GTOS_CD_READ_START = 4,
    GTOS_CD_READ_WAIT_ACK = 5,
    GTOS_CD_READ_READING = 6,
    GTOS_CD_READ_PAUSE_SEEK = 7,
    GTOS_CD_READ_PAUSE_STOP = 8
};

enum {
    GTOS_CD_REQ_NONE = 0,
    GTOS_CD_REQ_RESEEK = 1,
    GTOS_CD_REQ_STOP = 2
};

extern unsigned char cd_last_intr;
extern unsigned char g_gtos_cd_subrequest_state;
extern unsigned char g_gtos_cd_drive_ready_state;
extern unsigned char cd_pending_cmd;
extern unsigned char cd_mode[4];
int cd_read_copy_sector(void);
int (*g_gtos_cd_sector_callback)(void) = cd_read_copy_sector;
extern int g_gtos_cd_last_result_word;
extern unsigned int g_gtos_cd_read_rem_bytes;
extern int g_gtos_cd_read_cur_lba;
extern char *g_gtos_cd_read_dst_ptr;
int disc_check_step(void);
int cd_read_finish(void);
int cd_read_on_error(int intr, int status);
int cd_read_seek_gtos(void);
int cd_read_pause_stop(void);
int cd_read_pause_reseek(void);
void cd_read_ready_cb_boot(unsigned char intr, int *result);

static void cd_read_sync_cb_gtos(int intr_status, int result_buf)
{
    int intr;
    int result_word;
    int cmd_state;
    int subreq;

    cd_last_intr = intr_status;
    intr = intr_status & 0xff;
    result_word = *(int *)result_buf;
    g_gtos_cd_last_result_word = result_word;
    if (intr != CdlComplete) {
        cd_read_on_error(intr, result_word);
    } else {
        cmd_state = cd_pending_cmd;
        subreq = g_gtos_cd_subrequest_state;
        if (cmd_state != GTOS_CD_READ_WAIT_ACK) {
            g_gtos_cd_subrequest_state = GTOS_CD_REQ_NONE;
            switch (subreq) {
            case GTOS_CD_REQ_RESEEK:
                if (cmd_state == GTOS_CD_READ_READING) {
                    cmd_state = GTOS_CD_READ_PAUSE_SEEK;
                } else {
                    cmd_state = GTOS_CD_READ_SEEK;
                }
                break;
            case GTOS_CD_REQ_STOP:
                if (cmd_state == GTOS_CD_READ_READING) {
                    cmd_state = GTOS_CD_READ_PAUSE_STOP;
                } else {
                    cmd_state = GTOS_CD_READ_FINISH;
                }
                break;
            }
        }
        switch (cmd_state) {
        case GTOS_CD_READ_FINISH:
            cmd_state = cd_read_finish();
            break;
        case GTOS_CD_READ_SEEK:
            cmd_state = cd_read_seek_gtos();
            break;
        case GTOS_CD_READ_SET_MODE:
            *(unsigned char *)cd_mode = CdlModeSpeed | CdlModeSize1;
            CdControlF(CdlSetmode, (u_char *)cd_mode);
            cmd_state = GTOS_CD_READ_START;
            break;
        case GTOS_CD_READ_START:
            CdReadyCallback((CdlCB)cd_read_ready_cb_boot);
            CdControlF(CdlReadN, 0);
            cmd_state = GTOS_CD_READ_WAIT_ACK;
            break;
        case GTOS_CD_READ_WAIT_ACK:
            cmd_state = GTOS_CD_READ_READING;
            break;
        case GTOS_CD_READ_PAUSE_SEEK:
            cmd_state = cd_read_pause_reseek();
            break;
        case GTOS_CD_READ_PAUSE_STOP:
            cmd_state = cd_read_pause_stop();
            break;
        }
        cd_pending_cmd = cmd_state;
    }
}

void cd_read_ready_cb_boot(unsigned char intr, int *result)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_last_intr = intr;
    status = *result;
    req = g_gtos_cd_subrequest_state;
    g_gtos_cd_last_result_word = status;
    if (intr != CdlDataReady) {
        cd_read_on_error(intr, status);
        return;
    }
    switch (req) {
    case GTOS_CD_REQ_RESEEK: cd_read_pause_reseek(); return;
    case GTOS_CD_REQ_STOP: cd_read_pause_stop(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtos_cd_read_cur_lba;
    if (pos != CdPosToInt((CdlLOC *)buf)) {
        g_gtos_cd_drive_ready_state = 3;
        cd_read_pause_reseek();
        return;
    }
    pos++;
    g_gtos_cd_read_cur_lba = pos;
    if (g_gtos_cd_sector_callback() != 0) {
        cd_read_pause_stop();
    }
}

int cd_read_copy_sector(void)
{
    unsigned int rem = g_gtos_cd_read_rem_bytes;
    char *dst = g_gtos_cd_read_dst_ptr;
    unsigned int n = 2048;

    if (rem < 2048) {
        n = (rem + 3) & -4;
    }
    CdGetSector(dst, n >> 2);
    dst += n;
    rem -= n;
    g_gtos_cd_read_dst_ptr = dst;
    g_gtos_cd_read_rem_bytes = rem;
    return rem == 0;
}

int cd_is_read_state(int cmd_state)
{
    int is_read;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        is_read = 1;
    } else {
        is_read = 0;
    }
    return is_read;
}

void cd_read_start_lba(int start_lba)
{
    if (disc_check_step() != 0) {
        g_gtos_cd_drive_ready_state = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_is_read_state(cd_pending_cmd) != 0) {
        int state = 1;
        g_gtos_cd_read_cur_lba = start_lba;
        if (cd_pending_cmd == 0) {
            CdSyncCallback((CdlCB)cd_read_sync_cb_gtos);
            CdReadyCallback(0);
            cd_read_seek_gtos();
            state = 0;
        }
        g_gtos_cd_subrequest_state = state;
    } else {
        g_gtos_cd_drive_ready_state = 1;
    }
    ExitCriticalSection();
}
