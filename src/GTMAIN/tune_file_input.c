/* Tune file menu: Set Up, Change Parts, Save and Load Setting, and the screens they open. */
#include "menu_scroll.h"
#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"
extern struct ScrollMenu tune_file_menu;
extern struct GTScreenDescriptor memcard_screen;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_setup_title[];
#else
extern char k_gtmain_jp_tune_setup_title[];
#endif

#if defined(VERSION_US)
int tune_setup_input_us(void);
#else
int tune_setup_input(void);
#endif
int tune_screen_draw(int, int, int, int, int);

struct GTScreenDescriptor tune_setup_screen = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_setup_title,
#else
    k_gtmain_jp_tune_setup_title,
#endif
#if defined(VERSION_US)
    tune_setup_input_us,
#else
    tune_setup_input,
#endif
    tune_screen_draw,
    machine_status_init,
    menu_screen_noop,
    9,
};
#if defined(VERSION_US) || defined(VERSION_EU)
struct SetupPage;
extern struct SetupPage setup_suspension_page, setup_engine_page, setup_aero_page;
struct SetupPage *tune_setup_pages[3] = {
    &setup_suspension_page, &setup_engine_page, &setup_aero_page,
};
#ifdef VERSION_US
asm("\t.globl g_gtmain_unit_torque_kgm_slash\ng_gtmain_unit_torque_kgm_slash = tune_setup_pages\n");
#else
asm("\t.globl g_gtmain_eu_tune_setup_pages\ng_gtmain_eu_tune_setup_pages = tune_setup_pages\n");
#endif
#endif
extern struct GTScreenDescriptor g_gtmain_change_parts_screen_desc;


enum {
    TUNE_FILE_ACT_CANCEL = -2,
    TUNE_FILE_ACT_SETUP = 0,
    TUNE_FILE_ACT_CHANGE_PARTS = 1,
    TUNE_FILE_ACT_SAVE = 2,
    TUNE_FILE_ACT_LOAD = 3,
    TUNE_FILE_ACT_EXIT = 4
};

int tune_file_input(void)
{
    char *input = (char *)g_gtmain_menu_runner_ptr;
    int result;
    char *flag;
    struct GTScreenDescriptor *screen;

    menu_bgm_poll();
    result = 0;
    if (*input != 0) {
        flag = (char *)&g_gtmain_tune_mc_reload_pending;
        if (*flag != 0) {
            rebuild_player_car_spec();
            *flag = 0;
        }
        menu_set_fade_speed(1);
        switch (scroll_menu_input(&tune_file_menu, (unsigned short *)(input + 2))) {
        case TUNE_FILE_ACT_EXIT:
        case TUNE_FILE_ACT_CANCEL:
            menu_play_sfx_gtmain(4);
            result = 1;
            break;
        case TUNE_FILE_ACT_SAVE:
            menu_play_sfx_gtmain(4);
            mc_prepare_setting_file((int)menu_bgm_poll, 0);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_LOAD:
            *(char *)&g_gtmain_tune_mc_reload_pending = 1;
            menu_play_sfx_gtmain(4);
            mc_prepare_setting_file((int)menu_bgm_poll, 1);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_SETUP:
            menu_play_sfx_gtmain(4);
            screen = &tune_setup_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_CHANGE_PARTS:
            menu_play_sfx_gtmain(4);
            screen = &g_gtmain_change_parts_screen_desc;
            menu_stack_push(screen);
            result = 3;
            break;
        }
    }
    return result;
}
