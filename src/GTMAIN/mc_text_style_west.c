#include "race_font.h"

int menu_gray_color();
void font_set_face();
void font_set_mode();
void font_set_tint();

void mc_set_text_style_west(int brightness)
{
    int color;

    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    color = menu_gray_color(brightness >> 1);
    font_set_tint(color);
}
