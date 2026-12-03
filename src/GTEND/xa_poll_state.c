#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gtend_internal.h"


int cd_check_xa_status(int advance_state)
{
    int ret;

    if (cd_poll_disc_ready() != 0) {
        return 3;
    }
    ret = 2;
    EnterCriticalSection();
    switch (*(unsigned char *)&g_gtend_cd_cmd_state) {
    case 0:
        ret = 0;
        break;
    case 0x10:
        if (advance_state != 0) {
            *(char *)&g_gtend_cd_cmd_state = 0xf;
            CdControlF(0x10, 0);
        }
        ret = 1;
        break;
    }
    ExitCriticalSection();
    return ret;
}
