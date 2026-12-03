#include "gtmenu_internal.h"
#include "menu_event.h"

void vs_course_event(MenuEvent *event);
int load_menu_page();

void vs_course_open(void)
{
    unsigned short prev_page;

    scroll_list_set_active_gtmenu(0);
    set_pad2_enabled(0);
    prev_page = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)vs_course_event;
    *(short *)&g_gtmenu_cur_page_id = 0x296;
    *(short *)&g_gtmenu_prev_page_id = prev_page;
    load_menu_page((int)"vs-course.htm");
    *(short *)g_gtmenu_vs_state_ptr = 4;
}
