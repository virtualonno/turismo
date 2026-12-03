#include "gtmenu_internal.h"
#include "menu_event.h"
#include "vs_screen.h"

void vs_screen_draw(VsState *vs, MenuEvent *event);
void vs_screen_update(VsState *vs);
void vs_screen_handle_pad(VsState *vs, MenuEvent *event);

void vs_screen_event(int event)
{
    vs_screen_handle_pad(g_gtmenu_vs_state_ptr, event);
    vs_screen_update(g_gtmenu_vs_state_ptr);
    vs_screen_draw(g_gtmenu_vs_state_ptr, event);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tvs_screen_frame_eu\nvs_screen_frame_eu = vs_screen_event\n");
#endif
