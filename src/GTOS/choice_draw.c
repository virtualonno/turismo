#include "choice.h"
#include "screen_rect.h"
#include "menu_pulse.h"

static __inline__ void set_rect(ScreenRect *dst, short x0, short y0, short x1, short y1)
{
    ScreenRect rect;
    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = y1;
    *dst = rect;
}

int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade,
                   int highlight, int from_left, int below)
{
    ScreenRect rect;
    short center;
    short yy;
    int level;
    char *text;
    int width;
    int title_y;
    int option_y;

    if (choice->countdown > 0) {
        choice->countdown--;
    }
    yy = y;
    if (from_left == 0) {
        center = x + choice->countdown * 160 / 12;
    } else {
        center = x - choice->countdown * 160 / 12;
    }
    level = (fade >> 1) * (12 - choice->countdown) / 12;
    font_set_tint(menu_gray_color(level));
    font_set_face(1);
    font_set_mode(0);
    text = choice->title;
    width = font_string_width(1, text);
    if (below == 0) {
        title_y = yy - 12;
    } else {
        title_y = yy + 20;
    }
    font_print_string((int)ot, center - (width >> 1), title_y, (int)text);
    text = choice->options[0];
    width = font_string_width(1, text);
    option_y = yy + 3;
    font_print_string((int)ot, center - ((width + 96) >> 1), option_y, (int)text);
    text = choice->options[1];
    width = font_string_width(1, text);
    font_print_string((int)ot, center + ((96 - width) >> 1), option_y, (int)text);

    title_y = (level * 51) >> 7;
    set_rect(&rect, center - 96, yy, center - 1, yy + 15);
    draw_rect_outline(ot, &rect, menu_gray_color(title_y));
    set_rect(&rect, center, yy, center + 95, yy + 15);
    draw_rect_outline(ot, &rect, menu_gray_color(title_y));
    if (choice->countdown == 0) {
        if (choice->selected == 0) {
            set_rect(&rect, center - 96, yy, center - 1, yy + 15);
        } else {
            set_rect(&rect, center, yy, center + 95, yy + 15);
        }
        if (highlight == 1) {
            draw_rect_poly(ot, (unsigned int *)&rect, (menu_pulse_channel(PULSE_CH_B, fade) & 255) << 16);
        } else {
            draw_rect_poly(ot, (unsigned int *)&rect, menu_pulse_channel(PULSE_CH_B, fade) & 255);
        }
    }
    set_rect(&rect, center - 96, yy, center + 95, yy + 15);
    draw_rect_poly(ot, (unsigned int *)&rect, 0x02000000);
    add_tpage_prim(ot, 512);
}
