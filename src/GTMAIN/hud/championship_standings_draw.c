/* Draws the championship standings: each car's place, name and points, player 1's car in yellow. */
#include "font/font_glyph.h"
#include "gt_config.h"
#include "../car_physics.h"
#include "../replay_session_state.h"
#include "gt_crt.h"
#include "../gtmain_internal.h"
#include "../race_font.h"
#include "car/car_decls.h"
#include "render/shadow.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_data_externs.h"


void draw_championship_standings(int ot, int y, int rows, int totals_only)
{
    CarSlot *car;
    int row;
    int highlight;
    char text[64];

    font_set_face(RACE_FONT_12);
    car = (CarSlot *)g_gtmain_champ_standings_head;
    if (car != 0) {
        row = 0;
        highlight = 1;
        /* explicit loop-break header preserves GCC 2.7.2 branch layout */
        for (;;) {
            if (row < rows) {
                font_set_tint(car->driver == highlight ? 0x808000 : 0x808080);
                text[0] = row + '1';
                text[1] = 0;
                font_print_string(ot, 0x10, y, text);
                font_print_string(ot, 0x20, y, car_name_by_index(car->car_index));
                if (totals_only == 0) {
                    crt_sprintf_gtos_alias(text, "%d+%dpts", car->champ_points,
                                           g_gtmain_champ_place_points[car->race_place]);
                } else {
                    crt_sprintf_gtos_alias(text, "%dpts", car->champ_points);
                }
                font_print_string(ot, 0x130 - font_string_width(FONT_FACE_12, text), y, text);
                y += 0x12;
                car = car->next;
                row++;
                if (car != 0) {
                    continue;
                }
            }
            break;
        }
    }
}

#if GT_LOCALE_JP
#include "gtmain_replay_course_names_jp.inc"
#endif
#include "car_camera_sort.inc"
#include "car_render_lighting.inc"
#include "car_model_draw.inc"
#include "race_cars_draw.inc"
#include "ghost_replay_update.inc"
#include "course_car_lighting.inc"
#if GT_LOCALE_WEST
#include "replay_car_count_west.inc"
#endif
#include "race_car_models_load.inc"
#include "trophy_models_load.inc"
#include "championship_theme.inc"
