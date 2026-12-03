#include "gtos_internal.h"

extern char *g_gtos_opt_page_titles[];
extern signed char g_gtos_option_subpage_active;
int menu_gray_color(int gray);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

void draw_pad_config_title(int mode, int screen, int x, int y, int brightness)
{
    int color;
    char *title;

    font_set_face(3);
    switch (mode) {
    case 0:
    case 1:
    case 3:
    case 4:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_color(brightness >> 1);
            else
                result = menu_gray_color(brightness >> 2);
            color = result;
        }
        break;
    default:
        {
            int result;
            if (*(char *)&g_gtos_option_subpage_active == 0)
                result = menu_pulse_color(brightness >> 1);
            else
                result = menu_gray_color(brightness >> 3);
            color = result;
        }
        break;
    }
    font_set_tint(color);
    title = g_gtos_opt_page_titles[mode];
    draw_spaced_text(screen + 4, x - (font_text_width_spaced(3, title, 0) >> 1), y + 0x30, title, 0);
}
