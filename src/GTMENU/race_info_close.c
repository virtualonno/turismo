#include "gtmenu_internal.h"
#include "gt_crt.h"

int g_gtmenu_race_info_page_id = 0;
char *page_id_to_name(int id);
int load_menu_page();

int race_info_close(void)
{
    unsigned short return_page;
    unsigned short v2;
    int v3;
    int v4;

    return_page = *(unsigned short *)&g_gtmenu_race_info_page_id;
    v2 = *(unsigned short *)&g_gtmenu_cur_page_id;
    v3 = g_gtmenu_race_info_prev_handler;
    *(short *)&g_gtmenu_prev_page_id = v2;
    *(short *)&g_gtmenu_cur_page_id = return_page;
    g_gtmenu_active_event_handler = v3;
    v4 = page_id_to_name(return_page << 0x10 >> 0x10);
    return load_menu_page(v4);
}

void race_info_restore_handler(void)
{
    g_gtmenu_active_event_handler = g_gtmenu_race_info_prev_handler;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char k_gtmenu_race_info_rank_6th[8] = "6th.";
const char k_gtmenu_race_info_rank_5th[8] = "5th.";
const char k_gtmenu_race_info_rank_4th[8] = "4th.";
const char k_gtmenu_race_info_rank_3rd[8] = "3rd.";
const char k_gtmenu_race_info_rank_2nd[8] = "2nd.";
const char k_gtmenu_race_info_rank_1st[8] = "1st.";
const char k_gtmenu_race_info_rank_pole[8] = "P.P.";
#endif

int menu_play_sfx_gtmenu();
int dispatch_menu_command();

int race_info_command(void)
{
    int cmd;
    int v2;

    cmd = g_gtmenu_hovered_link_cmd;
    v2 = 0;
    if (strcmp(cmd, (int)"CARSPEC_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        v2 = 1;
        race_info_close();
    } else if (dispatch_menu_command() != 0) {
        v2 = 1;
        race_info_restore_handler();
    } else {
        menu_play_sfx_gtmenu(6);
    }
    return v2;
}
