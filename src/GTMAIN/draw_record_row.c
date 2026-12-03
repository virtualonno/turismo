#include "gt_crt.h"
#include "race_font.h"

int menu_palette_color(int index, int level);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);

union MeterCorners {
    struct { short x0, y0, x1, y1; } xy;
    unsigned int words[2];
};

static void draw_record_row_box(unsigned int *ot, int value, int maximum, int x, int y,
                   int intensity, int fullHeight)
{
    union MeterCorners bounds, line;
    int inset = 0;
    int color, ratio, red, blue;
    int left, right, bottom;
    short top;
    int edge;
    short barRight, barTop;
    int height;
    short x0;

    if (value < 0) {
        value = maximum;
        inset = 24;
    }
    color = menu_palette_color(6, intensity);
    top = y + 30;
    left = x + inset;
    x0 = left;
    line.xy.x0 = left;
    line.xy.y0 = top;
    edge = left + 244;
    edge -= inset;
    edge--;
    line.xy.x1 = edge;
    line.xy.y1 = line.xy.y0;
    bounds = line;
    draw_rect_poly(ot, &bounds, color);

    ratio = (value * 255) / maximum;
    red = (255 - ratio) * intensity;
    barTop = y + 28;
    barRight = x + 248;
    line.xy.x0 = x + 31;
    line.xy.y0 = barTop;
    line.xy.x1 = barRight;
    blue = ratio * intensity;
    line.xy.y1 = barTop;
    bounds = line;
    draw_rect_poly(ot, &bounds,
                  (unsigned char)(red >> 7) | ((intensity << 4) & 0xff00) | ((unsigned char)(blue >> 7) << 16));

    height = 30;
    if (!fullHeight) {
        y += 6;
        height = 24;
    }
    right = left + 248;
    right -= inset;
    right--;
    bottom = y + height;
    bottom--;
    line.xy.y0 = y;
    line.xy.x1 = right;
    line.xy.y1 = bottom;
    line.xy.x0 = x0;
    bounds = line;
    draw_rect_poly(ot, &bounds, (unsigned char)(intensity >> 3) |
                  ((intensity << 6) & 0xff00) | (((intensity >> 1) & 255) << 16) |
                  0x02000000);
    add_tpage_prim(ot, 0x220);
}

int menu_gray_color(int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int face, char *text, int spacing);
void draw_time(int ot, int x, int y, unsigned char *str);
static void draw_record_row_box(unsigned int *ot, int value, int maximum, int x, int y, int intensity, int fullHeight);
int car_name_by_index(int car_index);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
char *format_race_time(char *buf, unsigned int time_ms);
extern char g_gtmain_str_no_entry[];
extern char g_gtmain_fmt_speed_kmh[];

void draw_record_row(void *ot, int rank, int maximum, int x, int y, int intensity,
                   char *name, int speed, int car, int flags, int fullHeight)
{
    char digit[2] = {0, 0};
    char text[16];
    int width;
    int value;
    char *label;

    font_set_mode(2);
    draw_record_row_box((char *)ot + 8, rank, maximum, x, y, intensity, fullHeight);
    if (rank >= 0) {
        font_set_face(RACE_FONT_12);
        font_set_tint(menu_gray_color(intensity));
        rank++;
        maximum = x + 2;
        if (rank >= 10) {
            value = rank / 10;
            digit[0] = value + '0';
            font_print_string(ot, maximum, y + 12, digit);
            rank %= 10;
            maximum = x + 10;
        }
        digit[0] = rank + '0';
        font_print_string(ot, maximum, y + 12, digit);
        maximum += 8;
        digit[0] = '.';
        font_print_string(ot, maximum, y + 12, digit);
    }
    font_set_face(RACE_FONT_12);
    if (speed == 0) {
        font_set_tint(menu_gray_color(intensity >> 1));
        label = g_gtmain_str_no_entry;
        value = font_text_width_spaced(2, label, 1);
        draw_spaced_text(ot, x + 24 + ((220 - value) >> 1), y + 11, label, 1);
        return;
    }
    font_set_tint(menu_gray_color(intensity));
    maximum = x + 31;
    if ((flags & 3) == 0) {
        /* kept: the plain form compiles differently. */
        do {
            font_print_string(ot, maximum, y + 12, name);
        } while (0);
    } else {
        draw_spaced_text(ot, maximum, y + 12, name, 1);
    }
    if ((flags & 4) == 0) {
        format_race_time(text, speed);
        draw_time(ot, x + 170, y + 12, text);
    } else {
        if ((unsigned int)speed > 10000)
            speed = 9999;
        crt_sprintf_gtos_alias(text, g_gtmain_fmt_speed_kmh, speed);
        width = font_text_width_spaced(2, text, 0) - 240;
        draw_spaced_text(ot, x - width, y + 12, text, 0);
    }
    if (car >= 0) {
        font_set_face(RACE_FONT_8);
        font_set_tint(menu_palette_color(6, intensity));
        label = (char *)car_name_by_index(car);
        draw_spaced_text(ot, x + 46, y + 2, label, 0);
    }
}
