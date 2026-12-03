#include "font_glyph.h"
extern int g_gtmenu_press_button_blink_timer;

int menu_font_measure_text(int unused_mode, char *text);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);

void draw_press_button(int ot)
{
    char *msg = "Press Button";
    int w = menu_font_measure_text(0, msg);
    int x = (640 - w) / 2;
    menu_font_select(MENU_FONT_16);
    if (g_gtmenu_press_button_blink_timer >= 14) {
        menu_font_set_color(0x00ffffff);
    } else {
        menu_font_set_color(0);
    }
#ifdef VERSION_EU
    menu_font_draw_text(ot, x, 376, msg);
#else
    menu_font_draw_text(ot, x, 360, msg);
#endif
    g_gtmenu_press_button_blink_timer++;
    if (g_gtmenu_press_button_blink_timer >= 28) {
        g_gtmenu_press_button_blink_timer = 0;
    }
}
