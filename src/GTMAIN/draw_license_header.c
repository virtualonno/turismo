#include "screen_rect.h"
#include "race_font.h"

extern char g_gtmain_jp_license_exam_label[];
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
int menu_gray_color(int);
void font_set_tint(int);
void font_set_face(int);
void font_set_mode(int);
int font_print_string(int ot, int x, int y, int text);

void draw_license_header(void *ot, int x, int y, int alpha)
{
    ScreenRect r;
    r = screen_rect_make(x, y + 41, x + 319, y + 41);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&r, alpha & 0xff);
    font_set_tint(menu_gray_color(alpha >> 1));
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    font_print_string(ot, x + 160, y + 32, g_gtmain_jp_license_exam_label);
}
