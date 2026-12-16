#ifndef CD_ASYNC_CMD_H
#define CD_ASYNC_CMD_H

#include <sys/types.h>
#include <libcd.h>

extern void cd_send_cmd_async(int com, u_char *param);

#endif
