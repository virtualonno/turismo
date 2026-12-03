#include "gtmenu_internal.h"
#include "menu_event.h"

void page_open_carinfo(int page_id);

/* Car-spec page: close it, restoring the previous handler, and return to its page. */
void car_spec_close(void)
{
    int prev_handler;
    int v2;

    prev_handler = g_gtmenu_car_spec_prev_handler;
    v2 = car_spec_return_page;
    g_gtmenu_active_event_handler = prev_handler;
    page_open_carinfo(v2);
}

void menu_default_event(MenuEvent *event);

void car_spec_restore_default_event(void)
{
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
