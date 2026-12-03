/* Issue a CD command without waiting, remembering it and its parameter. */
#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"

extern int g_gtend_cd_last_cmd_arg;
extern unsigned char g_gtend_cd_last_cmd_op;

void cd_issue_cmd(int com, int param)
{
    g_gtend_cd_last_cmd_op = com;
    g_gtend_cd_last_cmd_arg = param;
    CdControlF(com & 0xff, param);
}
