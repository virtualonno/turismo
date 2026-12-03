/* A line of text centred in a box, in the menu font. */
#include "menu_box.h"
#include "font_glyph.h"

void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, char *);
void menu_font_draw_text(int, int, int, char *);

void draw_text_in_box(int ot, struct MenuBox *box, int color, char *text)
{
    int right;
    int bottom;
    int left;
    int top;
    int width;

    right = box->right;
    bottom = box->bottom;
    left = box->left;
    top = box->top;
    menu_font_select(MENU_FONT_16);
    menu_font_set_color(color);
    width = menu_font_measure_text(0, text);
    right = right - left;
    bottom = bottom - top;
    menu_font_draw_text(ot, left + ((right - width) >> 1), top + ((bottom - 16) >> 1), text);
}
