#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "vsync_node.h"
#include "gtmenu_internal.h"

extern int g_gtmenu_vsync_installed;

int vsync_mgr_shutdown(void)
{
    int ret;

    if (g_gtmenu_vsync_installed != 0) {
        g_gtmenu_vsync_installed = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}

void vsync_cb_register(struct VSyncNode *node)
{
    struct VSyncNode **link;
    struct VSyncNode *cur;
    struct VSyncNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtmenu_vsync_list_head;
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
