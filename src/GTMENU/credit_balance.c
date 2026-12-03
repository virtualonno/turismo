#include "menu_overlays.h"
#include "gtmenu_internal.h"

#ifdef VERSION_US
int get_player_credits_us(void);
#else
int credits_get(void);
#endif

void draw_credit_balance(int ot)
{
    long long credits;
    MenuTextPosition pos;

#ifdef VERSION_US
    credits = (long long)get_player_credits_us() * 100;
#else
    credits = (long long)credits_get() * 100;
#endif
    pos.s.x = 310;
    pos.s.y = 416;
#ifdef VERSION_EU
    pos.s.y += 16;
#endif
    menu_font_set_color(credits < 0 ? 0x80 : 0x8080);
    menu_font_select(MENU_FONT_16);
    font_print_amount(ot, pos.s.x, pos.s.y, 1, credits);
}
