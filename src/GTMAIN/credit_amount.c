#include "race_font.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_credit_unit[];
#endif
void draw_text_slide_in(int ctx, int x, int y, char *text, int color, int brightness, int frames);
void format_credit_amount(int n, char *s);
int fixed_number_text_width(int face, char *str);
int font_set_face();
int font_string_width(int font, char *s);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

/* Draws a money amount and its unit, centred on x + 160. */
void draw_credit_amount(int ctx, int x, int y, int color, int brightness, int amount, int width, int dy, int frames)
{
    char digits[32];
    int digits_w;
    const char *unit;
    int unit_w;
    int half;
    int left;
    int line_y;
    int right;

    font_set_face(RACE_FONT_24);
    format_credit_amount(amount, digits);
    digits_w = fixed_number_text_width(RACE_FONT_24, digits);
#if defined(VERSION_US) || defined(VERSION_EU)
    unit = g_gtmain_loc_string_block + 0xa36;
#else
    unit = k_gtmain_str_credit_unit;
#endif
    unit_w = font_string_width(RACE_FONT_24, unit) + 8;
    half = (width + unit_w) >> 1;
    left = half + 160;
    line_y = y + dy;
    draw_text_slide_in(ctx, x + left - digits_w, line_y, digits, -1, brightness, frames);
    right = half - 160;
    draw_text_slide_in(ctx, x - right, line_y, unit, color, brightness, frames);
}
