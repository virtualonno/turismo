#ifndef GTMENU_SYSTEM_DAT_H
#define GTMENU_SYSTEM_DAT_H

#include "system/system_dat_def.h"

extern char g_system_dat_buf[];

char *packed_str_at(char *rec, int count);
char *packed_u16_list_at(char *rec, int count);

#endif
