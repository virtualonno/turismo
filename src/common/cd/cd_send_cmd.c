/* CD command: issues a command without waiting and remembers it with its parameters. */
#include <sys/types.h>
#include <libcd.h>
#include "cd/cd_decls.h"

void cd_send_cmd(int cmd, unsigned char *payload)
{
    g_cd_last_cmd_code = cmd;
    g_cd_last_cmd_param = payload;
    CdControlF(cmd & 0xff, payload);
}
