/* Option screen: the screen's table and its View Status page (view position, chase view, course map, view volume). */
#include "options.h"
#include "gtos_internal.h"
extern char *g_gtos_opt_view_pos_labels_jp[];
extern char *g_gtos_opt_chase_view_labels_jp[];
extern char k_gtos_jp_opt_view_status_label[];
extern char g_gtos_strings_jp[];
int option_screen_update(void);
int option_screen_enter(void);
int menu_screen_noop(void);
void *g_gtos_options_screen[7] = {
    (void *)0x200, g_gtos_strings_jp + 0x1408, (void *)option_screen_update, (void *)option_screen_draw,
    (void *)option_screen_enter, (void *)menu_screen_noop, (void *)0x10,
};

int menu_palette_color(int index, int level);
int option_draw_choice_row(int screen, int x, int y, int *labels, int option, int count, int brightness);
int draw_text_kerned(int ot, int x, int y, int text, int spacing);
void bmp_font_select(int font);
void bmp_font_set_color(unsigned int rgb);

int option_draw_view_page(int screen, int x, int unused, int brightness, short *layout)
{
    struct Options **options = (struct Options **)g_gtos_options_ptr;

    bmp_font_select(2);
    bmp_font_set_color(menu_palette_color(2, brightness >> 1));
    draw_text_kerned(screen, x - 141, layout[49] - 16, k_gtos_jp_opt_view_status_label, 0);
    option_draw_choice_row(screen, x, layout[49], g_gtos_opt_view_pos_labels_jp, (*options)->view_position, 2, brightness);
    option_draw_choice_row(screen, x, layout[50], g_gtos_opt_chase_view_labels_jp, (*options)->chase_view, 3, brightness);
    option_draw_choice_row(screen, x, layout[51], g_gtos_opt_on_off_labels, (*options)->course_map, 2, brightness);
    return option_draw_choice_row(screen, x, layout[52], g_gtos_opt_view_vol_cfg_jp, option_view_volume_index((*options)->view_volume), 3, brightness);
}
