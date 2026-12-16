/* A line of text centred across a box at a given height. */
#include "gt_config.h"
#include "menu_box.h"
#include "draw_text_centered.h"
#if GT_LOCALE_WEST
#include "font_glyph.h"
void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, char *);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
#else
#include <string.h>
#include "gtmenu_internal.h"
#endif

void draw_text_centered(int ot, struct MenuBounds *bounds, int y, unsigned int color, char *text)
{
    unsigned int width = bounds->right - bounds->left;
    int left = bounds->left;
    int w;

#if GT_LOCALE_WEST
    menu_font_select(MENU_FONT_16);
    menu_font_set_color(color);
    w = menu_font_measure_text(0, text);
    menu_font_draw_text(ot, left + (((int)width - w) >> 1), y, text);
#else
    w = strlen(text) * 8;
    draw_kanji_text(ot, (short)(left + ((width - w) >> 1)), (short)y, color, 0, (unsigned char *)text);
#endif
}
