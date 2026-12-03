#include <sys/types.h>
#include <libcd.h>
#include <libapi.h>

enum {
    GTEND_CD_READ_IDLE = 0,
    GTEND_CD_READ_FINISH_IDLE = 1,
    GTEND_CD_READ_SEEK = 2,
    GTEND_CD_READ_SET_MODE = 3,
    GTEND_CD_READ_START = 4,
    GTEND_CD_READ_WAIT_ACK = 5,
    GTEND_CD_READ_READING = 6,
    GTEND_CD_READ_PAUSE_SEEK = 7,
    GTEND_CD_READ_PAUSE_STOP = 8
};

enum {
    GTEND_CD_REQ_NONE = 0,
    GTEND_CD_REQ_RESEEK = 1,
    GTEND_CD_REQ_STOP = 2
};

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_error_code;
extern unsigned char g_gtend_cd_cmd_state;
/* Array view matches original address materialization in cd_read_sync_callback. */
extern unsigned char g_gtend_cd_mode_param[];
extern int (*g_gtend_cd_sector_callback)(void);
extern int g_gtend_cd_last_result;
extern unsigned int g_gtend_cd_read_remain;
extern int g_gtend_cd_read_lba;
extern char *g_gtend_cd_read_dst_ptr;
int cd_probe_poll(void);
int cd_read_finish_idle();
int cd_read_disk_error(int intr, int status);
int cd_read_seek();
int cd_read_stop_to_idle();
int cd_read_stop_to_reseek();
static void cd_read_ready_callback(unsigned char, int *);

static void cd_read_sync_callback(unsigned char intr, int *result)
{
    int state;
    int req;
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlComplete) {
        cd_read_disk_error(intr, status);
        return;
    }
    state = g_gtend_cd_cmd_state;
    req = g_gtend_cd_pending_req;
    if (state != GTEND_CD_READ_WAIT_ACK) {
        g_gtend_cd_pending_req = GTEND_CD_REQ_NONE;
        switch (req) {
        case GTEND_CD_REQ_RESEEK:
            if (state == GTEND_CD_READ_READING) {
                state = GTEND_CD_READ_PAUSE_SEEK;
            } else {
                state = GTEND_CD_READ_SEEK;
            }
            break;
        case GTEND_CD_REQ_STOP:
            if (state == GTEND_CD_READ_READING) {
                state = GTEND_CD_READ_PAUSE_STOP;
            } else {
                state = GTEND_CD_READ_FINISH_IDLE;
            }
            break;
        }
    }
    switch (state) {
    case GTEND_CD_READ_FINISH_IDLE: state = cd_read_finish_idle(); break;
    case GTEND_CD_READ_SEEK: state = cd_read_seek(); break;
    case GTEND_CD_READ_SET_MODE:
        g_gtend_cd_mode_param[0] = CdlModeSpeed | CdlModeSize1;
        CdControlF(CdlSetmode, g_gtend_cd_mode_param);
        state = GTEND_CD_READ_START;
        break;
    case GTEND_CD_READ_START:
        CdReadyCallback((CdlCB)cd_read_ready_callback);
        CdControlF(CdlReadN, 0);
        state = GTEND_CD_READ_WAIT_ACK;
        break;
    case GTEND_CD_READ_WAIT_ACK: state = GTEND_CD_READ_READING; break;
    case GTEND_CD_READ_PAUSE_SEEK: state = cd_read_stop_to_reseek(); break;
    case GTEND_CD_READ_PAUSE_STOP: state = cd_read_stop_to_idle(); break;
    }
    g_gtend_cd_cmd_state = state;
}

static void cd_read_ready_callback(unsigned char intr, int *result)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_intr = intr;
    status = *result;
    req = g_gtend_cd_pending_req;
    g_gtend_cd_last_result = status;
    if (intr != CdlDataReady) {
        cd_read_disk_error(intr, status);
        return;
    }
    switch (req) {
    case GTEND_CD_REQ_RESEEK: cd_read_stop_to_reseek(); return;
    case GTEND_CD_REQ_STOP: cd_read_stop_to_idle(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtend_cd_read_lba;
    if (pos != CdPosToInt((CdlLOC *)buf)) {
        g_gtend_cd_error_code = 3;
        cd_read_stop_to_reseek();
        return;
    }
    pos++;
    g_gtend_cd_read_lba = pos;
    if (g_gtend_cd_sector_callback() != 0) {
        cd_read_stop_to_idle();
    }
}

int cd_read_default_sector_cb(void)
{
    unsigned int rem = g_gtend_cd_read_remain;
    char *dst = g_gtend_cd_read_dst_ptr;
    unsigned int n = 2048;

    if (rem < 2048) {
        n = (rem + 3) & -4;
    }
    CdGetSector(dst, n >> 2);
    dst += n;
    rem -= n;
    g_gtend_cd_read_dst_ptr = dst;
    g_gtend_cd_read_remain = rem;
    return rem == 0;
}

int cd_read_can_start(int cmd_state)
{
    int can_start;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        can_start = 1;
    } else {
        can_start = 0;
    }
    return can_start;
}

void cd_read_start(int lba)
{
    if (cd_probe_poll() != 0) {
        g_gtend_cd_error_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_read_can_start(g_gtend_cd_cmd_state) != 0) {
        int req = 1;
        g_gtend_cd_read_lba = lba;
        if (g_gtend_cd_cmd_state == 0) {
            CdSyncCallback(cd_read_sync_callback);
            CdReadyCallback(0);
            cd_read_seek();
            req = 0;
        }
        g_gtend_cd_pending_req = req;
    } else {
        g_gtend_cd_error_code = 1;
    }
    ExitCriticalSection();
}
