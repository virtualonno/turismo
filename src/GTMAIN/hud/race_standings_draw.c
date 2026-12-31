/* The race standings list: each car's place and name, the leader's total time
   and every other car's gap to it ("Running..." until it finishes). */
#include "font/font_glyph.h"
#include "gt_config.h"
#include "../gtmain_internal.h"
#include "../car_physics.h"
#include "gt_crt.h"
#include "../race_font.h"
#include "font/font_decls.h"
#include "race/race_decls.h"
#include "../gtmain_domain_decls.h"

signed char g_gtmain_champ_place_points[20] = { 9, 6, 4, 3, 2, 1 };
int g_gtmain_race_order_list_head = 0;
int g_gtmain_champ_standings_head = 0;
#if GT_LOCALE_WEST
void font_set_spacing_west(int);
#define RACE_STANDINGS_SET_SPACING(sp) font_set_spacing_west(sp)
#else
#define RACE_STANDINGS_SET_SPACING(sp) font_set_spacing(sp)
#endif

void draw_race_standings(int ot, int y, int rows)
{
    CarSlot *car;
    int leader_time;
    int place;
    int tint;
    int name;
    int time;
    char text[64];
    int gap;
    int seconds;

    font_set_face(RACE_FONT_12);
    RACE_STANDINGS_SET_SPACING(10);
    car = (CarSlot *)g_gtmain_race_order_list_head;
    leader_time = car->finish_time;
    if (car != 0) {
        place = 0;
        for (;;) {
            if ((unsigned char)(place < rows) != 0) {
                tint = 0x808080;
                if (car->driver == 1) {
                    tint = 0x808000;
                }
                font_set_tint(tint);
                text[0] = (char)(place + '1');
                text[1] = 0;
                font_draw_mono_string(ot, 0x10, y, text);
                name = car_name_by_index(car->car_index);
                font_print_string(ot, 0x20, y, name);
                time = leader_time;
                if (place != 0) {
                    if (car->finish_time == -1) {
#if GT_LOCALE_WEST
                        crt_sprintf_gtos_alias(text, g_gtmain_eu_hud_locale_text_bank + 0x20f);
#else
                        crt_sprintf_gtos_alias(text, "Running...");
#endif
                        font_print_string(ot, 0x130 - font_string_width(FONT_FACE_12, text), y, text);
                        goto next;
                    }
                    time = car->finish_time - leader_time;
                }
                if (place == 0) {
                    format_race_time(text, time);
                } else {
                    gap = time;
                    if ((unsigned char)(gap > 0x5f5e0ff) != 0) {
                        gap = 0x5f5e0ff;
                    }
                    seconds = gap / 1000;
                    crt_sprintf_gtos_alias(text, "%+5d'%03d\"", seconds, gap % 1000);
                }
                font_draw_mono_string(ot, 0xcc, y, text);
next:
                y += 0x12;
                car = car->race_next;
                ++place;
                if (car != 0) {
                    continue;
                }
            }
            break;
        }
    }
}
