#ifndef VSYNC_LIST_H
#define VSYNC_LIST_H

#include "system/system_decls.h"

extern VSyncNode *g_gtend_vsync_cb_list_head;

void vsync_list_add(VSyncNode *node);
void vsync_list_remove(VSyncNode *node);

#endif
