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
