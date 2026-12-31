#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "../gtos_internal.h"
#include "audio/audio_decls.h"

/* Sets the XA stream's first and last sector and its interleave mask. */

void xa_stream_set_range(int start, int end, int mask)
{
    EnterCriticalSection();
    g_gtos_xa_start_lba = start;
    g_gtos_xa_track_end_lba = end;
    g_gtos_xa_interleave_mask = mask;
    ExitCriticalSection();
}

int xa_set_sector_cb(int callback)
{
    int prev_cb;

    prev_cb = g_gtos_cd_sector_callback_2;
    g_gtos_cd_sector_callback_2 = callback;
    return prev_cb;
}

enum {
    GTOS_XA_POLL_IDLE = 0,
    GTOS_XA_POLL_CHECK_END = 15,
    GTOS_XA_POLL_STREAMING = 16
};

int xa_get_status(int poll_cd)
{
    int status;
    unsigned char cmd_state;

    if (disc_check_step() != 0)
        return 3;

    status = 2;
    EnterCriticalSection();
    cmd_state = *(unsigned char *)&cd_pending_cmd;
    switch (cmd_state) {
    case GTOS_XA_POLL_IDLE:
        status = 0;
        break;
    case GTOS_XA_POLL_STREAMING:
        if (poll_cd != 0) {
            *(char *)&cd_pending_cmd = GTOS_XA_POLL_CHECK_END;
            CdControlF(CdlGetlocL, 0);
        }
        status = 1;
        break;
    }
    ExitCriticalSection();
    return status;
}

enum {
    GTOS_XA_STOP_REQ_STOP = 2
};


int xa_stream_request_stop(void)
{
    g_gtos_cd_subrequest_state = GTOS_XA_STOP_REQ_STOP;
    return xa_get_status(1);
}


void disc_check_reset(void)
{
    *(char *)&g_gtos_cd_drive_ready_state = 4;
    *(char *)&cd_mode = 0;
    *(char *)&disc_check_state = 1;
    *(char *)&disc_check_result = 0;
    iso_dir_reset_gtos();
}
