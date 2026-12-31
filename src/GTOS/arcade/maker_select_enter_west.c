/* Maker select screen, Western builds: enter handler; the maker menu gets one
   item per bonus maker the arcade has unlocked. */
#include "gt_config.h"
#include "../gtos_internal.h"
#include "../arcade_bonus.h"
#include "ui/scroll_menu.h"

#if GT_LOCALE_WEST
extern struct ScrollMenuItem g_gtos_maker_scroll_menu_items[10];

int maker_select_enter(void)
{
    arcade_xa_stop();
    if (g_gtos_us_selected_language == 0) {
        g_gtos_maker_scroll_menu_items[1].flags = 8;
    }
    ((struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp)->count = arcade_bonus_maker_count() + 6;
    arcade_midi_start(1);
    scroll_menu_reset_gtos((struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp);
    return 0;
}
#endif
