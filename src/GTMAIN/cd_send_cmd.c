#include <sys/types.h>
#include <libcd.h>
#include "gtmain_internal.h"

extern int g_gtmain_cd_last_cmd_param;
extern int g_gtmain_cd_last_cmd_code;

void cd_send_cmd(int cmd, int payload)
{
    *(char *)&g_gtmain_cd_last_cmd_code = cmd;
    g_gtmain_cd_last_cmd_param = payload;
    CdControlF(cmd & 0xff, payload);
}
