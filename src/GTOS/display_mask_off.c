#include <sys/types.h>
#include <libetc.h>
#include "gtos_internal.h"
/* Display blanking: turns the display off after the next vertical blank. */


void display_mask_off(void)
{
    VSync(0);
    disp_set_mask(0);
}

#ifdef VERSION_US
extern unsigned char g_gtos_us_selected_language;
extern unsigned char g_gtos_us_boot_resume_target;
extern char g_gtos_us_menu_entered_flag;
extern int g_gtos_title_cursor_index_us;
#define g_gtos_title_next_action g_gtos_us_boot_resume_target
#define g_gtos_exec_launch_kind g_gtos_us_menu_entered_flag
#define g_gtos_title_cursor_index g_gtos_title_cursor_index_us
#define REGION_MODE g_gtos_us_selected_language
#elif defined(VERSION_EU)
extern unsigned char g_gtos_eu_selected_language;
extern unsigned char g_gtos_eu_boot_resume_target;
extern char g_gtos_eu_menu_entered_flag;
extern int g_gtos_title_cursor_index_eu;
#define g_gtos_title_next_action g_gtos_eu_boot_resume_target
#define g_gtos_exec_launch_kind g_gtos_eu_menu_entered_flag
#define g_gtos_title_cursor_index g_gtos_title_cursor_index_eu
#define REGION_MODE g_gtos_eu_selected_language
#else
extern char g_gtos_title_next_action;
extern char g_gtos_exec_launch_kind;
extern int g_gtos_title_cursor_index;
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void disp_init_mode(int);
void disp_set_mask(int);
void disp_apply_envs(void);
int language_select(int);
#endif


enum {
    TITLE_RESUME_NONE = 0,
    TITLE_RESUME_ARCADE = 1,
    TITLE_RESUME_REPLAY = 2
};

enum {
    TITLE_ITEM_ARCADE = 0,
    TITLE_ITEM_REPLAY = 1,
    TITLE_ITEM_SIMULATION = 2,
    TITLE_ITEM_OPTIONS = 3
};

void gtos_main_loop(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    if (REGION_MODE == 6) {
        disp_init_mode(1);
        VSync(0);
        disp_set_mask(0);
        disp_apply_envs();
#ifdef VERSION_US
        REGION_MODE = 0;
        language_select(1);
#else
        REGION_MODE = 1;
        REGION_MODE = language_select(0);
#endif
    }
#endif
    switch ((unsigned char)g_gtos_title_next_action) {
    case TITLE_RESUME_ARCADE:
        goto menu;
    case TITLE_RESUME_REPLAY:
        goto replay;
    }

    for (;;) {
        title_screen_run();
        switch (g_gtos_title_cursor_index) {
        case TITLE_ITEM_ARCADE:
menu:
            display_mask_off();
            g_gtos_title_next_action = TITLE_RESUME_ARCADE;
            g_gtos_exec_launch_kind = 1;
            switch (arcade_mode_run()) {
            case 0:
                exec_program(0);
                break;
            case 1:
                exec_program(3);
                break;
            }
            break;
        case TITLE_ITEM_SIMULATION:
            exec_program(1);
            break;
        case TITLE_ITEM_REPLAY:
replay:
            display_mask_off();
            g_gtos_title_next_action = TITLE_RESUME_REPLAY;
            replay_screen();
            break;
        case TITLE_ITEM_OPTIONS:
            display_mask_off();
            option_screen_run();
            break;
        }
    }
}
