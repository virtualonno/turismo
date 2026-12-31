#include <sys/types.h>
#include <libapi.h>
#include "system/system_decls.h"
#include "../gtmenu_internal.h"

void vsync_cb_dispatch(void)
{
    struct VSyncNode *p = g_gtmenu_vsync_list_head;

    while (p != 0) {
        struct VSyncNode *next = p->next;
        if (p->fn != 0) {
            p->fn();
        }
        p = next;
    }
    g_gtmenu_vsync_session_frames++;
    g_gtmenu_vsync_tick_counter++;
}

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
        prev_next = (struct VSyncNode **)&g_gtmenu_vsync_list_head;
    }
    *prev_next = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}

/* Opens a BIOS event and enables it, with interrupts held off between the two. */

int open_and_enable_event(int desc, int spec, int mode, int func)
{
    int event;

    EnterCriticalSection();
    event = OpenEvent(desc, spec, mode, func);
    if (event != -1) {
        EnableEvent(event);
    }
    ExitCriticalSection();
    return event;
}
