#include <sys/types.h>
#include <libapi.h>
#include "../gtos_internal.h"

enum {
    GTOS_CD_STOP_STATE_IDLE = 0,
    GTOS_CD_STOP_STATE_READING = 6
};

enum {
    GTOS_CD_STOP_REQ_NONE = 0,
    GTOS_CD_STOP_REQ_STOP = 2
};

void cd_read_stop(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&cd_pending_cmd;
    if (cd_is_read_state(state) != 0) {
        pending = GTOS_CD_STOP_REQ_STOP;
        if (state == GTOS_CD_STOP_STATE_IDLE) {
            pending = GTOS_CD_STOP_REQ_NONE;
        } else if (state == GTOS_CD_STOP_STATE_READING) {
            cd_read_pause_stop();
            pending = GTOS_CD_STOP_REQ_NONE;
        }
        g_gtos_cd_subrequest_state = pending;
    }
    ExitCriticalSection();
}
