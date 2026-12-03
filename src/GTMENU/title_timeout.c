#include "gtmenu_internal.h"

extern char g_gtmenu_gamemode_page_name[];
void load_menu_page(char *page_name);

int title_timeout(void)
{
    int ret;
    short *cnt;
    short v;
    unsigned short prev;

    ret = 0;
    if (g_gtmenu_cur_page_id == 655) {
        cnt = &g_gtmenu_title_idle_frames;
        v = *cnt + 1;
        *cnt = v;
        if (v >= 900) {
            prev = g_gtmenu_cur_page_id;
            g_gtmenu_cur_page_id = 656;
            g_gtmenu_prev_page_id = prev;
            ret = 1;
            load_menu_page(g_gtmenu_gamemode_page_name);
        }
    }
    return ret;
}
