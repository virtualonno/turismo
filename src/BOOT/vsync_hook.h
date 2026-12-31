#ifndef BOOT_VSYNC_HOOK_H
#define BOOT_VSYNC_HOOK_H

#include "system/system_decls.h"

extern struct VSyncNode *g_boot_vsync_list_head;
/* Frames counted by vsync_dispatch since vsync_init. */
extern int g_boot_session_vsync_ticks;
extern int g_boot_global_vsync_ticks;

void vsync_dispatch(void);
void vsync_add_hook(struct VSyncNode *node);
void vsync_remove_hook(struct VSyncNode *node);

#endif
