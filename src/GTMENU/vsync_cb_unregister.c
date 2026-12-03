#include <sys/types.h>
#include <libapi.h>
#include "vsync_list.h"
extern char g_gtmenu_vsync_list_head[];

void vsync_cb_unregister(struct VSyncNode *cb_node)
{
    struct VSyncNode *prev;
    struct VSyncNode *next;
    struct VSyncNode **prev_next;

    EnterCriticalSection();
    prev = cb_node->prev;
    next = cb_node->next;
    prev_next = &prev->next;
    if (prev == 0) {
        prev_next = (struct VSyncNode **)g_gtmenu_vsync_list_head;
    }
    *prev_next = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
