#include "iso9660.h"
#include "gt_crt.h"
#include <sys/types.h>
#include <libcd.h>
#include "boot_internal.h"
#include <strings.h>
#include <libapi.h>

/* Reads the disc's table of contents one command at a time: CdlGetTN, CdlGetTD for
   each track and the lead-out, then a seek and read of the first sector. */

/* Entry 0 holds CdlGetTN's first and last track; entry n holds track n's start
   as CdlGetTD answers it, and the entry after the last track the lead-out. BCD. */
#include "cd_toc.h"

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

extern unsigned char g_boot_cd_intr_status;
extern unsigned char g_boot_cd_err_code;
extern unsigned char g_boot_cd_io_state;
extern unsigned char g_boot_cd_init_phase;
extern unsigned char g_boot_cd_disc_type;
unsigned char g_boot_cd_toc_track = 0;    /* BCD track for CdlGetTD; 0: the lead-out */
int g_boot_cd_toc_mode = 0;                /* CdlSetmode parameter */
int g_boot_cd_toc_loc = 0x200;             /* CdlSetloc parameter: 00:02:00, the first sector */
extern int g_boot_cd_result;
extern struct Toc g_boot_cd_toc_entries[104];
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

/* ISO 9660 volume descriptor types and PVD root directory record offset. */
#define ISO_VD_PRIMARY          1
#define ISO_VD_TERMINATOR       255
#define ISO_PVD_ROOT_REC_OFFSET 156

/* Directory walker callback states. */
enum IsoDirWalkState {
    ISO_DIR_IDLE = 0,
    ISO_DIR_READ_PVD = 1,
    ISO_DIR_WALK_PATH = 2
};
extern unsigned char g_boot_cd_sector_buf[0x800];
extern char g_boot_cd_dir_path_buf[0x7c];
static int g_boot_cd_dir_lba = -1;
static char *g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
void *g_boot_cd_root_dir_buf = 0;
static void *g_boot_cd_dir_read_buf = 0;
static signed char g_boot_cd_dir_walk_state = 0;
int cd_set_sector_handler(int handler);
void iso_dir_reset(void);
void *iso_dir_find_entry(char *, int, unsigned char *);
void cd_read_lba(int lba);

static int iso_dir_sector_cb(void)
{
    char name[128];
    void *buf;
    int ret;
    int state;
    unsigned char *ent;

    buf = g_boot_cd_dir_read_buf;
    g_boot_cd_dir_lba = g_boot_cd_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_boot_cd_dir_walk_state;
    switch (state) {
    case ISO_DIR_READ_PVD:
        {
            unsigned char *p = g_boot_cd_sector_buf;
            int type = p[0];
            if (type == ISO_VD_TERMINATOR || strncmp((const char *)(p + 1), "CD001", 5) != 0) {
                iso_dir_reset();
                state = ISO_DIR_IDLE;
                ret = 1;
            } else {
                if (type == ISO_VD_PRIMARY) {
                    int lba = ((const DirRec *)(p + ISO_PVD_ROOT_REC_OFFSET))->lba;
                    ent = g_boot_cd_root_dir_buf;
                    g_boot_cd_lba = lba;
                    __asm__ volatile("" : : : "memory");
                    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
                    state = ISO_DIR_WALK_PATH;
                    if (ent != 0) {
                        g_boot_cd_dir_read_buf = ent;
                    }
                }
            }
        }
        break;
    case ISO_DIR_WALK_PATH:
        {
            char *src = g_boot_cd_dir_path_cursor;
            if (*src != 0) {
                char *dst = name;
                char c;
                while ((c = *src) != 0) {
                    src++;
                    if (c == '/') {
                        break;
                    }
                    *dst++ = c;
                }
                g_boot_cd_dir_path_cursor = src;
                *dst = 0;
                ent = iso_dir_find_entry(name, 1, buf);
                if (ent != 0) {
                    g_boot_cd_lba = ((const DirRec *)ent)->lba;
                    /* kept: orders independent global stores in GCC 2.7.2 */
                    __asm__ volatile("" : : : "memory");
                    g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
                    break;
                }
            }
        }
    default:
        state = ISO_DIR_IDLE;
        ret = 1;
        break;
    }
    g_boot_cd_dir_walk_state = state;
    return ret;
}

void iso_dir_reset(void)
{
    g_boot_cd_dir_walk_state = ISO_DIR_IDLE;
    g_boot_cd_dir_lba = -1;
    g_boot_cd_dir_path_buf[0] = 0;
}

void iso_dir_start(void)
{
    g_boot_cd_dir_walk_state = ISO_DIR_READ_PVD;
    g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
    cd_set_sector_handler((int)iso_dir_sector_cb);
    cd_read_lba(0x10);
}
extern char g_boot_cd_dir_path_buf[];

int iso_dir_cache_lookup(char *dir_path)
{
    if (strcmp(g_boot_cd_dir_path_buf, dir_path) == 0 || (*dir_path == 0 && g_boot_cd_root_dir_buf != 0)) {
        return g_boot_cd_dir_lba;
    }
    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf + 1;
    crt_strcpy(g_boot_cd_dir_path_buf, dir_path);
    return -1;
}

extern unsigned char g_boot_cd_sector_buf[];

void *iso_dir_find_entry(char *name, int is_dir, unsigned char *dir)
{
    char buf[128];
    int i;
    int len;
    int c;
    unsigned char *end;
    unsigned char *cur;
    int rec_len;
    unsigned char *next;

    c = name[0];
    i = 0;
    while (c != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        buf[i] = c;
        i++;
        c = name[i];
    }
    if (is_dir != 0) {
        buf[i] = 0;
        len = i;
    } else {
        len = i + 2;
        buf[i] = ';';
        buf[i + 1] = '1';
        buf[i + 2] = 0;
    }
    if (dir == 0) {
        dir = g_boot_cd_sector_buf;
    }
    cur = dir;
    end = cur + 2048;
    while (1) {
        rec_len = cur[0];
        next = cur + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (cur[32] == len && strncmp(buf, (const char *)(cur + 33), len) == 0) {
            return cur;
        }
        cur = next;
    }
    return 0;
}

int cd_set_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_boot_cd_io_state = 0;
    return 0;
}

void cd_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* CD: answers a disc-error interrupt, idling the drive if the lid is open, else stopping it. */


int cd_handle_error_boot(int intr, int status)
{
    int ret;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_boot_cd_err_code = 4;
            cd_reset_disc_state();
            ret = cd_set_idle();
        } else {
            g_boot_cd_err_code = 2;
            ret = cd_pause_to_stop_boot();
        }
    } else {
        ret = 5;
    }
    return ret;
}

int cd_seek_sector_boot(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_boot_cd_lba;
    *(char *)&g_boot_cd_err_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_boot_cd_io_state = 3;
    return 3;
}


int cd_pause_to_stop_boot(void)
{
    cd_pause();
    *(char *)&g_boot_cd_io_state = 1;
    return 1;
}


int cd_pause_to_seek_boot(void)
{
    cd_pause();
    *(char *)&g_boot_cd_io_state = 2;
    return 2;
}

/* Reads the disc from a sector on: seeks, sets the read mode and runs CdlReadN, checks each
   sector's position and hands it to the sector handler until the handler is done. */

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

extern unsigned char g_boot_cd_pending_cmd;
extern int g_boot_cd_setmode_param;
int cd_read_sector_default_boot(void);
int (*g_boot_cd_sector_cb)(void) = cd_read_sector_default_boot;
extern unsigned int g_boot_cd_read_rem;
extern int g_boot_cd_lba;
extern char *g_boot_cd_read_dst;
int cd_toc_step_boot(void);
int cd_set_idle(void);
int cd_handle_error_boot(int intr, int status);
int cd_seek_sector_boot(void);
int cd_pause_to_stop_boot(void);
int cd_pause_to_seek_boot(void);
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
            CdSyncCallback((CdlCB)cd_read_sync_cb_boot);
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

enum {
    BOOT_CD_STOP_STATE_IDLE = 0,
    BOOT_CD_STOP_STATE_READING = 6
};

enum {
    BOOT_CD_STOP_REQ_NONE = 0,
    BOOT_CD_STOP_REQ_STOP = 2
};

static void cd_read_stop(void)
{
    int state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&g_boot_cd_io_state;
    if (cd_state_can_read_boot(state) != 0) {
        pending = BOOT_CD_STOP_REQ_STOP;
        if (state == BOOT_CD_STOP_STATE_IDLE) {
            pending = BOOT_CD_STOP_REQ_NONE;
        } else if (state == BOOT_CD_STOP_STATE_READING) {
            cd_pause_to_stop_boot();
            pending = BOOT_CD_STOP_REQ_NONE;
        }
        g_boot_cd_pending_cmd = pending;
    }
    ExitCriticalSection();
}

/* Sets the destination and word-rounded length of the next read; returns its
   length in 2048-byte sectors. */

int cd_set_read_buf(char *buf, int len)
{
    int size;

    size = len + 3 & -4;
    g_boot_cd_read_rem = size;
    g_boot_cd_read_dst = buf;
    return (unsigned int)(size + 0x7ff) >> 0xb;
}
