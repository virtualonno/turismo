#include "gt_config.h"
#include "gtos_internal.h"
#include "arcade_bonus.h"
/* Maker select screen, Japan: draw handler for the maker menu. */
#if GT_LOCALE_JP
struct MenuHdr;
struct ScrollMenu;
struct ScrollMenuLayout;
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, struct ScrollMenuLayout *layout);

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    scroll_menu_draw(ot, (struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp, x + 160, y + 60, state, brightness, 0, 0);
    return 0;
}
#endif

#if GT_LOCALE_JP
void arcade_midi_start(int track_index);
void arcade_xa_stop(void);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int maker_select_enter(void)
{
    int bonus_count;
    int menu_ptr;

    arcade_xa_stop();
    bonus_count = arcade_bonus_maker_count();
    menu_ptr = (int)(char *)&g_gtos_maker_scroll_menu_jp;
    *(char *)menu_ptr = (char)(bonus_count + 6);
    arcade_midi_start(1);
    scroll_menu_reset_gtos((struct ScrollMenu *)menu_ptr);
    return 0;
}
#endif
