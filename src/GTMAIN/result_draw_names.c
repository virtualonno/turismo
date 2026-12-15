#include "race_font.h"
#include "result_menu.h"

/* Results screens: the car and course names, each centred on x. */
int menu_palette_color(int index, int level);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *text);

void result_draw_names(int ot, int x, int y, int brightness)
{
    int color;

    color = menu_palette_color(7, brightness >> 1);
    font_set_tint(color);
    font_print_string(ot, x - (font_string_width(RACE_FONT_8, RESULT_MENU.car_name) >> 1), y, RESULT_MENU.car_name);
    font_print_string(ot, x - (font_string_width(RACE_FONT_8, RESULT_MENU.course_name) >> 1), y + 8, RESULT_MENU.course_name);
}
