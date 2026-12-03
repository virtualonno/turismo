#include "keyboard.h"
#include "screen_rect.h"
#include "gtos_internal.h"

int menu_pulse_channel(int, int);
int font_string_width_gtos(int, char *);
int pack_gray_rgb(int);
void *add_rect_outline(void *, int *, unsigned int);
void bmp_font_select(int);
extern int bmp_font_draw_string(int, int, int, int);
void keyboard_draw_field_fixed(int ot, KbState *edit, int cx, int y0, int fade)
{
    int x;
    int i;
    int n;
    int more;
    short y;
    PackedScreenRect r;
    char buf[2];
    PackedScreenRect r2;

    more = 1;
    buf[0] = 0;
    buf[1] = 0;
    n = edit->max_len;
    bmp_font_select(3);
    x = cx - (n * 12 + (n - 1) * 4);
    for (i = 0; i < n; i++) {
        y = y0 + 26;
        r2.s.x0 = x; r2.s.y0 = y; r2.s.x1 = x + 23; r2.s.y1 = y;
        r = r2;
        if (i == edit->pos) {
            add_rect_outline((void *)ot, r.w, menu_pulse_channel(PULSE_CH_B, fade) & 0xff);
        } else {
            add_rect_outline((void *)ot, r.w, pack_gray_rgb(fade >> 2));
        }
        if (more) {
            buf[0] = edit->str[i];
            if (buf[0] == 0) {
                more = 0;
            } else {
                bmp_font_draw_string(ot, x + ((24 - font_string_width_gtos(3, buf)) >> 1), y0, (int)buf);
            }
        }
        x += 32;
    }
}
