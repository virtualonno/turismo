#include "gtos_internal.h"

void disc_check_reset(void);
int xa_stream_finish(void);
int xa_pause_stop(void);

void xa_stream_on_error(unsigned char intr, int status)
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
