#include "keyboard.h"
#include "screen_rect.h"
#include "gtos_internal.h"

int menu_pulse_channel(int, int); int font_string_width_gtos(int, char *);
void draw_arrow_up(int, int, int, int); void draw_arrow_down(int, int, int, int);
int pack_gray_rgb(int); void *add_rect_outline();
void bmp_font_select(int); void bmp_font_draw_string(int, int, int, char *);
void keyboard_draw_field_var(int ot, KbState *edit, int x, int y, int shade) {
    int col; char *str; char *cp; unsigned char saved; int cx; PackedScreenRect r, r2;
    x -= edit->width >> 1;
    col = menu_pulse_channel(PULSE_CH_B, shade) & 0xff;
    str = edit->str; cp = str + edit->pos; saved = *cp; *cp = 0;
    cx = x + font_string_width_gtos(2, str); *cp = saved;
    draw_arrow_up(ot, cx, y + 27, col);
    draw_arrow_down(ot, cx, y + 8, col);
    r2.s.x0 = x; r2.s.y0 = y + 26; r2.s.x1 = edit->width + x - 1; r2.s.y1 = y + 26;
    r = r2;
    add_rect_outline(ot, &r, pack_gray_rgb(shade >> 2));
    bmp_font_select(2);
    bmp_font_draw_string(ot, x, y + 8, edit->str);
}
