#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "cd_directory.h"
#include "cd_read_async.h"
#include "cd_toc.h"
#include "psx_hw.h"
#include "gtmenu_internal.h"

/* CD sync callback while idle: keeps the interrupt and status, and runs the
   lid-open handling when the status shows the shell open. */


void cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_gtmenu_cd_last_intr_status = intr;
    status = *result;
    g_gtmenu_cd_last_status_word = status;
    if (status & CdlStatShellOpen) {
        cd_on_lid_open();
    }
}

extern unsigned char g_gtmenu_cd_error_state;
extern unsigned char g_gtmenu_cd_probe_fsm_state;
extern unsigned char g_gtmenu_cd_disc_ready_state;
extern unsigned char g_gtmenu_cd_mode_param[];
enum {
    CD_LID_PROBE_START = 1
};

void cd_on_lid_open(void)
{
    g_gtmenu_cd_error_state = 4;
    g_gtmenu_cd_mode_param[0] = 0;
    g_gtmenu_cd_probe_fsm_state = CD_LID_PROBE_START;
    g_gtmenu_cd_disc_ready_state = 0;
    cd_dir_reset();
}

extern unsigned char g_gtmenu_cd_last_intr_status;
extern unsigned char g_gtmenu_cd_active_op;
unsigned char g_gtmenu_cd_toc_cur_track_bcd = 0;
int g_gtmenu_cd_setmode_arg = 0;
int g_gtmenu_cd_seek_loc_arg = 0x200;
char k_gtmenu_carinf_filename[12] = "carinf.file";
extern int g_gtmenu_cd_last_status_word;
extern struct Toc g_gtmenu_cd_toc_entries[104];
void cd_send_cmd_async(int com, u_char *param);

enum {
    CD_PROBE_OP_NONE = 0,
    CD_PROBE_OP_NOP = 27,
    CD_PROBE_OP_GETTN = 28,
    CD_PROBE_OP_GETTD = 29,
    CD_PROBE_OP_SETLOC = 30,
    CD_PROBE_OP_SETMODE = 31,
    CD_PROBE_OP_READN = 32,
    CD_PROBE_OP_PAUSE = 33
};

enum {
    CD_PROBE_IDLE = 0,
    CD_PROBE_WAIT_SPINUP = 1,
    CD_PROBE_READ_TN = 2,
    CD_PROBE_READ_TD = 3,
    CD_PROBE_SET_LOC = 4,
    CD_PROBE_SET_MODE = 5,
    CD_PROBE_TEST_READ = 6,
    CD_PROBE_PAUSE = 7
};

static void cd_toc_sync_cb(unsigned char status, unsigned char *res)
{
    int state = g_gtmenu_cd_probe_fsm_state;
    int r0;
    int cmd;

    g_gtmenu_cd_last_intr_status = status;
    r0 = *(int *)res;
    cmd = g_gtmenu_cd_active_op;
    g_gtmenu_cd_active_op = CD_PROBE_OP_NONE;
    g_gtmenu_cd_last_status_word = r0;
    if (r0 & 0x10) {
        cd_on_lid_open();
        return;
    }
    if (cmd == CD_PROBE_OP_NOP) {
        if (r0 & 2) {
            g_gtmenu_cd_probe_fsm_state = CD_PROBE_READ_TN;
        }
        return;
    }
    if (status == 2 || (status == 5 && cmd == CD_PROBE_OP_READN)) {
        switch (cmd) {
        case CD_PROBE_OP_NOP:
            state = CD_PROBE_READ_TN;
            break;
        case CD_PROBE_OP_GETTN:
            {
                unsigned char b = res[1];
                g_gtmenu_cd_toc_entries[0].first = b;
                g_gtmenu_cd_toc_entries[0].last = res[2];
                g_gtmenu_cd_toc_cur_track_bcd = b;
                state = CD_PROBE_READ_TD;
            }
            break;
        case CD_PROBE_OP_GETTD:
            {
                int t = g_gtmenu_cd_toc_cur_track_bcd;
                if (t == 0) {
                    t = bcd_to_uint(g_gtmenu_cd_toc_entries[0].last) + 1;
                    state = CD_PROBE_SET_LOC;
                } else {
                    int next;
                    t = bcd_to_uint(t);
                    next = uint_to_bcd(t + 1);
                    if (g_gtmenu_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_gtmenu_cd_toc_cur_track_bcd = next;
                }
                g_gtmenu_cd_toc_entries[t].first = res[1];
                g_gtmenu_cd_toc_entries[t].last = res[2];
            }
            break;
        case CD_PROBE_OP_SETLOC:
            state = CD_PROBE_SET_MODE;
            break;
        case CD_PROBE_OP_SETMODE:
            state = CD_PROBE_TEST_READ;
            break;
        case CD_PROBE_OP_READN:
            {
                int v = 1;
                if ((r0 & 0x4001) != 0x4001) {
                    v = 2;
                }
                g_gtmenu_cd_disc_ready_state = v;
                state = CD_PROBE_PAUSE;
            }
            break;
        case CD_PROBE_OP_PAUSE:
            g_gtmenu_cd_error_state = 0;
            state = CD_PROBE_IDLE;
            break;
        }
        g_gtmenu_cd_probe_fsm_state = state;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");

int cd_check_disc_ready(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtmenu_cd_active_op;
    state = g_gtmenu_cd_probe_fsm_state;
    if (c == CD_PROBE_OP_NONE) {
        int n;
        switch (state) {
        case CD_PROBE_WAIT_SPINUP:
            c = CdlNop;
            n = CD_PROBE_OP_NOP;
            break;
        case CD_PROBE_READ_TN:
            c = CdlGetTN;
            n = CD_PROBE_OP_GETTN;
            break;
        case CD_PROBE_READ_TD:
            c = CdlGetTD;
            arg = &g_gtmenu_cd_toc_cur_track_bcd;
            n = CD_PROBE_OP_GETTD;
            break;
        case CD_PROBE_SET_LOC:
            c = CdlSetloc;
            arg = &g_gtmenu_cd_seek_loc_arg;
            n = CD_PROBE_OP_SETLOC;
            break;
        case CD_PROBE_SET_MODE:
            c = CdlSetmode;
            arg = &g_gtmenu_cd_setmode_arg;
            n = CD_PROBE_OP_SETMODE;
            break;
        case CD_PROBE_TEST_READ:
            c = CdlReadN;
            n = CD_PROBE_OP_READN;
            break;
        case CD_PROBE_PAUSE:
            c = CdlPause;
            n = CD_PROBE_OP_PAUSE;
            break;
        default:
            ExitCriticalSection();
            return state;
        }
        g_gtmenu_cd_active_op = n;
        CdSyncCallback(cd_toc_sync_cb);
        CdReadyCallback(0);
        cd_send_cmd_async((unsigned char)c, arg);
    }
ExitCriticalSection();
    return state;
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");

int cd_is_idle_gtmenu(void)
{
    return (unsigned char)(*(ISR_VOLATILE unsigned char *)&g_gtmenu_cd_active_op == 0);
}
/* Start reading size bytes from a disc sector into dst. */

void cd_begin_read_sectors(void *dst, int sector, int size)
{
    cd_set_read_buffer(dst, size);
    cd_read_start_lba(sector);
}


int cd_read_wait(void)
{
    do {
    } while (cd_is_idle_gtmenu() == 0);
    return g_gtmenu_cd_error_state;
}
