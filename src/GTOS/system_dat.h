#ifndef GTOS_SYSTEM_DAT_H
#define GTOS_SYSTEM_DAT_H

#include "system/system_dat_def.h"

extern char g_system_dat_buf[];
#define GTOS_SYSTEM_DAT ((SystemDat *)g_system_dat_buf)

#endif
