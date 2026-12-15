#include "psx_hw.h"
#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "cd_toc.h"
#include "gt_crt.h"
#include "xa_stream.h"
#include "gtmain_internal.h"

void cd_reset_disc_state(void);

void cd_default_sync_cb(int intr_status, int cd_result)
{
    cd_last_intr = intr_status;
    cd_result = *(int *)cd_result;
    g_gtmain_cd_last_status = cd_result;
    cd_result = cd_result & 0x10;
    if (cd_result != 0) {
        cd_reset_disc_state();
    }
}

void xa_set_cd_volume_shift(int shift)
{
    short *spu;
    int v;

    v = g_gtmain_spu_cd_volume;
    /* kept: under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns). */
    do {
        spu = (short *)SPU_REG_BASE;
    } while (0);
    v >>= shift;
    spu[SPU_REG_CDVOL_L] = v;
    spu[SPU_REG_CDVOL_R] = v;
}

void iso_dir_cache_reset(void);

void cd_reset_disc_state(void)
{
    *(char *)&g_gtmain_cd_status_code = 4;
    cd_mode[0] = 0;
    *(char *)&g_gtmain_cd_toc_init_state = 1;
    *(char *)&g_gtmain_cd_disc_type = 0;
    iso_dir_cache_reset();
}

extern struct Toc g_gtmain_cd_toc_table[];
unsigned int bcd_to_uint(unsigned int bcd);
unsigned int uint_to_bcd(unsigned int value);

enum {
    CD_TOC_READY = 0,
    CD_TOC_NOP = 1,
    CD_TOC_GET_TN = 2,
    CD_TOC_GET_TD = 3,
    CD_TOC_SETLOC = 4,
    CD_TOC_SETMODE = 5,
    CD_TOC_PROBE_READ = 6,
    CD_TOC_PAUSE = 7
};

enum {
    CD_CMD_IDLE = 0,
    CD_CMD_TOC_NOP = 27,
    CD_CMD_TOC_GET_TN = 28,
    CD_CMD_TOC_GET_TD = 29,
    CD_CMD_TOC_SETLOC = 30,
    CD_CMD_TOC_SETMODE = 31,
    CD_CMD_TOC_PROBE_READ = 32,
    CD_CMD_TOC_PAUSE = 33
};

static void cd_toc_sync_cb_gtmain(unsigned char status, unsigned char *res)
{
    int state = g_gtmain_cd_toc_init_state;
    int r0;
    int cmd;

    cd_last_intr = status;
    r0 = *(int *)res;
    cmd = g_gtmain_cd_active_cmd_state;
    g_gtmain_cd_active_cmd_state = CD_CMD_IDLE;
    g_gtmain_cd_last_status = r0;
    if (r0 & 0x10) {
        cd_reset_disc_state();
        return;
    }
    if (cmd == CD_CMD_TOC_NOP) {
        if (r0 & 2) {
            g_gtmain_cd_toc_init_state = CD_TOC_GET_TN;
        }
        return;
    }
    if (status == CdlComplete || (status == CdlDiskError && cmd == CD_CMD_TOC_PROBE_READ)) {
        switch (cmd) {
        case CD_CMD_TOC_NOP:
            state = CD_TOC_GET_TN;
            break;
        case CD_CMD_TOC_GET_TN:
            {
                unsigned char b = res[1];
                g_gtmain_cd_toc_table[0].first = b;
                g_gtmain_cd_toc_table[0].last = res[2];
                g_gtmain_cd_toc_track_arg[0] = b;
                state = CD_TOC_GET_TD;
            }
            break;
        case CD_CMD_TOC_GET_TD:
            {
                int t = g_gtmain_cd_toc_track_arg[0];
                if (t == 0) {
                    t = bcd_to_uint(g_gtmain_cd_toc_table[0].last) + 1;
                    state = CD_TOC_SETLOC;
                } else {
                    int next;
                    t = bcd_to_uint(t);
                    next = uint_to_bcd(t + 1);
                    if (g_gtmain_cd_toc_table[0].last < next) {
                        next = 0;
                    }
                    g_gtmain_cd_toc_track_arg[0] = next;
                }
                g_gtmain_cd_toc_table[t].first = res[1];
                g_gtmain_cd_toc_table[t].last = res[2];
            }
            break;
        case CD_CMD_TOC_SETLOC:
            state = CD_TOC_SETMODE;
            break;
        case CD_CMD_TOC_SETMODE:
            state = CD_TOC_PROBE_READ;
            break;
        case CD_CMD_TOC_PROBE_READ:
            {
                int v = 1;
                if ((r0 & 0x4001) != 0x4001) {
                    v = 2;
                }
                g_gtmain_cd_disc_type = v;
                state = CD_TOC_PAUSE;
            }
            break;
        case CD_CMD_TOC_PAUSE:
            g_gtmain_cd_status_code = 0;
            state = CD_TOC_READY;
            break;
        }
        g_gtmain_cd_toc_init_state = state;
    }
}

int cd_poll_disc_ready(void)
{
    void *arg = 0;
    int c;
    int state;

    EnterCriticalSection();
    c = g_gtmain_cd_active_cmd_state;
    state = g_gtmain_cd_toc_init_state;
    if (c == CD_CMD_IDLE) {
        int n;
        switch (state) {
        case CD_TOC_NOP: c = CdlNop; n = CD_CMD_TOC_NOP; break;
        case CD_TOC_GET_TN: c = CdlGetTN; n = CD_CMD_TOC_GET_TN; break;
        case CD_TOC_GET_TD: c = CdlGetTD; arg = g_gtmain_cd_toc_track_arg; n = CD_CMD_TOC_GET_TD; break;
        case CD_TOC_SETLOC: c = CdlSetloc; arg = &g_gtmain_cd_initial_msf_arg; n = CD_CMD_TOC_SETLOC; break;
        case CD_TOC_SETMODE: c = CdlSetmode; arg = &g_gtmain_cd_default_mode_arg; n = CD_CMD_TOC_SETMODE; break;
        case CD_TOC_PROBE_READ: c = CdlReadN; n = CD_CMD_TOC_PROBE_READ; break;
        case CD_TOC_PAUSE: c = CdlPause; n = CD_CMD_TOC_PAUSE; break;
        default: ExitCriticalSection();
        return state;
        }
        g_gtmain_cd_active_cmd_state = n;
        CdSyncCallback(cd_toc_sync_cb_gtmain);
        CdReadyCallback(0);
        cd_send_cmd((unsigned char)c, (unsigned char *)arg);
    }
ExitCriticalSection();
    return state;
}

int cd_check_xa_status(int issue_poll)
{
    int ret;

    if (cd_poll_disc_ready() != 0) {
        return 3;
    }

    ret = 2;
    EnterCriticalSection();
    switch (g_gtmain_cd_active_cmd_state) {
    case XA_IDLE:
        ret = 0;
        break;
    case XA_READING:
        if (issue_poll != 0) {
            g_gtmain_cd_active_cmd_state = XA_WAIT_GETLOC;
            CdControlF(0x10, 0);
        }
        ret = 1;
        break;
    }
    ExitCriticalSection();
    return ret;
}

/* XA streaming: the index of the track called NAME in the XA directory, or -1. */

int xa_find_track(char *name)
{
    int count;
    int idx;

    count = music_track_count();
    for (idx = 0; idx < count; idx++) {
        if (strcmp(name, music_track_name(idx)) == 0) {
            return idx;
        }
    }
    return -1;
}

/* XA streaming: the sector after a stream of SIZE bytes starting at sector START. */
int xa_end_sector(int start, int size)
{
    return start + ((unsigned int)(size + 0x7ff) >> 0xb);
}

/* XA streaming: the CD mode byte sent by CdlSetmode before the stream is read. */
extern u_char g_gtmain_xa_cd_mode;

void xa_set_mode(int mode)
{
    g_gtmain_xa_cd_mode = mode ^ 0x68;
}

/* XA streaming: the file and channel sent by CdlSetfilter before the stream is read. */
extern u_char g_gtmain_xa_filter_file;
extern u_char g_gtmain_xa_filter_channel;

void xa_set_filter(int file, int chan)
{
    g_gtmain_xa_filter_file = file;
    g_gtmain_xa_filter_channel = chan;
}
