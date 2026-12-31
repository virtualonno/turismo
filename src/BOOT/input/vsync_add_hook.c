#include <sys/types.h>
#include <libapi.h>
#include "../vsync_hook.h"

void vsync_add_hook(struct VSyncNode *node)
{
    struct VSyncNode **link;
    struct VSyncNode *cur;
    struct VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_boot_vsync_list_head;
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

/* Unlinks a hook from the VSync hook list. */


void vsync_remove_hook(struct VSyncNode *node)
{
    struct VSyncNode *prev;
    struct VSyncNode *next;
    struct VSyncNode **link;

    EnterCriticalSection();
    prev = node->prev;
    next = node->next;
    link = &prev->next;
    if (prev == 0) {
        link = &g_boot_vsync_list_head;
    }
    *link = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}
