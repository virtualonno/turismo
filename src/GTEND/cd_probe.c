#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include <libetc.h>
#include "cd_toc.h"
#include "gtend_internal.h"

enum {
    GTEND_CD_PROBE_DONE = 0,
    GTEND_CD_PROBE_WAIT_MOTOR = 1,
    GTEND_CD_PROBE_GET_TN = 2,
    GTEND_CD_PROBE_GET_TD = 3,
    GTEND_CD_PROBE_SET_LOC = 4,
    GTEND_CD_PROBE_SET_MODE = 5,
    GTEND_CD_PROBE_READ_CHECK = 6,
    GTEND_CD_PROBE_PAUSE = 7
};

enum {
    GTEND_CD_PROBE_OP_IDLE = 0,
    GTEND_CD_PROBE_OP_NOP = 27,
    GTEND_CD_PROBE_OP_GET_TN = 28,
    GTEND_CD_PROBE_OP_GET_TD = 29,
    GTEND_CD_PROBE_OP_SET_LOC = 30,
    GTEND_CD_PROBE_OP_SET_MODE = 31,
    GTEND_CD_PROBE_OP_READ_N = 32,
    GTEND_CD_PROBE_OP_PAUSE = 33
};

extern unsigned char g_gtend_cd_toc_track_bcd;
extern unsigned char g_gtend_cd_probe_mode_arg;
extern unsigned char k_gtend_cd_probe_loc;
extern struct Toc g_gtend_cd_toc_entries[104];

static void cd_probe_sync_callback(unsigned char status, unsigned char *res)
{
    int state = g_gtend_cd_probe_phase;
    int r0;
    int cmd;

    cd_intr = status;
    r0 = *(int *)res;
    cmd = g_gtend_cd_cmd_state;
    g_gtend_cd_cmd_state = GTEND_CD_PROBE_OP_IDLE;
    g_gtend_cd_last_result = r0;
    if (r0 & CdlStatShellOpen) {
        cd_on_shell_open();
        return;
    }
    if (cmd == GTEND_CD_PROBE_OP_NOP) {
        if (r0 & CdlStatStandby) {
            g_gtend_cd_probe_phase = GTEND_CD_PROBE_GET_TN;
        }
        return;
    }
    if (status == CdlComplete || (status == CdlDiskError && cmd == GTEND_CD_PROBE_OP_READ_N)) {
        switch (cmd) {
        case GTEND_CD_PROBE_OP_NOP:
            state = GTEND_CD_PROBE_GET_TN;
            break;
        case GTEND_CD_PROBE_OP_GET_TN:
            {
                unsigned char b = res[1];
                g_gtend_cd_toc_entries[0].first = b;
                g_gtend_cd_toc_entries[0].last = res[2];
                g_gtend_cd_toc_track_bcd = b;
                state = GTEND_CD_PROBE_GET_TD;
            }
            break;
        case GTEND_CD_PROBE_OP_GET_TD:
            {
                int t = g_gtend_cd_toc_track_bcd;
                if (t == 0) {
                    t = bcd_to_int(g_gtend_cd_toc_entries[0].last) + 1;
                    state = GTEND_CD_PROBE_SET_LOC;
                } else {
                    int next;
                    t = bcd_to_int(t);
                    next = int_to_bcd(t + 1);
                    if (g_gtend_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_gtend_cd_toc_track_bcd = next;
                }
                g_gtend_cd_toc_entries[t].first = res[1];
                g_gtend_cd_toc_entries[t].last = res[2];
            }
            break;
        case GTEND_CD_PROBE_OP_SET_LOC:
            state = GTEND_CD_PROBE_SET_MODE;
            break;
        case GTEND_CD_PROBE_OP_SET_MODE:
            state = GTEND_CD_PROBE_READ_CHECK;
            break;
        case GTEND_CD_PROBE_OP_READ_N:
            {
                int v = 1;
                if ((r0 & 0x4001) != 0x4001) {
                    v = 2;
                }
                g_gtend_cd_disc_type = v;
                state = GTEND_CD_PROBE_PAUSE;
            }
            break;
        case GTEND_CD_PROBE_OP_PAUSE:
            g_gtend_cd_error_code = 0;
            state = GTEND_CD_PROBE_DONE;
            break;
        }
        g_gtend_cd_probe_phase = state;
    }
}

int cd_poll_disc_ready(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtend_cd_cmd_state;
    state = g_gtend_cd_probe_phase;
    if (c == GTEND_CD_PROBE_OP_IDLE) {
        int n;
        switch (state) {
        case GTEND_CD_PROBE_WAIT_MOTOR: c = CdlNop; n = GTEND_CD_PROBE_OP_NOP; break;
        case GTEND_CD_PROBE_GET_TN: c = CdlGetTN; n = GTEND_CD_PROBE_OP_GET_TN; break;
        case GTEND_CD_PROBE_GET_TD: c = CdlGetTD; arg = &g_gtend_cd_toc_track_bcd; n = GTEND_CD_PROBE_OP_GET_TD; break;
        case GTEND_CD_PROBE_SET_LOC: c = CdlSetloc; arg = &k_gtend_cd_probe_loc; n = GTEND_CD_PROBE_OP_SET_LOC; break;
        case GTEND_CD_PROBE_SET_MODE: c = CdlSetmode; arg = &g_gtend_cd_probe_mode_arg; n = GTEND_CD_PROBE_OP_SET_MODE; break;
        case GTEND_CD_PROBE_READ_CHECK: c = CdlReadN; n = GTEND_CD_PROBE_OP_READ_N; break;
        case GTEND_CD_PROBE_PAUSE: c = CdlPause; n = GTEND_CD_PROBE_OP_PAUSE; break;
        default: ExitCriticalSection();
        return state;
        }
        g_gtend_cd_cmd_state = n;
        CdSyncCallback((CdlCB)cd_probe_sync_callback);
        CdReadyCallback(0);
        cd_issue_cmd((unsigned char)c, (int)arg);
    }
ExitCriticalSection();
    return state;
}

asm("\t.rdata\n\t.word\t0\n");
asm("\t.text\n");

extern unsigned char g_gtend_cd_mode_param[];

void cd_set_speed_mode(unsigned char mode)
{
    unsigned char old = g_gtend_cd_mode_param[0];

    g_gtend_cd_mode_param[0] = mode;
    if ((old ^ mode) & 0x80) {
        CdControl(0xe, g_gtend_cd_mode_param, 0);
        VSync(0);
        VSync(3);
    }
}
