#include "car_preview.h"
#include "race_font.h"
#include "result_menu.h"

/* VS results screen drawing: car and course names, the result banner, the
   total time and the winner's turning car. */
#include "gtmain_internal.h"
void font_set_face(int font);
void font_set_mode(int mode);
void result_draw_names(int ot, int x, int y, int brightness);
int menu_gray_color(int level);
void font_set_tint(unsigned int rgb);
void draw_text_slide_in_fast(int ctx, int x, int y, char *text, int brightness, int frames, int color);
void result_draw_time_row(int ot, int x, int y, const char *text, int fade, int slide, int record, int lap, int alternate);

int vs_result_draw(int ot, int x, int y, int state, int brightness)
{
    struct ResultMenu *menu = &RESULT_MENU;
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    result_draw_names(ot, x + 160, y + 48, brightness);
    font_set_face(RACE_FONT_12);
    font_set_tint(menu_gray_color(brightness >> 1));
    if (RESULT_MENU.timer >= 100) {
        draw_text_slide_in_fast(ot, x + 32, y + 80, g_gtmain_str_total_time, brightness, RESULT_MENU.timer - 100, 3);
    }
    if (menu->total_slide >= 0) {
        result_draw_time_row(ot, x + 148, y + 96, menu->total_text, brightness, menu->total_slide, 0, -1, 0);
    }
    draw_car_preview(ot + 8, x + 160, y + 136, RESULT_MENU.car_yaw, 630, RESULT_MENU.new_record, 3, 2);
    return 0;
}
