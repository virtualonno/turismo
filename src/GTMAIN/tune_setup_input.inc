#include "menu_sfx.h"
#include "gt_screen_descriptor.h"
#include "player_pad.h"
#include "tune_setting.h"
#include "scroll_menu.h"

#ifndef VERSION_US
struct PadInput;
struct TuneSettingSelection;
extern unsigned char k_gtmain_setup_suspension_slider_counts[8], k_gtmain_setup_engine_slider_counts[4], k_gtmain_setup_aero_slider_counts[4];
extern SettingItem *tune_suspension_settings[6], *tune_engine_settings[2], *tune_aero_settings[1];
extern char *k_gtmain_setup_suspension_titles[6], *k_gtmain_setup_engine_titles[2], *k_gtmain_setup_aero_titles[1];
extern char *tune_suspension_details[6], *tune_engine_details[2], *tune_aero_details[1];
extern unsigned char k_gtmain_setup_suspension_diagram_styles[8], k_gtmain_setup_engine_diagram_styles[4], k_gtmain_setup_aero_diagram_styles[4];
int tune_setting_input();
int tune_setting_draw(int ot, int origin_x, int origin_y, int screen_state, int shade);
int tune_setting_init();
struct MenuScreen g_gtmain_setup_slider_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_setup_title,
#else
    k_gtmain_jp_tune_setup_title,
#endif
    tune_setting_input,
    tune_setting_draw,
    tune_setting_init,
    menu_screen_noop,
    9,
};
extern void setup_load_all_pages(void), menu_bgm_poll(void);
struct SetupPage;
extern int tune_setting_read(int, int);

extern int tune_icon_menu_input(MenuCursor *, PadState *);
extern int setup_page_select(struct SetupPage *, PadState *);
extern int tune_setup_page(int);

int tune_setup_input(void)
{
    struct CommandInput *input = (struct CommandInput *)g_gtmain_menu_runner_ptr;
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
    menu = (struct TuneSetupMenuSelection *)&tune_setting_selection;
    if (input->active) {
        state = (struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state;
        if (!state->active) {
            menu_set_fade_speed(0);
            switch (tune_icon_menu_input((MenuCursor *)&tune_viewport_cursor, (PadState *)input->selection)) {
            case SCROLL_MENU_CANCEL:
                menu_play_sfx(MENU_SFX_BACK);
                result = 1;
                break;
            case SCROLL_MENU_NONE:
                if (input->pressed & 0x800) {
                    menu_play_sfx(MENU_SFX_SLIDE);
                    result = 6;
                    menu_stack_replace((struct GTScreenDescriptor *)&g_gtmain_change_parts_screen_desc);
                    state->active = 0;
                    break;
                }
                if (!(input->pressed & 0x20))
                    break;
                /* fall through */
            default:
                menu_play_sfx(MENU_SFX_CONFIRM);
                setup_page_reset((struct SetupPage *)tune_setup_page(*(char *)&g_gtmain_setup_selected_category));
                ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->active = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&g_gtmain_setup_selected_category;
            index = setup_page_select((struct SetupPage *)tune_setup_page(*kind), (PadState *)input->selection);
            switch (index) {
            case SCROLL_MENU_NONE:
                if (input->pressed & 0x800) {
                    menu_play_sfx(MENU_SFX_SLIDE);
                    result = 6;
                    menu_stack_replace((struct GTScreenDescriptor *)&g_gtmain_change_parts_screen_desc);
                    state->active = 0;
                    break;
                }
                if (!(input->pressed & 0x80))
                    break;
                /* fall through */
            case SCROLL_MENU_CANCEL:
                menu_play_sfx(MENU_SFX_CANCEL);
                ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->active = 0;
                break;
            default:
                switch (*kind) {
                case TUNE_SUSPENSION:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_suspension_titles[index];
                    item = (int)tune_suspension_settings[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->details = (int)tune_suspension_details[index];
                    style = k_gtmain_setup_suspension_diagram_styles[index];
                    value = k_gtmain_setup_suspension_slider_counts[index];
                    break;
                case TUNE_ENGINE:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_engine_titles[index];
                    item = (int)tune_engine_settings[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->details = (int)tune_engine_details[index];
                    style = k_gtmain_setup_engine_diagram_styles[index];
                    value = k_gtmain_setup_engine_slider_counts[index];
                    break;
                case TUNE_AERO:
                default:
                    g_gtmain_setup_slider_screen_desc.title = k_gtmain_setup_aero_titles[index];
                    item = (int)tune_aero_settings[index];
                    ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->details = (int)tune_aero_details[index];
                    style = k_gtmain_setup_aero_diagram_styles[index];
                    value = k_gtmain_setup_aero_slider_counts[index];
                    break;
                }
                ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->style = style;
                menu->item = item;
                menu->value = value;
                if (value > 2)
                    value = 2;
                menu->capped = value;
                ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->selection = index;
                result = 3;
                tune_setting_read(*(char *)&g_gtmain_setup_selected_category, index);
                menu_play_sfx(MENU_SFX_SELECT);
                menu_stack_push((struct GTScreenDescriptor *)&g_gtmain_setup_slider_screen_desc);
                break;
            }
        }
    }
    return result;
}
#ifndef VERSION_EU
extern unsigned char k_gtmain_jp_change_parts_title[];
int tune_part_summary_input(void);
int tune_part_summary_draw_jp(int, int, int, int, int);
int change_parts_init(void);
struct GTScreenDescriptor g_gtmain_change_parts_screen_desc = {
    0, (char *)k_gtmain_jp_change_parts_title, tune_part_summary_input, tune_part_summary_draw_jp, change_parts_init, menu_screen_noop, 10,
};
#endif
#endif
