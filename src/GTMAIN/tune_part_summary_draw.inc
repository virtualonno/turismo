#include "race_font.h"

#if GT_LOCALE_US
struct TuneCursorHeader;
extern char **k_gtmain_tune_group_help_tables[];
extern char g_gtmain_us_str_change_parts_help[];

struct TuneIconScrollMenu;
struct SetupPageMenu;

int tune_part_summary_draw(int ot, int x, int y, int state, int shade)
{
    int half;
    int list_y;
    char *entry;
    int selection;
    char *group;

    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    half = shade >> 1;
    font_set_tint(menu_palette_color(7, half));
    list_y = y + 0x38;
    draw_spaced_text(ot, x + 0x18, y + 0x28, car_name_by_index(g_gtmain_us_player_car_id), 0);
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    font_set_tint(menu_gray_color(half));
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, state, shade, !g_gtmain_us_tune_sub_active[0]);
    group = (char *)tune_group_menu(selection);
    setup_page_draw(ot, group, x + 0x40, list_y, state, shade, g_gtmain_us_tune_sub_active[0]);
    if (g_gtmain_us_tune_sub_active[0]) {
        tune_help_text_draw(ot, (int)k_gtmain_tune_group_help_tables[selection][(int)group[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_us_str_change_parts_help, x, y, shade);
    }
    return 0;
}
#endif

/* Change parts screen: the part group list, the chosen group and its help line. */
#if GT_LOCALE_EU
struct TuneCursorHeader;
extern char **k_gtmain_tune_group_help_tables[];
extern char g_gtmain_eu_str_change_parts_help[];
struct TuneIconScrollMenu;
struct SetupPageMenu;

int tune_part_summary_draw(int ot, int x, int y, int phase, int shade)
{
    int half;
    int title_color;
    int label_id;
    int list_y;
    int label;
    char *entry;
    int selection;
    int list_color;
    char *state;
    int picking;
    char *group;
    int in_group;
    char group_shown;

    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color(7, half);
    font_set_tint(title_color);
    label_id = g_gtmain_eu_player_car_id;
    list_y = y + 0x38;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    state = g_gtmain_eu_tune_sub_active;
    picking = *state == 0;
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, phase, shade, picking);
    group = (char *)tune_group_menu(selection);
    in_group = *state;
    setup_page_draw(ot, group, x + 0x40, list_y, phase, shade, in_group);
    group_shown = *state;

    if (group_shown) {
        tune_help_text_draw(ot, (int)k_gtmain_tune_group_help_tables[selection][(int)group[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_eu_str_change_parts_help, x, y, shade);
    }
    return 0;
}
#endif
