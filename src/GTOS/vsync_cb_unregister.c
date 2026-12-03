#include <sys/types.h>
#include <libapi.h>
#include "callback.h"
#include "gtos_internal.h"
extern char g_gtos_vsync_cb_head[];

void vsync_cb_unregister(CbNode *cb_node)
{
    CbNode *prev;
    CbNode *next;
    CbNode **prev_next;

    EnterCriticalSection();
    prev = cb_node->prev;
    next = cb_node->next;
    prev_next = &prev->next;
    if (prev == 0) {
        prev_next = (CbNode **)g_gtos_vsync_cb_head;
    }
    *prev_next = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
