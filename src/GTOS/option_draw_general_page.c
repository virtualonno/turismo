/* Option screen: the first page, 2 Player Battle (laps, tire damage, handicap), Sound and Analog Controller. */
#include "options.h"
#include "gtos_internal.h"
extern char *g_gtos_opt_tire_damage_labels[];
extern char *g_gtos_opt_handicap_labels[];
extern char *g_gtos_opt_2p_laps_labels[];
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
#if defined(VERSION_US) || defined(VERSION_EU)
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness, int selected);
#else
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness);
#endif
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

extern char k_gtos_jp_opt_sound_label[];
extern char k_gtos_jp_opt_analog_ctrl_label[];
#if defined(VERSION_US) || defined(VERSION_EU)
void options_meter_bar_draw(unsigned int *ot, int x, int y, int brightness, int value);
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected)
{
    int half;
    int headingX;
    int valueX;
    int option;
    char *heading;

    font_set_face(2);
    half = brightness >> 1;
    font_set_tint(menu_palette_color(14, half));
    headingX = x - 141;
    draw_spaced_text(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    valueX = x + 40;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(screen, valueX, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness, selected == 1);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness, selected == 2);
    font_set_face(2);
    font_set_tint(menu_palette_color(4, half));
    heading = k_gtos_jp_opt_sound_label;
    draw_spaced_text(screen, headingX, layout[52] - 16, heading, 0);
    options_meter_bar_draw(screen, valueX, layout[52], brightness, (*(struct Options **)g_gtos_options_ptr)->music);
    options_meter_bar_draw(screen, valueX, layout[53], brightness, (*(struct Options **)g_gtos_options_ptr)->effect);
    font_set_face(2);
    font_set_tint(menu_palette_color(5, half));
    draw_spaced_text(screen, headingX, layout[54] - 16, heading + 44, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness, selected == 5);
}
#else
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout)
{
    int half;
    int headingX;
    int option;

    font_set_face(2);
    half = brightness >> 1;
    font_set_tint(menu_palette_color(14, half));
    headingX = x - 141;
    draw_spaced_text(screen, headingX, layout[49] - 16, k_gtos_str_2p_battle_jp, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->laps;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(screen, x, layout[49], g_gtos_opt_2p_laps_labels[option], 0);
    option = (*(struct Options **)g_gtos_options_ptr)->tire_damage;
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_tire_damage_labels, option, 3, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->handicap;
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_handicap_labels, option, 3, brightness);
    font_set_face(2);
    font_set_tint(menu_palette_color(4, half));
    draw_spaced_text(screen, headingX, layout[52] - 16, k_gtos_jp_opt_sound_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->music;
    option_draw_choice_row(screen, x, layout[52], g_gtos_opt_on_off_labels, option, 2, brightness);
    option = (*(struct Options **)g_gtos_options_ptr)->effect;
    option_draw_choice_row(screen, x, layout[53], g_gtos_opt_on_off_labels, option, 2, brightness);
    font_set_face(2);
    font_set_tint(menu_palette_color(5, half));
    draw_spaced_text(screen, headingX, layout[54] - 16, k_gtos_jp_opt_analog_ctrl_label, 0);
    option = (*(struct Options **)g_gtos_options_ptr)->vibration;
    option_draw_choice_row(screen, x, layout[54], g_gtos_opt_on_off_labels, option, 2, brightness);
}
#endif
