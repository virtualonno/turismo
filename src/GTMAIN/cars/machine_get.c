#include "font/font_glyph.h"
#include "gt_config.h"
#include <stdio.h>
#include "../machine_get.h"
#include "../gtmain_internal.h"
#include "../race_font.h"
#include "../gtmain_data_externs.h"
/* Award screen for a new machine or bonus item. */

#if GT_LOCALE_WEST
#define MACHINE_GET_SCREEN_TITLE g_gtmain_str_congratulations
#define MACHINE_GET_INIT_LABELS(h, s) \
    (h) = g_gtmain_loc_string_block + 0x9ae; \
    (s) = (h) + 28
#define MACHINE_GET_BONUS_LABELS(h, s) \
    (h) -= 566; \
    (s) -= 567
#define MACHINE_GET_PROMPT_TEXT g_gtmain_str_press_any_button
#else
#define MACHINE_GET_SCREEN_TITLE k_gtmain_str_congratulation
#define MACHINE_GET_INIT_LABELS(h, s) \
    (h) = k_gtmain_str_get_new_machine; \
    (s) = k_gtmain_str_check_your_garage
#define MACHINE_GET_BONUS_LABELS(h, s) \
    (h) = k_gtmain_str_get_bonus_item; \
    (s) = k_gtmain_str_check_your_goodies
#define MACHINE_GET_PROMPT_TEXT k_gtmain_str_press_any_button
#endif

struct GTScreenDescriptor machine_get_screen = {
    0x200,
    MACHINE_GET_SCREEN_TITLE,
    machine_get_update,
    machine_get_draw,
    machine_get_init,
    menu_screen_noop,
    18,
};

void machine_get_setup(MachineGetState *state, int stop_music, struct GTScreenDescriptor *next_screen, int screen_mode_id, int bonus_item)
{
    MachineGetState **active_state;

    active_state = &machine_get_state;
    *active_state = state;
    state->stop_music = stop_music;
    (*active_state)->next_screen = next_screen;
    (*active_state)->bonus_item = bonus_item;
    machine_get_screen.banner_palette = screen_mode_id;
}

int machine_get_update(void)
{
    struct PadInput *pad;
    MachineGetState **state;
    int result;

    pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    menu_bgm_poll();
    result = 0;
    if (pad->valid != 0) {
        state = &machine_get_state;
        (*state)->flash++;
        (*state)->flash &= 1;
        if ((*state)->frames == 60) {
            if ((pad->pressed & 0xff0f) != 0) {
                menu_play_sfx(MENU_SFX_SELECT);
                menu_stack_push((*state)->next_screen);
                result = 3;
                if ((*state)->stop_music != 0) {
                    menu_bgm_stop();
                }
            }
        } else {
            (*state)->frames++;
        }
    }
    return result;
}


int machine_get_draw(int x, int y, int z, int unused, int time)
{
    int t;
    char *headline;
    char *subtitle;
    char *prompt;
    MachineGetState **gp;
    int w1;
    int w2;
    int w3;

    MACHINE_GET_INIT_LABELS(headline, subtitle);
    gp = &machine_get_state;
    if ((*gp)->bonus_item == 1) {
        MACHINE_GET_BONUS_LABELS(headline, subtitle);
    }
    font_set_face(RACE_FONT_24);
    font_set_mode(0);
    t = time >> 1;
    font_set_tint(menu_palette_color(k_gtmain_machine_get_flash_colors[(int)(*gp)->flash], t));
    w1 = (font_string_width(FONT_FACE_24, headline) >> 1) - 160;
    font_print_string(x, y - w1, z + 96, headline);
    font_set_face(RACE_FONT_12);
    font_set_tint(menu_gray_color(t));
    w2 = (font_string_width(FONT_FACE_12, subtitle) >> 1) - 160;
    font_print_string(x, y - w2, z + 124, subtitle);
    if ((*gp)->frames >= 60) {
        font_set_face(RACE_FONT_12);
        font_set_tint(menu_pulse_color(t));
        prompt = MACHINE_GET_PROMPT_TEXT;
        w3 = (font_string_width(FONT_FACE_12, prompt) >> 1) - 160;
        font_print_string(x, y - w3, z + 204, prompt);
    }
    return 0;
}

#if GT_LOCALE_WEST
const char g_empty_machine_text[4] = "";
static const char machine_get_init_text[20] = "machine get init.\n";
#endif

int machine_get_init(void)
{
    machine_get_state->frames = 0;
#if GT_LOCALE_WEST
    printf((char *)machine_get_init_text);
#else
    printf("machine get init.\n");
#endif
    return 0;
}
