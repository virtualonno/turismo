/* On-screen keyboard renderer. */
#include "keyboard.h"
#include "screen_rect.h"
#include "menu_pulse.h"

extern char g_gtmain_kb_measure_char_buf[];
extern char k_osk_end_key_str[];
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
int keyboard_grid_char(signed char col, signed char row);
void keyboard_draw_field_var(int ot, KbState *edit, int x, int y, int shade);
void keyboard_draw_field_fixed(int ot, KbState *edit, int cx, int y0, int fade);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void keyboard_draw(int ot, KbState *edit, int x, int y, int shade)
{
    PackedScreenRect rect;
    PackedScreenRect bounds;
    int width;
    short y1;
    short endX, endY;
    int rowOffset, colOffset;
    int row, column, count, cy;

    width = font_string_width(2, k_osk_end_key_str);
    {
        int half = width >> 1;
        half -= 128;
        endX = x - half;
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(shade >> 1));
    endY = y + 141;
    if (edit->width) {
        keyboard_draw_field_var(ot, edit, x + 128, y, shade);
    } else {
        keyboard_draw_field_fixed(ot, edit, x + 128, y, shade);
    }
    row = edit->row;
    if (row >= 6) {
        short x0, x1;
        x0 = endX - 2;
        x1 = endX + width + 1;
        y1 = endY + 18;
        bounds.s.x0 = x0;
        bounds.s.x1 = x1;
        bounds.s.y0 = endY;
        bounds.s.y1 = y1;
    } else {
        int left;
        rowOffset = row * 17 + 36;
        left = (int)((unsigned int)(unsigned char)edit->col << 24) >> 20;
        cy = y + rowOffset;
        bounds.s.x0 = x + left - 4;
        bounds.s.y0 = cy;
        left = (int)((unsigned int)(unsigned char)edit->col << 24) >> 20;
        bounds.s.x1 = x + left + 14;
        bounds.s.y1 = cy + 18;
    }
    rect = bounds;
    draw_rect_poly((unsigned int *)ot, rect.w, (menu_pulse_channel(PULSE_CH_B, shade) & 0xff) | 0x3000000);
    add_tpage_prim((unsigned int *)ot, 544);
    font_set_face(2);
    for (row = 0; row < 6; row++) {
        int keyY;
        rowOffset = row * 17 + 36;
        keyY = y + rowOffset;
        count = row == 5 ? 15 : 16;
        for (column = 0; column < count; column++) {
            int w;
            int scaledY;
            colOffset = column * 16 + 4;
            g_gtmain_kb_measure_char_buf[0] = keyboard_grid_char(column, row);
            scaledY = (unsigned int)keyY << 16;
            w = font_string_width(2, g_gtmain_kb_measure_char_buf);
            font_print_string(ot, x + colOffset - (w >> 1),
                          scaledY >> 16, (int)g_gtmain_kb_measure_char_buf);
        }
    }
    y1 = endY;
    font_print_string(ot, endX, y1, (int)k_osk_end_key_str);
}
