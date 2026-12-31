#include "font/font_glyph.h"
#include "gt_config.h"
#include "../car_spec.h"
#include "../menu_list.h"
#include "graphics/texture_sprite.h"
#include "../gtos_internal.h"
#include "screens/choice.h"
#include "../gtos_data_externs.h"


/* Keep int shade here: unsigned char parameter adds andi 0xff at both call sites. */

#if GT_LOCALE_US
#define CHANGE_COLOR_TEXT g_gtos_us_change_color_label
#elif GT_LOCALE_EU
#define CHANGE_COLOR_TEXT g_gtos_eu_change_color_label
#else
#define CHANGE_COLOR_TEXT "Change Color"
#endif

enum {
    CAR_SEL_STEP_MODEL = 1,
    CAR_SEL_STEP_HANDLING = 2,
    CAR_SEL_STEP_TRANSMISSION = 3
};

int machine_select_draw(int ot, int x, int y, int unused, int alpha)
{
    struct Info draw;
    TextureSprite *spr;
    int color;
    short *timer;
    int opacity;

    int mode = g_gtos_car_sel_step_p1[0];

    switch (mode) {
    case CAR_SEL_STEP_MODEL:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, mode);
        break;
    case CAR_SEL_STEP_HANDLING:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, 0);
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_handling_choice_p1, x + 160, y + 200, alpha, 1, 0, 0);
        break;
    case CAR_SEL_STEP_TRANSMISSION:
    default:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, 0);
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_gear_choice_p1, x + 160, y + 200, alpha, 0, 0, 0);
        break;
    }
    draw_machine_card_overlay(ot, &draw, (int)g_gtos_car_sel_p1_stats, 0, 1, 128, y + 118, -32,
                  y + 208, 0, -144, y + 208, 27, y + 198);
    if (draw.previous >= 0) {
        opacity = draw.prev_alpha >> 1;
        spr = &g_gtos_arcade_maker_logo_sprites[((signed char *)g_gtos_arcade_car_spec_table)[g_gtos_menu_cmd_maker_p1[0] * 40 + draw.previous * 10]];
        draw_sprite(spr, (unsigned int *)ot, draw.prev_x - (spr->w >> 1), y + 46, opacity);
    }
    opacity = draw.alpha >> 1;
    spr = &g_gtos_arcade_maker_logo_sprites[((signed char *)g_gtos_arcade_car_spec_table)[g_gtos_menu_cmd_maker_p1[0] * 40 + draw.current * 10]];
    draw_sprite(spr, (unsigned int *)ot, draw.x - (spr->w >> 1), y + 46, opacity);
    if (g_gtos_car_sel_step_p1[0] == CAR_SEL_STEP_MODEL) {
        color = menu_palette_color(0, alpha);
        if (g_gtos_car_sel_color_count[0] >= 2) {
            if (blink_on != 0) {
                draw_arrow_up(ot, draw.x - 136, y + 180, color);
                draw_arrow_down(ot, draw.x - 136, y + 204, color);
            }
            font_set_tint(menu_gray_color(alpha >> 2));
            font_set_face(FONT_FACE_8);
            font_set_mode(0);
            draw_spaced_text(ot, draw.x - 144, y + 188, (int)CHANGE_COLOR_TEXT, 0);
        }
    }
    timer = &g_gtos_car_sel_rot_angle[0];
    draw_player_car(ot, draw.x, y + 148, 0, g_gtos_car_sel_color_idx[0], *timer, 570, 3);
    *timer += 10;
    if (*timer >= 4096) {
        *timer = 0;
    }
    return 0;
}
