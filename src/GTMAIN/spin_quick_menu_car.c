#include "gtmain_internal.h"

void spin_quick_menu_car(void)
{
    short v = g_gtmain_quick_menu_car_yaw + 10;
    g_gtmain_quick_menu_car_yaw = v;
    if (v >= 4096) {
        g_gtmain_quick_menu_car_yaw = v - 4096;
    }
}

/* Car and course labels above the race menu. */

extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
char *strip_arcade_course_prefix(char *name);
int menu_palette_color(int index, int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int face, char *text, int spacing);
int car_name_by_index(int car_index);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int course_name_by_index(int course_index);

void draw_race_menu_names(int ot, int x, int y, int shade, int show_course)
{
    enum { LABEL_FONT = 1 };
    int car_name;
    int course_name;

    font_set_face(LABEL_FONT);
    font_set_mode(0);
    font_set_tint(menu_palette_color(7, shade >> 1));
    car_name = car_name_by_index(g_gtmain_player_car_ids[0]);
    draw_spaced_text(ot, 160 + x - (font_text_width_spaced(LABEL_FONT, car_name, 0) >> 1), y + 48, car_name, 0);
    if (show_course != 0) {
        course_name = (int)strip_arcade_course_prefix((char *)course_name_by_index(current_course));
        draw_spaced_text(ot, 160 + x - (font_text_width_spaced(LABEL_FONT, course_name, 0) >> 1), y + 57, course_name, 0);
    }
}
