#ifdef VERSION_US
#include "vs_screen.h"
#include "menu_event.h"
extern int g_gtmenu_us_vs_screen_state;
void vs_screen_draw(VsState *vs, MenuEvent *event);
void vs_screen_update(VsState *vs);
void vs_screen_handle_pad(VsState *vs, MenuEvent *event);

void vs_screen_event_us(int event)
{
    vs_screen_handle_pad((VsState *)g_gtmenu_us_vs_screen_state, (MenuEvent *)event);
    vs_screen_update((VsState *)g_gtmenu_us_vs_screen_state);
    vs_screen_draw((VsState *)g_gtmenu_us_vs_screen_state, (MenuEvent *)event);
}
#endif

#ifdef VERSION_EU
#include "vs_screen.h"
#include "menu_event.h"
extern int g_gtmenu_eu_vs_screen_state;
void vs_screen_draw(VsState *vs, MenuEvent *event);
void vs_screen_update(VsState *vs);
void vs_screen_handle_pad(VsState *vs, MenuEvent *event);

void vs_screen_frame_eu(int event)
{
    vs_screen_handle_pad((VsState *)g_gtmenu_eu_vs_screen_state, (MenuEvent *)event);
    vs_screen_update((VsState *)g_gtmenu_eu_vs_screen_state);
    vs_screen_draw((VsState *)g_gtmenu_eu_vs_screen_state, (MenuEvent *)event);
}
#endif
