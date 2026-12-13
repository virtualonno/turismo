#include <sys/types.h>
#include <libapi.h>
#include "vsync_node.h"
#include "gtos_internal.h"
extern VSyncNode *g_gtos_vsync_cb_head;

void vsync_cb_unregister(VSyncNode *cb_node)
{
    VSyncNode *prev;
    VSyncNode *next;
    VSyncNode **prev_next;

    EnterCriticalSection();
    prev = cb_node->prev;
    next = cb_node->next;
    prev_next = &prev->next;
    if (prev == 0) {
        prev_next = &g_gtos_vsync_cb_head;
    }
    *prev_next = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
