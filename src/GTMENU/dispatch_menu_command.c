#include "gt_crt.h"
#include "gtmenu_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
#endif
extern volatile int g_gtmenu_exit_flags;
int garage_car_count();
void bgm_stop();
int menu_play_sfx_gtmenu();
void trade_enter();
void vs_screen_enter();
void vs_screen_enter_us(void);
void scroll_list_activate_gtmenu(int input_mode);
int load_menu_page();
void toggle_racing_mod_color();
int open_buy_part_confirm();
int gtmenu_strcasecmp(char *str1, char *str2);

int dispatch_menu_command(void)
{
    int cmd;
    unsigned int v2;
    int v3;

    cmd = g_gtmenu_hovered_link_cmd;
    v2 = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    if (cmd == 0) {
        menu_play_sfx_gtmenu(6);
        return 0;
    }
    v3 = dispatch_race_command(cmd);
    if (v3 != 0) {
        return (unsigned int)~v3 >> 0x1f;
    }
    if (strcmp(cmd, (int)"LIST_MODE1") == 0) {
        if (scroll_list_has_items_gtmenu(0) != 0) {
            menu_play_sfx_gtmenu(5);
            scroll_list_activate_gtmenu(2);
        } else {
            menu_play_sfx_gtmenu(6);
        }
        return 0;
    }
    if (strcmp(cmd, (int)"LIST_MODE2") == 0) {
        if (garage_car_count() != 0) {
            menu_play_sfx_gtmenu(5);
            scroll_list_activate_gtmenu(2);
        } else {
            menu_play_sfx_gtmenu(6);
        }
        return 0;
    }
    if (car_code_command(cmd) != 0 || special_car_command(cmd) != 0) {
        return 0;
    }
    if (strcmp(cmd, (int)"BUY") == 0) {
        open_buy_part_confirm();
        return 0;
    }
    if (strcmp(cmd, (int)"CARINFO_COLOR_NEXT") == 0 && v2 == 0x19) {
        menu_play_sfx_gtmenu(5);
        toggle_racing_mod_color();
        return 0;
    }
    if (strcmp(cmd, (int)"VS") == 0) {
        menu_play_sfx_gtmenu(5);
#ifdef VERSION_US
        vs_screen_enter_us();
#else
        vs_screen_enter();
#endif
        return 0;
    }
    if (strcmp(cmd, (int)"LOAD") == 0) {
        menu_play_sfx_gtmenu(5);
        save_load_enter(0);
        return 0;
    }
    if (strcmp(cmd, (int)"SAVE") == 0) {
        menu_play_sfx_gtmenu(5);
        save_load_enter(1);
        return 0;
    }
    if (strcmp(cmd, (int)"TRADE.HTM") == 0) {
        menu_play_sfx_gtmenu(5);
        trade_enter();
        return 0;
    }
    if (strcmp(cmd, (int)"RACE_INFO") == 0) {
        menu_play_sfx_gtmenu(5);
        race_info_open(*(unsigned short *)&g_gtmenu_cur_page_id);
        return 0;
    }
    if (gtmenu_strcasecmp(cmd, (int)"title.htm") == 0) {
        menu_play_sfx_gtmenu(5);
        gtmenu_set_return_mode(4);
        bgm_stop();
        g_gtmenu_exit_flags |= 0x80000001;
    } else {
        menu_play_sfx_gtmenu(5);
        on_menu_page_enter(cmd);
        load_menu_page(cmd);
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    printf("done    ");
#endif
    return 1;
}
