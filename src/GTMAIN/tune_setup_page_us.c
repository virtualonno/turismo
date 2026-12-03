#include "player_pad.h"
#include "tune_setting.h"
#include "race_font.h"

#ifdef VERSION_US
extern int g_gtmain_unit_torque_kgm_slash;
int tune_setup_page(int index)
{
    return ((int *)&g_gtmain_unit_torque_kgm_slash)[index];
}
#endif

#ifdef VERSION_US
extern char *g_gtmain_us_menu_command_input_ptr;
extern char g_gtmain_us_tune_sub_active[];
extern int g_gtmain_active_slider_menu;
extern unsigned char k_gtmain_setup_suspension_slider_counts[8], k_gtmain_setup_engine_slider_counts[4], k_gtmain_setup_aero_slider_counts[4];
extern int k_gtmain_setup_suspension_slider_ptrs[6], k_gtmain_setup_engine_slider_ptrs[2], k_gtmain_setup_aero_slider_ptrs[1];
extern char *k_gtmain_setup_suspension_titles[6], *k_gtmain_setup_engine_titles[2], *k_gtmain_setup_aero_titles[1];
extern int k_gtmain_setup_suspension_descs[6], k_gtmain_setup_engine_descs[2], k_gtmain_setup_aero_descs[1];
extern unsigned char k_gtmain_setup_suspension_diagram_styles[8], k_gtmain_setup_engine_diagram_styles[4], k_gtmain_setup_aero_diagram_styles[4];
extern char g_gtmain_us_tune_category_cursor[];
extern char g_gtmain_us_tune_category_index[];
extern char g_gtmain_str_tune_setup_title[];
int tune_setting_input();
int tune_setting_draw();
int tune_setting_init();
int menu_screen_noop();
struct MenuScreen g_gtmain_str_max_power = {
    0x200,
    g_gtmain_str_tune_setup_title,
    tune_setting_input,
    tune_setting_draw,
    tune_setting_init,
    menu_screen_noop,
    9,
};
extern char g_gtmain_btn_label_l1[28];
extern void setup_load_all_pages(void), menu_bgm_poll(void);
extern void menu_set_fade_speed(int), menu_play_sfx_gtmain(int);
extern void menu_stack_replace(int);
extern int menu_stack_push(int);
extern int tune_setting_read(int, int);
extern void setup_page_reset(int);


extern int tune_icon_menu_input(MenuCursor *, PadState *);
struct SetupPage;
extern int setup_page_select(struct SetupPage *, PadState *);
extern int tune_setup_page(int);

int tune_setup_input_us(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_us_menu_command_input_ptr;
    int result = 0;
    int index;
    int item;
    int value;
    unsigned char style;

    struct TuneSetupMenuSelection *menu;
    struct TuneSetupMenuState *state;
    char *kind;

    setup_load_all_pages();
    menu_bgm_poll();
    menu = (struct TuneSetupMenuSelection *)&g_gtmain_active_slider_menu;
    if (input->active) {
        state = (struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active;
        if (!state->active) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)g_gtmain_us_tune_category_cursor, (PadState *)input->selection)) {
            case -2:
                menu_play_sfx_gtmain(2);
                result = 1;
                break;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_btn_label_l1);
                    state->active = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx_gtmain(5);
                setup_page_reset(tune_setup_page(*(char *)&g_gtmain_us_tune_category_index));
                ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->active = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_us_tune_category_index;
            index = setup_page_select((struct SetupPage *)tune_setup_page(*kind), (PadState *)input->selection);
            switch (index) {
            case -2:
                goto back;
            case -1:
                if (input->pressed & 0x800) {
                    menu_play_sfx_gtmain(1);
                    result = 6;
                    menu_stack_replace((int)g_gtmain_btn_label_l1);
                    state->active = 0;
                } else if (input->pressed & 0x80) {
                back:
                    menu_play_sfx_gtmain(3);
                    ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->active = 0;
                }
                break;
            default:
                switch (*kind) {
                case 0:
                    g_gtmain_str_max_power.title = k_gtmain_setup_suspension_titles[index];
                    item = k_gtmain_setup_suspension_slider_ptrs[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->details = k_gtmain_setup_suspension_descs[index];
                    style = k_gtmain_setup_suspension_diagram_styles[index];
                    value = k_gtmain_setup_suspension_slider_counts[index];
                    break;
                case 1:
                    g_gtmain_str_max_power.title = k_gtmain_setup_engine_titles[index];
                    item = k_gtmain_setup_engine_slider_ptrs[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->details = k_gtmain_setup_engine_descs[index];
                    style = k_gtmain_setup_engine_diagram_styles[index];
                    value = k_gtmain_setup_engine_slider_counts[index];
                    break;
                case 2:
                default:
                    g_gtmain_str_max_power.title = k_gtmain_setup_aero_titles[index];
                    item = k_gtmain_setup_aero_slider_ptrs[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->details = k_gtmain_setup_aero_descs[index];
                    style = k_gtmain_setup_aero_diagram_styles[index];
                    value = k_gtmain_setup_aero_slider_counts[index];
                    break;
                }
                ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->style = style;
                menu->item = item;
                menu->value = value;
                if (value > 2)
                    value = 2;
                menu->capped = value;
                ((struct TuneSetupMenuState *)&g_gtmain_us_tune_sub_active)->selection = index;
                result = 3;
                tune_setting_read(*(char *)&g_gtmain_us_tune_category_index, index);
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)&g_gtmain_str_max_power);
                break;
            }
        }
    }
    return result;
}
#endif

/* Tune screen (North America): the setup list, the chosen page and its help line. */
#ifdef VERSION_US
extern char g_gtmain_us_tune_category_index[];
extern int *g_gtmain_us_setup_help_pages[];
extern char g_gtmain_us_tune_sub_active[];
extern short g_gtmain_us_player_car_id;
extern char g_gtmain_us_str_tune_setup_help[];
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
void tune_help_text_draw();
int tune_setup_page();
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index();
void font_set_face();
void font_set_mode();
void font_set_tint();

int tune_screen_draw(int ot, int x, int y, int fb_y, int shade)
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
    int page;
    int in_page;
    char page_shown;

    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color_gtmain(7, half);
    font_set_tint(title_color);
    label_id = g_gtmain_us_player_car_id;
    list_y = y + 0x38;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    entry = g_gtmain_us_tune_category_index;
    selection = *entry;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    state = g_gtmain_us_tune_sub_active;
    picking = *state == 0;
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, fb_y, shade, picking);
    page = tune_setup_page(selection);
    in_page = *state;
    setup_page_draw(ot, page, x + 0x40, list_y, fb_y, shade, in_page);
    page_shown = *state;

    if (page_shown) {
        tune_help_text_draw(ot, g_gtmain_us_setup_help_pages[selection][((char *)page)[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_us_str_tune_setup_help, x, y, shade);
    }
    return 0;
}
#endif

#ifdef VERSION_EU
extern int g_gtmain_eu_tune_setup_pages;
int tune_setup_page(int index)
{
    return ((int *)&g_gtmain_eu_tune_setup_pages)[index];
}
#endif
