#include <sys/types.h>
#include <libcd.h>
#include "gt_crt.h"
#include "gtos_internal.h"
#include "gtos_xa_stream_callbacks.h"
#include "xa_stream_control.h"

/* Music: the index of the track whose key is name; -1 when none has it. */

int music_track_index(char *name)
{
    int count;
    int i;

    count = music_track_count();
    for (i = 0; i < count; i++) {
        if (strcmp(name, music_track_key(i)) == 0) {
            return i;
        }
    }
    return -1;
}

/* The sector that follows size bytes read from sector lba (2048-byte sectors). */

int cd_lba_advance(int lba, int size)
{
    return lba + ((unsigned int)(size + 0x7ff) >> 11);
}

void xa_install_callbacks(void)
{
    *(char *)&g_cd_lz_abort = 0;
    CdSyncCallback((CdlCB)xa_stream_sync_cb);
    CdReadyCallback((CdlCB)xa_stream_ready_cb);
}

void cd_idle_sync_cb(unsigned char intr, int *result);
static int xa_stream_finish(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&cd_pending_cmd = 0;
    return 0;
}

void xa_mute_and_pause(void)
{
    spu_set_cd_volume(7);
    CdControlF(9, 0);
}

int xa_apply_filter(void)
{
    unsigned char file_num;
    unsigned char channel;
    char filter[2];

    file_num = *(unsigned char *)&g_gtos_xa_filter_file;
    channel = *(unsigned char *)&g_gtos_xa_filter_channel;
    filter[0] = file_num;
    filter[1] = channel;
    spu_set_cd_volume(0);
    CdControlF(0xd, (int)&filter);
    *(char *)&g_cd_lz_abort = 0;
    *(char *)&cd_pending_cmd = 0xb;
    return 0xb;
}

static int xa_pause_stop(void)
{
    xa_mute_and_pause();
    *(char *)&cd_pending_cmd = 9;
    return 9;
}

int xa_pause_loop(void)
{
    xa_mute_and_pause();
    *(char *)&cd_pending_cmd = 0xa;
    return 0xa;
}

int xa_check_end(void *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    unsigned char state;
    int done;

    pos = CdPosToInt(loc);
    mask = g_gtos_xa_interleave_mask;
    start = g_gtos_xa_start_lba;
    end = g_gtos_xa_track_end_lba;
    pos = (pos & ~mask) | (start & mask);
    g_gtos_xa_cur_lba = pos;
    {
        int r;
        if (pos < end) {
            r = 16;
            done = 0;
        } else {
            g_gtos_xa_cur_lba = start;
            if (g_gtos_xa_loop_enabled == 0) {
                r = xa_pause_stop();
            } else {
                r = xa_pause_loop();
            }
            done = 1;
        }
        state = r;
    }
    g_cd_lz_abort = done;
    cd_pending_cmd = state;
    return state;
}


static void xa_stream_on_error(unsigned char intr, int status)
{
    if (intr != 5) {
        return;
    }
    if (status & 0x10) {
        disc_check_reset();
        xa_stream_finish();
    } else if (status & 1) {
        if (cd_pending_cmd == 15) {
            cd_pending_cmd = 16;
        } else {
            xa_pause_stop();
        }
    }
}

enum {
    GTOS_XA_SYNC_FINISH = 9,
    GTOS_XA_SYNC_APPLY_FILTER = 10,
    GTOS_XA_SYNC_SET_MODE = 11,
    GTOS_XA_SYNC_SET_LOC = 12,
    GTOS_XA_SYNC_READ_S = 13,
    GTOS_XA_SYNC_WAIT_READ = 14,
    GTOS_XA_SYNC_CHECK_END = 15,
    GTOS_XA_SYNC_STREAMING = 16,
    GTOS_XA_SYNC_PAUSE_LOOP = 17,
    GTOS_XA_SYNC_PAUSE_STOP = 18
};

enum {
    GTOS_XA_SYNC_REQ_NONE = 0,
    GTOS_XA_SYNC_REQ_LOOP = 1,
    GTOS_XA_SYNC_REQ_STOP = 2
};


void xa_stream_sync_cb(unsigned char intr, int *result)
{
    unsigned char loc[4];
    int status;
    int state;
    int req;

    cd_last_intr = intr;
    status = *result;
    g_gtos_cd_last_result_word = status;
    if (intr != CdlComplete) {
        xa_stream_on_error(intr, status);
        return;
    }
    state = cd_pending_cmd;
    req = g_gtos_cd_subrequest_state;
    if (state != GTOS_XA_SYNC_WAIT_READ) {
        g_gtos_cd_subrequest_state = GTOS_XA_SYNC_REQ_NONE;
        switch (req) {
        case GTOS_XA_SYNC_REQ_LOOP:
            switch (state) {
            case GTOS_XA_SYNC_FINISH:
                state = GTOS_XA_SYNC_APPLY_FILTER;
                break;
            case GTOS_XA_SYNC_CHECK_END:
            case GTOS_XA_SYNC_STREAMING:
                state = GTOS_XA_SYNC_PAUSE_LOOP;
                break;
            }
            break;
        case GTOS_XA_SYNC_REQ_STOP:
            switch (state) {
            case GTOS_XA_SYNC_CHECK_END:
            case GTOS_XA_SYNC_STREAMING:
                state = GTOS_XA_SYNC_PAUSE_STOP;
                break;
            default:
                state = GTOS_XA_SYNC_FINISH;
                break;
            }
            break;
        }
    }
    switch (state) {
    case GTOS_XA_SYNC_FINISH:
        state = xa_stream_finish();
        break;
    case GTOS_XA_SYNC_APPLY_FILTER:
        state = xa_apply_filter();
        break;
    case GTOS_XA_SYNC_SET_MODE:
        {
            unsigned char *p = &cd_mode;
            *p = g_gtos_xa_filter_mode;
            CdControlF(CdlSetmode, p);
        }
        state = GTOS_XA_SYNC_SET_LOC;
        break;
    case GTOS_XA_SYNC_SET_LOC:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(g_gtos_xa_cur_lba, (CdlLOC *)loc));
        state = GTOS_XA_SYNC_READ_S;
        break;
    case GTOS_XA_SYNC_READ_S:
        CdControlF(CdlReadS, 0);
        state = GTOS_XA_SYNC_WAIT_READ;
        break;
    case GTOS_XA_SYNC_WAIT_READ:
        if (!(*(unsigned char *)result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = GTOS_XA_SYNC_CHECK_END;
        }
        break;
    case GTOS_XA_SYNC_CHECK_END:
        state = xa_check_end(result);
        break;
    case GTOS_XA_SYNC_STREAMING:
        break;
    case GTOS_XA_SYNC_PAUSE_LOOP:
        state = xa_pause_loop();
        break;
    case GTOS_XA_SYNC_PAUSE_STOP:
        state = xa_pause_stop();
        break;
    }
    cd_pending_cmd = state;
}

void xa_stream_ready_cb(unsigned char status, unsigned char *result)
{
    unsigned char sector[8];
    int state;
    int resultWord;
    int handled;
    int (*callback)(unsigned char, unsigned char *, unsigned char *);

    *(char *)&cd_last_intr = status;
    resultWord = *(int *)result;
    g_gtos_cd_last_result_word = resultWord;
    if (status != CdlDataReady) {
        xa_stream_on_error(status, resultWord);
        return;
    }
    CdGetSector(sector, 1);
    callback = (int (*)(unsigned char, unsigned char *, unsigned char *))g_gtos_cd_sector_callback_2;
    state = *(unsigned char *)&cd_pending_cmd;
    handled = 0;
    if (callback != 0) {
        handled = callback(status, result, sector);
        if (handled != 0) {
            g_gtos_cd_subrequest_state = GTOS_XA_SYNC_REQ_STOP;
            if (state == GTOS_XA_SYNC_STREAMING) {
                xa_pause_stop();
            }
        }
    }
    if (handled == 0) {
        if ((sector[1] & 0x80) == 0 && state == GTOS_XA_SYNC_STREAMING) {
            xa_check_end(sector);
        }
    }
}
