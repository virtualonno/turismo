#include <sys/types.h>
#include <libcd.h>
#include <libapi.h>
#include "cd_toc.h"
#include "gtos_internal.h"

extern unsigned char disc_check_track;
extern unsigned char disc_check_mode;
extern unsigned char disc_check_loc;
extern struct Toc g_gtos_cd_toc_info[];
void disc_check_reset(void);
unsigned int int_to_bcd(unsigned int number);

enum {
    DISC_CHECK_STATE_IDLE = 0,
    DISC_CHECK_STATE_WAIT_SPIN = 1,
    DISC_CHECK_STATE_GET_TN = 2,
    DISC_CHECK_STATE_GET_TD = 3,
    DISC_CHECK_STATE_SETLOC = 4,
    DISC_CHECK_STATE_SETMODE = 5,
    DISC_CHECK_STATE_READ = 6,
    DISC_CHECK_STATE_PAUSE = 7
};

enum {
    DISC_CHECK_CMD_NOP = 27,
    DISC_CHECK_CMD_GET_TN = 28,
    DISC_CHECK_CMD_GET_TD = 29,
    DISC_CHECK_CMD_SETLOC = 30,
    DISC_CHECK_CMD_SETMODE = 31,
    DISC_CHECK_CMD_READ = 32,
    DISC_CHECK_CMD_PAUSE = 33
};

static void disc_check_sync_cb(unsigned char status, unsigned char *res)
{
    int state = disc_check_state;
    int r0;
    int cmd;

    cd_last_intr = status;
    r0 = *(int *)res;
    cmd = cd_pending_cmd;
    cd_pending_cmd = 0;
    g_gtos_cd_last_result_word = r0;
    if (r0 & 0x10) {
        disc_check_reset();
        return;
    }
    if (cmd == DISC_CHECK_CMD_NOP) {
        if (r0 & 2) {
            disc_check_state = DISC_CHECK_STATE_GET_TN;
        }
        return;
    }
    if (status == 2 || (status == 5 && cmd == DISC_CHECK_CMD_READ)) {
        switch (cmd) {
        case DISC_CHECK_CMD_NOP:
            state = DISC_CHECK_STATE_GET_TN;
            break;
        case DISC_CHECK_CMD_GET_TN:
            {
                unsigned char b = res[1];
                g_gtos_cd_toc_info[0].first = b;
                g_gtos_cd_toc_info[0].last = res[2];
                disc_check_track = b;
                state = DISC_CHECK_STATE_GET_TD;
            }
            break;
        case DISC_CHECK_CMD_GET_TD:
            {
                int t = disc_check_track;
                if (t == 0) {
                    t = bcd_to_int(g_gtos_cd_toc_info[0].last) + 1;
                    state = DISC_CHECK_STATE_SETLOC;
                } else {
                    int next;
                    t = bcd_to_int(t);
                    next = int_to_bcd(t + 1);
                    if (g_gtos_cd_toc_info[0].last < next) {
                        next = 0;
                    }
                    disc_check_track = next;
                }
                g_gtos_cd_toc_info[t].first = res[1];
                g_gtos_cd_toc_info[t].last = res[2];
            }
            break;
        case DISC_CHECK_CMD_SETLOC:
            state = DISC_CHECK_STATE_SETMODE;
            break;
        case DISC_CHECK_CMD_SETMODE:
            state = DISC_CHECK_STATE_READ;
            break;
        case DISC_CHECK_CMD_READ:
            {
                int v = 1;
                if ((r0 & 0x4001) != 0x4001) {
                    v = 2;
                }
                disc_check_result = v;
                state = DISC_CHECK_STATE_PAUSE;
            }
            break;
        case DISC_CHECK_CMD_PAUSE:
            g_gtos_cd_drive_ready_state = 0;
            state = DISC_CHECK_STATE_IDLE;
            break;
        }
        disc_check_state = state;
    }
}

int disc_check_step(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = cd_pending_cmd;
    state = disc_check_state;
    if (c == 0) {
        int n;
        switch (state) {
        case DISC_CHECK_STATE_WAIT_SPIN: c = 1; n = DISC_CHECK_CMD_NOP; break;
        case DISC_CHECK_STATE_GET_TN: c = 19; n = DISC_CHECK_CMD_GET_TN; break;
        case DISC_CHECK_STATE_GET_TD: c = 20; arg = &disc_check_track; n = DISC_CHECK_CMD_GET_TD; break;
        case DISC_CHECK_STATE_SETLOC: c = 2; arg = &disc_check_loc; n = DISC_CHECK_CMD_SETLOC; break;
        case DISC_CHECK_STATE_SETMODE: c = 14; arg = &disc_check_mode; n = DISC_CHECK_CMD_SETMODE; break;
        case DISC_CHECK_STATE_READ: c = 6; n = DISC_CHECK_CMD_READ; break;
        case DISC_CHECK_STATE_PAUSE: c = 9; n = DISC_CHECK_CMD_PAUSE; break;
        default: ExitCriticalSection();
        return state;
        }
        cd_pending_cmd = n;
        CdSyncCallback(disc_check_sync_cb);
        CdReadyCallback(0);
        cd_send_cmd((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}
