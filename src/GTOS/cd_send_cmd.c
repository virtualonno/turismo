/* CD command: issues a command without waiting and remembers it with its parameters. */
#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"

extern unsigned char *g_gtmain_arcade_class_b_cars;
extern unsigned char g_gtos_cd_last_cmd_opcode;

void cd_send_cmd(int com, unsigned char *param)
{
    g_gtos_cd_last_cmd_opcode = com;
    g_gtmain_arcade_class_b_cars = param;
    CdControlF(com & 0xff, param);
}
