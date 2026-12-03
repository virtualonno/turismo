#include "race_font.h"
#include "screen_rect.h"
#include "gtmain_internal.h"

extern unsigned char g_gtmain_title_anim_blink_parity;

void step_title_animation(void)
{
    short v = g_gtmain_title_anim_countdown;
    if (v > 0) {
        g_gtmain_title_anim_countdown = v - 1;
    }
    g_gtmain_title_anim_blink_parity = (g_gtmain_title_anim_blink_parity + 1) & 1;
}

extern char g_gtmain_jp_license_exam_label[];
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
int menu_gray_color(int level);
void font_set_tint(unsigned int rgb);
void font_set_face(int font);
void font_set_mode(int mode);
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
