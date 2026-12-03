#include "gtmenu_internal.h"

void page_open_carinfo(int page_id);
void car_preview_set_pitch_gtmenu(int pitch);

int carinfo_more_close(void)
{
    unsigned short return_page;

    g_gtmenu_active_event_handler = g_gtmenu_jp_carinfo_prev_handler;
    car_preview_set_pitch_gtmenu(-96);
    return_page = *(unsigned short *)&g_gtmenu_carinfo_more_return_page;
    *(short *)&g_gtmenu_prev_page_id = *(unsigned short *)&g_gtmenu_cur_page_id;
    *(short *)&g_gtmenu_cur_page_id = return_page;
    page_open_carinfo(return_page << 0x10 >> 0x10);
}
