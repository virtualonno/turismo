/* Keyboard text field and caret. */
#include "keyboard.h"
#include "screen_rect.h"
#include "race_font.h"
#include "menu_pulse.h"

int menu_pulse_channel_gtmain(int, int); int font_string_width(int, char *);
void draw_arrow_up_gtmain(int, int, int, int); void draw_arrow_down_gtmain(int, int, int, int);
int menu_gray_color(int); void draw_rect_outline(int, PackedScreenRect *, int);
void font_set_face(int); void font_print_string(int, int, int, char *);
static void keyboard_draw_text_field(int ot, KbState *kb, int center_x, int y, int shade) {
    int col; char *str; char *cp; unsigned char saved; int cx; PackedScreenRect r, r2;
    center_x -= kb->width >> 1;
    col = menu_pulse_channel_gtmain(PULSE_CH_B, shade) & 0xff;
    str = kb->str; cp = str + kb->pos; saved = *cp; *cp = 0;
    cx = center_x + font_string_width(2, str); *cp = saved;
    draw_arrow_up_gtmain(ot, cx, y + 27, col);
    draw_arrow_down_gtmain(ot, cx, y + 8, col);
    r2.s.x0 = center_x; r2.s.y0 = y + 26; r2.s.x1 = kb->width + center_x - 1; r2.s.y1 = y + 26;
    r = r2;
    draw_rect_outline(ot, &r, menu_gray_color(shade >> 2));
    font_set_face(RACE_FONT_12);
    font_print_string(ot, center_x, y + 8, kb->str);
}
asm("\t.globl\tkeyboard_draw_field_var\nkeyboard_draw_field_var = keyboard_draw_text_field\n");
