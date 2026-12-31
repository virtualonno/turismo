#include "font/font_glyph.h"
#include "gt_config.h"
#include "ui/ui_decls.h"
#if GT_LOCALE_WEST

void mc_dialog_set_font(int brightness)
{
    int color;

    font_set_face(FONT_FACE_12);
    font_set_mode(2);
    color = menu_gray_color(brightness >> 1);
    font_set_tint(color);
}
#endif
