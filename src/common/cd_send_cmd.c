/* CD command: issues a command without waiting and remembers it with its parameters. */
#include <sys/types.h>
#include <libcd.h>

extern unsigned char g_cd_last_cmd_code;
extern unsigned char *g_cd_last_cmd_param;

void cd_send_cmd(int cmd, unsigned char *payload)
{
    g_cd_last_cmd_code = cmd;
    g_cd_last_cmd_param = payload;
    CdControlF(cmd & 0xff, payload);
}
