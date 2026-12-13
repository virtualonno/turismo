/* Vsync callbacks: inserts a node into the list, after every node of lower or equal prio. */
#include "vsync_node.h"
#include <sys/types.h>
#include <libapi.h>

extern VSyncNode *g_gtos_vsync_cb_head;

void vsync_cb_register(VSyncNode *node)
{
    VSyncNode **link;
    VSyncNode *cur;
    VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtos_vsync_cb_head;
    cur = *link;
    prio = node->prio;
    prev = 0;
    while (cur != 0) {
        if (prio < cur->prio) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    node->prev = prev;
    node->next = cur;
    if (prev != 0) {
        link = &prev->next;
        prev->next = node;
    }
    if (cur != 0) {
        cur->prev = node;
    }
    *link = node;
    ExitCriticalSection();
}
