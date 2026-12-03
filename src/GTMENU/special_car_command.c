#include "special_car_link.h"
#include "gtmenu_internal.h"
#include "gt_crt.h"
/* Maker special-car links: a link to a maker's SPECIAL page opens that maker's special car. */

extern SpecialCarLink g_gtmenu_special_car_link_table[];
int menu_play_sfx_gtmenu();
unsigned short car_db_find_by_code(char *name);
int find_carcode_index();
int gtmenu_strcasecmp(char *str1, char *str2);

int special_car_command(const char *command)
{
    int found;
    int i;
    SpecialCarLink *table;
    SpecialCarLink *link;

    found = 0;
    i = 0;
    table = g_gtmenu_special_car_link_table;
    while (found == 0 && i < 6) {
        link = (SpecialCarLink *)((i * sizeof(*table)) + (unsigned long)table);
        if (gtmenu_strcasecmp(command, link->page) == 0) {
            if (find_carcode_index(link->car) >= 0) {
                menu_play_sfx_gtmenu(5);
                carinfo_open_car(car_db_find_by_code(link->car) & 0xffff, g_gtmenu_cur_page_id);
            } else {
                menu_play_sfx_gtmenu(6);
            }
            found = 1;
        }
        ++i;
    }
    return found;
}


int car_code_command(char *text)
{
    char buf[8];
    int i;
    int handled = 0;
    char *name = text + 2;

    if (text[0] == 'C' && text[1] == 'C') {
        crt_strcpy(buf, name);
        for (i = 0; i < 5; i++)
            buf[i] |= 0x20;
        if (find_carcode_index(buf) >= 0) {
            menu_play_sfx_gtmenu(5);
            carinfo_open_car((unsigned short)car_db_find_by_code(buf), g_gtmenu_cur_page_id);
        } else {
            menu_play_sfx_gtmenu(6);
        }
        handled = 1;
    }
    return handled;
}
