#include "screen_rect.h"
#include "gtos_internal.h"

int gauge_scale_x(int val, int range)
{
    return (val << 8) / range;
}

/* Writes a small signed number as decimal text, without leading zeros. */

void format_signed_byte(int value, int out)
{
    char *buf = (char *)out;
    int hundreds;
    int small;

    hundreds = 0;
    if (value < 0) {
        value = -value;
        *buf++ = '-';
    }
    if (value >= 100) {
        hundreds = 1;
        *buf++ = value / 100 + '0';
        value %= 100;
    }
    small = value < 10;
    /* explicit boolean xor-or preserves slti/xori/or branchless condition */
    if ((small ^ 1) | hundreds) {
        *buf++ = value / 10 + '0';
        value %= 10;
    }
    buf[0] = value + '0';
    buf[1] = 0;
}

int menu_palette_color(int, int);
int pack_gray_rgb(int);
int menu_pulse_channel(int, int);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
void bmp_font_set_color(unsigned int);

void gauge_draw_labeled_value(int screen, int label, int x, int y, int number, int brightness, int highlight)
{
    char digits[8];
    int color;
    int width;

    if (highlight) {
        color = menu_palette_color(6, menu_pulse_channel(PULSE_CH_R, brightness >> 1));
    } else {
        color = menu_palette_color(6, brightness >> 1);
    }
    bmp_font_set_color(color);
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_kerned(screen, x - (font_text_width_spaced(1, label, 0) >> 1) - 12, y, label, 0);
#else
    draw_text_kerned(screen, x - (font_text_width_spaced(1, label, 0) >> 1), y, label, 0);
#endif
    bmp_font_set_color(pack_gray_rgb(brightness >> 1));
    format_signed_byte(number, (int)digits);
    width = numeric_text_width(1, digits) - 54;
    draw_numeric_text(screen, x - width, y, (unsigned char *)digits, 1);
}

void add_rect_f4(int, PackedScreenRect *, int);
void add_draw_mode(int, int);

void gauge_draw_band(int ot, int start_val, int end_val, int min_val, int max_val, int base_x, int scale, int y, int color_idx, int shade)
{
    int x0 = clamp_int(start_val, min_val, max_val);
    int x1 = clamp_int(end_val, min_val, max_val);
    int w;

    x0 = base_x + gauge_scale_x(x0 - min_val, scale);
    x1 = base_x + gauge_scale_x(x1 - min_val, scale);
    w = x1 - x0;
    if (w + 1 > 0) {
        PackedScreenRect r = packed_screen_rect_make(x0, y + 1, x0 + w, y + 6);
        add_rect_f4(ot, &r, menu_palette_color(color_idx, shade));
        add_draw_mode(ot, 512);
    }
}
