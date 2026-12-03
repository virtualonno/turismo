#include "arcade_bonus.h"
/* Maker select screen, Japan: draw handler for the maker menu. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
struct MenuHdr;
struct ScrollMenu;
struct ScrollMenuLayout;
extern struct MenuHdr g_gtos_maker_scroll_menu_jp;
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, struct ScrollMenuLayout *layout);

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    scroll_menu_draw(ot, (struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp, x + 160, y + 60, state, brightness, 0, 0);
    return 0;
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
void arcade_midi_start(int track_index);
void arcade_xa_stop(void);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int maker_select_enter(void)
{
    int bonus_count;
    int v2;

    arcade_xa_stop();
    bonus_count = arcade_bonus_maker_count();
    v2 = (int)(char *)&g_gtos_maker_scroll_menu_jp;
    *(char *)v2 = (char)(bonus_count + 6);
    arcade_midi_start(1);
    scroll_menu_reset_gtos((struct ScrollMenu *)v2);
    return 0;
}
#endif
