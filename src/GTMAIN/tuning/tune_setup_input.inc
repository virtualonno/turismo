#include "audio/menu_sfx.h"
#include "ui/gt_screen_descriptor.h"
#include "input/player_pad.h"
#include "../tune_setting.h"
#include "ui/scroll_menu.h"

#if !GT_LOCALE_US
struct PadInput;
struct TuneSettingSelection;
struct MenuScreen g_gtmain_setup_slider_screen_desc = {
    0x200,
#if GT_LOCALE_WEST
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
struct SetupPage;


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
                setup_page_reset((struct SetupPage *)tune_setup_page(tune_viewport_cursor.cursor));
                ((struct TuneSetupMenuState *)&g_gtmain_tune_submenu_state)->active = 1;
                break;
            }
        } else {
            menu_set_fade_speed(1);
            kind = (char *)&tune_viewport_cursor.cursor;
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
                tune_setting_read(tune_viewport_cursor.cursor, index);
                menu_play_sfx(MENU_SFX_SELECT);
                menu_stack_push((struct GTScreenDescriptor *)&g_gtmain_setup_slider_screen_desc);
                break;
            }
        }
    }
    return result;
}
#if !GT_LOCALE_EU
int tune_part_summary_draw_jp(int, int, int, int, int);
struct GTScreenDescriptor g_gtmain_change_parts_screen_desc = {
    0, (char *)k_gtmain_jp_change_parts_title, tune_part_summary_input, tune_part_summary_draw_jp, change_parts_init, menu_screen_noop, 10,
};
#endif
#endif
