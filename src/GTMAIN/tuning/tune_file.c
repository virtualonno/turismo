/* Tune details screen init: nothing to prepare. */
#include "gt_config.h"
#include "ui/gt_screen_descriptor.h"
#include "../menu_scroll.h"
#include "../gtmain_internal.h"
#include "tuning/tuning_decls.h"
#include "memcard/mc_screen_state.h"
#include <sys/types.h>
#include <stdio.h>
#include "ui/scroll_menu.h"
#include "font/font_glyph.h"
#include "graphics/ordering_table.h"
#include "graphics/texture_sprite.h"
#include "parts/parts_decls.h"
#include "ui/ui_decls.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_data_externs.h"


int tune_details_init(void)
{
    return 0;
}

/* Tune file menu: Set Up, Change Parts, Save and Load Setting, and the screens they open. */

#if GT_LOCALE_US
int tune_setup_input_us(void);
#define TUNE_SETUP_INPUT_FN tune_setup_input_us
#else
int tune_setup_input(void);
#define TUNE_SETUP_INPUT_FN tune_setup_input
#endif
#if GT_LOCALE_WEST
#define TUNE_SETUP_SCREEN_TITLE g_gtmain_str_tune_setup_title
#define TUNE_FILE_RETURN_LABEL  (g_gtmain_str_menu_start + 1540)
#define TUNE_FILE_START_LABEL   g_gtmain_str_menu_start
#else
#define TUNE_SETUP_SCREEN_TITLE k_gtmain_jp_tune_setup_title
#define TUNE_FILE_RETURN_LABEL  k_gtmain_pit_str_return
#define TUNE_FILE_START_LABEL   k_gtmain_str_start
#endif
int tune_screen_draw(int, int, int, int, int);

struct GTScreenDescriptor tune_setup_screen = {
    0,
    TUNE_SETUP_SCREEN_TITLE,
    TUNE_SETUP_INPUT_FN,
    tune_screen_draw,
    machine_status_init,
    menu_screen_noop,
    9,
};
#if GT_LOCALE_WEST
struct SetupPage;
struct SetupPage *tune_setup_pages[3] = {
    &setup_suspension_page, &setup_engine_page, &setup_aero_page,
};
#endif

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
            menu_play_sfx(MENU_SFX_SELECT);
            result = 1;
            break;
        case TUNE_FILE_ACT_SAVE:
            menu_play_sfx(MENU_SFX_SELECT);
            mc_prepare_setting_file((int)menu_bgm_poll, 0);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_LOAD:
            *(char *)&g_gtmain_tune_mc_reload_pending = 1;
            menu_play_sfx(MENU_SFX_SELECT);
            mc_prepare_setting_file((int)menu_bgm_poll, 1);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_SETUP:
            menu_play_sfx(MENU_SFX_SELECT);
            screen = &tune_setup_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_CHANGE_PARTS:
            menu_play_sfx(MENU_SFX_SELECT);
            screen = &g_gtmain_change_parts_screen_desc;
            menu_stack_push(screen);
            result = 3;
            break;
        }
    }
    return result;
}



int tune_file_draw(int ot, int x, int y, int fb_y, int shade)
{
    scroll_menu_draw(ot, &tune_file_menu, x + 0x4a, y + 0x50, fb_y, shade, 0, 0);
    tune_help_text_draw(ot, tune_file_help[tune_file_menu.selected], x, y, shade);
    draw_car_course_names(ot, x, y, shade);
    tune_part_sprites_draw(ot, x, y, shade);
    return 0;
}

/* Tune file menu init: the last row reads Return, or Start with the cursor on it in mode 2. */


int tune_file_init(void)
{
    int menu;
    int mode;

    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    tune_car_info_init();
    menu = (int)(char *)&tune_file_menu;
    scroll_menu_reset_gtmain(menu);
    mode = *(char *)&g_gtmain_pit_menu_status;
    (tune_file_items + 4)->data = TUNE_FILE_RETURN_LABEL;
    if (mode == 2) {
        (tune_file_items + 4)->data = TUNE_FILE_START_LABEL;
        tune_file_menu.selected = TUNE_FILE_ACT_EXIT;
        scroll_menu_sync_previous_gtmain(menu);
        menu_bgm_play(0x10);
        set_part_masks();
    }
    printf((int)"setting page.\n");
    return 0;
}

#if GT_LOCALE_WEST
#include "tune_setup_page_us.inc"
#else
#include "tune_setup_page.inc"
#endif
#include "tune_setup_input.inc"
#if GT_LOCALE_WEST
#include "tune_screen_draw.inc"
#else
#include "tune_screen_draw_jp.inc"
#endif
#include "machine_status_init.inc"
#if GT_LOCALE_WEST
#include "tune_setup_page.inc"
#else
#include "tune_group_menu.inc"
#endif
#include "tune_part_summary_input.inc"
#if GT_LOCALE_WEST
#include "tune_part_summary_draw.inc"
#else
#include "tune_part_summary_draw_jp.inc"
#endif
#include "tune_part_list.inc"
