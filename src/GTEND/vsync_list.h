#ifndef VSYNC_LIST_H
#define VSYNC_LIST_H

#include "vsync_node.h"

extern VSyncNode *g_gtend_vsync_cb_list_head;

void vsync_list_add(VSyncNode *node);
void vsync_list_remove(VSyncNode *node);

#endif
