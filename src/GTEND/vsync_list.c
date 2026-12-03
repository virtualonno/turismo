/* The vertical-blank routine list: started empty with the tick counters cleared,
   and kept in ascending prio as routines are added. */
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "vsync_list.h"
#include "gtend_internal.h"

CbNode *g_gtend_vsync_cb_list_head = 0;
int g_gtend_vsync_cb_initialized = 0;
void vsync_list_dispatch_gtend(void);

int vsync_list_init(int mode)
{
    if (g_gtend_vsync_cb_initialized != 0) {
        return -1;
    }
    g_gtend_vsync_cb_initialized = 1;
    g_gtend_session_vsync_ticks = 0;
    g_gtend_global_vsync_ticks = 0;
    ResetGraph(mode);
    g_gtend_vsync_cb_list_head = 0;
    VSyncCallback(vsync_list_dispatch_gtend);
    return 0;
}

void vsync_list_add(CbNode *node)
{
    CbNode **link;
    CbNode *cur;
    CbNode *prev;
    unsigned int prio;

    EnterCriticalSection();
    link = &g_gtend_vsync_cb_list_head;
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
