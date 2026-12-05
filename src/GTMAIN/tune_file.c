#include "gt_screen_descriptor.h"
#include "menu_scroll.h"
#include "gtmain_internal.h"

/* Tune details screen init: nothing to prepare. */

int tune_details_init(void)
{
    return 0;
}

/* Tune file menu: Set Up, Change Parts, Save and Load Setting, and the screens they open. */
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

#else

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
            menu_play_sfx(4);
            result = 1;
            break;
        case TUNE_FILE_ACT_SAVE:
            menu_play_sfx(4);
            mc_prepare_setting_file((int)menu_bgm_poll, 0);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_LOAD:
            *(char *)&g_gtmain_tune_mc_reload_pending = 1;
            menu_play_sfx(4);
            mc_prepare_setting_file((int)menu_bgm_poll, 1);
            mc_set_draw_callback(tune_part_sprites_draw);
            screen = &memcard_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_SETUP:
            menu_play_sfx(4);
            screen = &tune_setup_screen;
            menu_stack_push(screen);
            result = 3;
            break;
        case TUNE_FILE_ACT_CHANGE_PARTS:
            menu_play_sfx(4);
            screen = &g_gtmain_change_parts_screen_desc;
            menu_stack_push(screen);
            result = 3;
            break;
        }
    }
    return result;
}

#include <sys/types.h>
#include <stdio.h>
#include "scroll_menu.h"
#include "gtmain_internal.h"

extern struct ScrollMenu tune_file_menu;
extern char *tune_file_help[];
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);

int tune_file_draw(int ot, int x, int y, int fb_y, int shade)
{
    scroll_menu_draw(ot, &tune_file_menu, x + 0x4a, y + 0x50, fb_y, shade, 0, 0);
    tune_help_text_draw(ot, tune_file_help[tune_file_menu.selected], x, y, shade);
    draw_car_course_names(ot, x, y, shade);
    tune_part_sprites_draw(ot, x, y, shade);
    return 0;
}

/* Tune file menu init: the last row reads Return, or Start with the cursor on it in mode 2. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_start[];
extern char k_gtmain_pit_str_return[];
#endif
extern int g_gtmain_tune_file_return_label_ptr;
extern int g_gtmain_tune_file_menu_cursor;
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_menu_start[];
#endif

int tune_file_init(void)
{
    int menu;
    int mode;

    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    tune_car_info_init();
    menu = (int)(char *)&tune_file_menu;
    scroll_menu_reset_gtmain(menu);
    mode = *(char *)&g_gtmain_pit_menu_status;
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_tune_file_return_label_ptr = (int)(g_gtmain_str_menu_start + 1540);
#else
    g_gtmain_tune_file_return_label_ptr = (int)k_gtmain_pit_str_return;
#endif
    if (mode == 2) {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_tune_file_return_label_ptr = (int)g_gtmain_str_menu_start;
#else
        g_gtmain_tune_file_return_label_ptr = (int)k_gtmain_str_start;
#endif
        *(char *)&g_gtmain_tune_file_menu_cursor = 4;
        scroll_menu_sync_previous_gtmain(menu);
        menu_bgm_play(0x10);
        set_part_masks();
    }
    printf((int)"setting page.\n");
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#include "tune_setup_page_us.inc"
#else
#include "tune_setup_page.inc"
#endif
#include "tune_setup_input.inc"
#if defined(VERSION_US) || defined(VERSION_EU)
#include "tune_screen_draw.inc"
#else
#include "tune_screen_draw_jp.inc"
#endif
#include "machine_status_init.inc"
#if defined(VERSION_US) || defined(VERSION_EU)
#include "tune_setup_page.inc"
#else
#include "tune_group_menu.inc"
#endif
#include "tune_part_summary_input.inc"
#if defined(VERSION_US) || defined(VERSION_EU)
#include "tune_part_summary_draw.inc"
#else
#include "tune_part_summary_draw_jp.inc"
#endif
#include "tune_part_list.inc"
