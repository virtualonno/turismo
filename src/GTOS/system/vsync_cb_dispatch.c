#include "system/system_decls.h"
#include "../gtos_internal.h"

void vsync_cb_dispatch(void)
{
    VSyncNode *p = g_gtos_vsync_cb_head;

    while (p != 0) {
        VSyncNode *next = p->next;
        if (p->fn != 0) {
            p->fn();
        }
        p = next;
    }
    g_gtos_session_vsync_ticks++;
    g_gtos_global_vsync_ticks++;
}
