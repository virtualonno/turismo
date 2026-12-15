#include "gt_config.h"
#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "gtmenu_internal.h"
#include "vsync_node.h"

void PadStopCom(void);
#if GT_LOCALE_WEST
int pad_port_is_idle(int port);
#endif

void pad_hw_shutdown(void)
{
#if GT_LOCALE_WEST
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_idle(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}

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
