#include "race_font.h"

int menu_gray_color(int level);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);

void mc_set_text_style_west(int brightness)
{
    int color;

    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    color = menu_gray_color(brightness >> 1);
    font_set_tint(color);
}
