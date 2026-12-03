#include "gtos_internal.h"

enum {
    GTOS_XA_STOP_REQ_STOP = 2
};

int xa_get_status(int poll_cd);

int xa_stream_request_stop(void)
{
    g_gtos_cd_subrequest_state = GTOS_XA_STOP_REQ_STOP;
    return xa_get_status(1);
}

void iso_dir_reset_gtos();

void disc_check_reset(void)
{
    *(char *)&g_gtos_cd_drive_ready_state = 4;
    *(char *)&cd_mode = 0;
    *(char *)&disc_check_state = 1;
    *(char *)&disc_check_result = 0;
    iso_dir_reset_gtos();
}
