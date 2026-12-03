#include "gtos_internal.h"

int xa_get_status(int poll_cd);

int xa_poll_status(void)
{
    return xa_get_status(1);
}

int xa_stream_start();

int xa_play_if_ready(void)
{
    int ret;

    ret = xa_track_start;
    if (ret != 0) {
        ret = xa_stream_start();
    }
    return ret;
}
