/* Reads the disc's table of contents one command at a time: CdlGetTN, CdlGetTD for
   each track and the lead-out, then a seek and read of the first sector. */

/* Entry 0 holds CdlGetTN's first and last track; entry n holds track n's start
   as CdlGetTD answers it, and the entry after the last track the lead-out. BCD. */
#include <sys/types.h>
#include <libcd.h>
#include <libapi.h>

enum {
    BOOT_CD_TOC_DONE = 0,
    BOOT_CD_TOC_WAIT_MOTOR = 1,
    BOOT_CD_TOC_GET_TN = 2,
    BOOT_CD_TOC_GET_TD = 3,
    BOOT_CD_TOC_SET_LOC = 4,
    BOOT_CD_TOC_SET_MODE = 5,
    BOOT_CD_TOC_READ_CHECK = 6,
    BOOT_CD_TOC_PAUSE = 7
};

enum {
    BOOT_CD_TOC_OP_IDLE = 0,
    BOOT_CD_TOC_OP_NOP = 27,
    BOOT_CD_TOC_OP_GET_TN = 28,
    BOOT_CD_TOC_OP_GET_TD = 29,
    BOOT_CD_TOC_OP_SET_LOC = 30,
    BOOT_CD_TOC_OP_SET_MODE = 31,
    BOOT_CD_TOC_OP_READ_N = 32,
    BOOT_CD_TOC_OP_PAUSE = 33
};

struct CdTocEntry {
    unsigned char first;    /* entry 0: first track; else minute */
    unsigned char last;     /* entry 0: last track; else second */
};

extern unsigned char g_boot_cd_intr_status;
extern unsigned char g_boot_cd_err_code;
extern unsigned char g_boot_cd_io_state;
extern unsigned char g_boot_cd_init_phase;
extern unsigned char g_boot_cd_disc_type;
unsigned char g_boot_cd_toc_track = 0;    /* BCD track for CdlGetTD; 0: the lead-out */
int g_boot_cd_toc_mode = 0;                /* CdlSetmode parameter */
int g_boot_cd_toc_loc = 0x200;             /* CdlSetloc parameter: 00:02:00, the first sector */
extern int g_boot_cd_result;
extern struct CdTocEntry g_boot_cd_toc_entries[104];
int cd_reset_disc_state(void);
unsigned int bcd_to_uint(unsigned int bcd);
unsigned int uint_to_bcd(unsigned int value);
void cd_issue_cmd(int com, int param);

static void cd_toc_sync_cb(unsigned char status, unsigned char *res)
{
    int state = g_boot_cd_init_phase;
    int result;
    int cmd;

    g_boot_cd_intr_status = status;
    result = *(int *)res;
    cmd = g_boot_cd_io_state;
    g_boot_cd_io_state = BOOT_CD_TOC_OP_IDLE;
    g_boot_cd_result = result;
    if (result & CdlStatShellOpen) {
        cd_reset_disc_state();
        return;
    }
    if (cmd == BOOT_CD_TOC_OP_NOP) {
        if (result & CdlStatStandby) {
            g_boot_cd_init_phase = BOOT_CD_TOC_GET_TN;
        }
        return;
    }
    if (status == CdlComplete || (status == CdlDiskError && cmd == BOOT_CD_TOC_OP_READ_N)) {
        switch (cmd) {
        case BOOT_CD_TOC_OP_NOP:
            state = BOOT_CD_TOC_GET_TN;
            break;
        case BOOT_CD_TOC_OP_GET_TN:
            {
                unsigned char first = res[1];
                g_boot_cd_toc_entries[0].first = first;
                g_boot_cd_toc_entries[0].last = res[2];
                g_boot_cd_toc_track = first;
                state = BOOT_CD_TOC_GET_TD;
            }
            break;
        case BOOT_CD_TOC_OP_GET_TD:
            {
                int track = g_boot_cd_toc_track;
                if (track == 0) {
                    track = bcd_to_uint(g_boot_cd_toc_entries[0].last) + 1;
                    state = BOOT_CD_TOC_SET_LOC;
                } else {
                    int next;
                    track = bcd_to_uint(track);
                    next = uint_to_bcd(track + 1);
                    if (g_boot_cd_toc_entries[0].last < next) {
                        next = 0;
                    }
                    g_boot_cd_toc_track = next;
                }
                g_boot_cd_toc_entries[track].first = res[1];
                g_boot_cd_toc_entries[track].last = res[2];
            }
            break;
        case BOOT_CD_TOC_OP_SET_LOC:
            state = BOOT_CD_TOC_SET_MODE;
            break;
        case BOOT_CD_TOC_OP_SET_MODE:
            state = BOOT_CD_TOC_READ_CHECK;
            break;
        case BOOT_CD_TOC_OP_READ_N:
            {
                int type = 1;
                if ((result & 0x4001) != 0x4001) {
                    type = 2;
                }
                g_boot_cd_disc_type = type;
                state = BOOT_CD_TOC_PAUSE;
            }
            break;
        case BOOT_CD_TOC_OP_PAUSE:
            g_boot_cd_err_code = 0;
            state = BOOT_CD_TOC_DONE;
            break;
        }
        g_boot_cd_init_phase = state;
    }
}

int cd_toc_step_boot(void)
{
    void *param = 0;
    int com;
    int state;

    EnterCriticalSection();
    com = g_boot_cd_io_state;
    state = g_boot_cd_init_phase;
    if (com == BOOT_CD_TOC_OP_IDLE) {
        int op;
        switch (state) {
        case BOOT_CD_TOC_WAIT_MOTOR:
            com = CdlNop;
            op = BOOT_CD_TOC_OP_NOP;
            break;
        case BOOT_CD_TOC_GET_TN:
            com = CdlGetTN;
            op = BOOT_CD_TOC_OP_GET_TN;
            break;
        case BOOT_CD_TOC_GET_TD:
            com = CdlGetTD;
            param = &g_boot_cd_toc_track;
            op = BOOT_CD_TOC_OP_GET_TD;
            break;
        case BOOT_CD_TOC_SET_LOC:
            com = CdlSetloc;
            param = &g_boot_cd_toc_loc;
            op = BOOT_CD_TOC_OP_SET_LOC;
            break;
        case BOOT_CD_TOC_SET_MODE:
            com = CdlSetmode;
            param = &g_boot_cd_toc_mode;
            op = BOOT_CD_TOC_OP_SET_MODE;
            break;
        case BOOT_CD_TOC_READ_CHECK:
            com = CdlReadN;
            op = BOOT_CD_TOC_OP_READ_N;
            break;
        case BOOT_CD_TOC_PAUSE:
            com = CdlPause;
            op = BOOT_CD_TOC_OP_PAUSE;
            break;
        default:
            ExitCriticalSection();
            return state;
        }
        g_boot_cd_io_state = op;
        CdSyncCallback((CdlCB)cd_toc_sync_cb);
        CdReadyCallback(0);
        cd_issue_cmd((unsigned char)com, (int)param);
    }
ExitCriticalSection();
    return state;
}

asm("\t.rdata\n\t.word\t0\n");
