#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"
#include "menu_list.h"

struct MenuHdr;
extern struct MenuHdr g_gtos_arcade_difficulty_menu;
struct ScrollMenu;
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
void scroll_menu_set_selected(int menu_addr, int selected);

int arcade_level_enter(void)
{
    int menu;

    menu = (int)&g_gtos_arcade_difficulty_menu;
    scroll_menu_reset_gtos((struct ScrollMenu *)menu);
    scroll_menu_set_selected(menu, 1);
    return 0;
}

int arcade_level_return(void)
{
    printf((int)"level ret ok\n");
    arcade_xa_start();
    return 0;
}

/* Maker Selection screen: per-frame handler, and the model list Machine Selection shows. */


struct MenuHdr;
extern struct MenuHdr g_gtos_maker_scroll_menu_jp;
extern char g_gtos_machine_select_screen[];
int machine_select_items[12] = { 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0 };
struct MenuList g_gtos_machine_select_list = { 4, 0, 256, 48, 0, (char *)machine_select_items, 0, 0, 0, 0 };

void arcade_midi_stop(void);
int menu_push_screen(int screen);
void menu_play_sfx(int);
int scroll_menu_poll(struct ScrollMenu *menu, unsigned short *pad);

int maker_select_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    int r = 0;

    if (*p != 0) {
        int v = scroll_menu_poll((struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp, (unsigned short *)(p + 2));
        if (v == -2) {
            r = 1;
            arcade_midi_stop();
            menu_play_sfx(2);
        } else if (v != -1) {
            menu_play_sfx(4);
            g_gtos_menu_cmd_maker_p1 = v;
            r = 3;
            menu_push_screen((int)g_gtos_machine_select_screen);
            g_gtos_machine_select_list.count = k_gtos_arcade_maker_car_counts[v];
        }
    }
    return r;
}
