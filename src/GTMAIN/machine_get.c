#include <stdio.h>
#include "machine_get.h"
#include "gtmain_internal.h"
#include "race_font.h"
/* Award screen for a new machine or bonus item. */

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
#else
extern char k_gtmain_str_congratulation[];
#endif
int menu_screen_noop(void);

struct GTScreenDescriptor machine_get_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_congratulations,
#else
    k_gtmain_str_congratulation,
#endif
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

void menu_bgm_stop(void);
void menu_bgm_poll();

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
                menu_play_sfx(4);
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

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_press_any_button[];
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_get_bonus_item[];
extern char k_gtmain_str_check_your_goodies[];
extern char k_gtmain_str_get_new_machine[];
extern char k_gtmain_str_check_your_garage[];
#endif
extern char k_gtmain_machine_get_flash_colors[];
int menu_palette_color(int index, int level);
int menu_gray_color(int level);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
extern char g_gtmain_str_press_any_button[];
#endif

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

#if defined(VERSION_US) || defined(VERSION_EU)
    headline = g_gtmain_loc_string_block + 0x9ae;
    subtitle = headline + 28;
#else
    headline = k_gtmain_str_get_new_machine;
    subtitle = k_gtmain_str_check_your_garage;
#endif
    gp = &machine_get_state;
    if ((*gp)->bonus_item == 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
        headline -= 566;
        subtitle -= 567;
#else
        headline = k_gtmain_str_get_bonus_item;
        subtitle = k_gtmain_str_check_your_goodies;
#endif
    }
    font_set_face(RACE_FONT_24);
    font_set_mode(0);
    t = time >> 1;
    font_set_tint(menu_palette_color(k_gtmain_machine_get_flash_colors[(*gp)->flash], t));
    w1 = (font_string_width(3, headline) >> 1) - 160;
    font_print_string(x, y - w1, z + 96, headline);
    font_set_face(RACE_FONT_12);
    font_set_tint(menu_gray_color(t));
    w2 = (font_string_width(2, subtitle) >> 1) - 160;
    font_print_string(x, y - w2, z + 124, subtitle);
    if ((*gp)->frames >= 60) {
        font_set_face(RACE_FONT_12);
        font_set_tint(menu_pulse_color(t));
#if defined(VERSION_US) || defined(VERSION_EU)
        prompt = g_gtmain_str_press_any_button;
#else
        prompt = k_gtmain_str_press_any_button;
#endif
        w3 = (font_string_width(2, prompt) >> 1) - 160;
        font_print_string(x, y - w3, z + 204, prompt);
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_empty_machine_text[4] = "";
static const char machine_get_init_text[20] = "machine get init.\n";
#ifdef VERSION_US
const char k_gtmain_us_mc_dialog_empty_hdr[4] = "";
#else
const char k_gtmain_eu_mc_dialog_empty_hdr[4] = "";
#endif
#endif

int machine_get_init(void)
{
    machine_get_state->frames = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    printf((char *)machine_get_init_text);
#else
    printf("machine get init.\n");
#endif
    return 0;
}
