#include "../race_font.h"
#include "graphics/screen_rect.h"
#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


void step_title_animation(void)
{
    short v = g_gtmain_title_anim_countdown;
    if (v > 0) {
        g_gtmain_title_anim_countdown = v - 1;
    }
    g_gtmain_title_anim_blink_parity = (g_gtmain_title_anim_blink_parity + 1) & 1;
}


void draw_license_header(unsigned int *ot, int x, int y, int alpha)
{
    ScreenRect r;
    r = screen_rect_make(x, y + 41, x + 319, y + 41);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&r, alpha & 0xff);
    font_set_tint(menu_gray_color(alpha >> 1));
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    font_print_string(ot, x + 160, y + 32, g_gtmain_jp_license_exam_label);
}
