#include "../race_font.h"
#include "font/font_glyph.h"
#include "ui/ui_decls.h"


void mc_set_text_style_west(int brightness)
{
    int color;

    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    color = menu_gray_color(brightness >> 1);
    font_set_tint(color);
}
