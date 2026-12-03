#include "carinfo.h"
#include "gtmenu_internal.h"
#include "menu_event.h"
/* Car-info screen: leave for the page it was opened from. */

void menu_default_event(MenuEvent *event);
char *page_id_to_name(int id);
void load_menu_page(char *page_name);

void carinfo_close(void)
{
    short page = carinfo_return_page;
    short prev;

    g_gtmenu_active_event_handler = (int)menu_default_event;
    prev = g_gtmenu_cur_page_id;
    carinfo_active = 0;
    g_gtmenu_prev_page_id = prev;
    g_gtmenu_cur_page_id = page;
    g_gtmenu_prev_page_id = CARINFO_PAGE;
    load_menu_page(page_id_to_name(page));
}

/* Car-info screen: hand events back to the page handler without opening a page. */

void carinfo_leave(void)
{
    carinfo_active = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
