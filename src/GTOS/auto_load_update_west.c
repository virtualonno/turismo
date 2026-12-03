#ifdef VERSION_WEST
#include <sys/types.h>
#include <stdio.h>
#include "menu_input.h"
#include "gt_screen_descriptor.h"
#include "screen_rect.h"

struct MenuContext;
extern struct MenuContext *g_gtos_active_menu_ctx;
extern void *g_gtos_lang_select_screen_us[7];
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern signed char g_gtos_autoload_display_state_us;
extern unsigned char g_gtos_us_selected_language;
extern char k_gtos_lang_screen_empty_title_us[];
extern char g_gtos_loc_str_autoload_base_us[];

int auto_load_step(void);
int menu_stack_push(struct GTScreenDescriptor *screen);
int menu_palette_color(int, int);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);
int mc_setup_auto_load(void);

signed char g_gtos_lang_select_state_us[4] = { 1, 0, 0, 0 };
ScreenOffset g_gtos_lang_cursor_offsets_us[6] = {
    { 0, 0 }, { 0x00b8, 0x0029 }, { 0x00b8, 0x004b }, { 0x00b8, 0x006d }, { 0x00b8, 0x008e }, { 0x00b8, 0x00b0 }
};
asm("\t.globl\tg_gtos_lang_select_skip_flag\n"
    "g_gtos_lang_select_skip_flag = g_gtos_lang_select_state_us + 1\n");

enum {
    AUTO_LOAD_DONE = 4,
    AUTOLOAD_DISP_CHECKING = 1,
    AUTOLOAD_DISP_LOADING = 2,
    AUTOLOAD_DISP_LOADED = 3,
    AUTOLOAD_DISP_FAILED = 5
};

int auto_load_update(void)
{
    int ret = 0;

    if (((struct InputState *)g_gtos_active_menu_ctx)->active != 0) {
        int res = auto_load_step();
        g_gtos_autoload_display_state_us = res;
        if (res == AUTO_LOAD_DONE) {
            if (g_gtos_lang_select_state_us[1] != 0) {
                ret = 3;
                menu_stack_push(&g_gtos_exit_screen);
            } else {
                ret = 3;
                menu_stack_push((struct GTScreenDescriptor *)g_gtos_lang_select_screen_us);
                if ((g_gtos_lang_select_state_us[0] = g_gtos_us_selected_language) == 0) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return ret;
}

int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade)
{
    char *first;
    char *second;
    ScreenRect rect;

    ot -= 8;
    font_set_tint(menu_palette_color(6, fade >> 1));
    font_set_face(2);
    font_set_mode(0);
    first = g_gtos_loc_str_autoload_base_us;
    switch (g_gtos_autoload_display_state_us) {
    case AUTOLOAD_DISP_CHECKING:
        second = first + 143;
        break;
    case AUTOLOAD_DISP_FAILED:
        second = first + 754;
        break;
    case AUTOLOAD_DISP_LOADING:
        second = first + 910;
        break;
    case AUTOLOAD_DISP_LOADED:
        second = first + 933;
        break;
    default:
        second = k_gtos_lang_screen_empty_title_us;
        first = second;
        break;
    }
    font_print_string((int)ot, x + 160 - (font_string_width(2, first) >> 1), y + 110, (int)first);
    font_print_string((int)ot, x + 160 - (font_string_width(2, second) >> 1), y + 134, (int)second);
    {
        short left = x;
        short top = y;
        short right = x + 319;
        short bottom = y + 239;
        ScreenRect corners = { left, top, right, bottom };
        rect = corners;
    }
    draw_rect_poly(ot, (unsigned int *)&rect, 0);
    return 0;
}

int auto_load_enter(void)
{
    mc_setup_auto_load();
    printf("init auto load.\n");
    return 0;
}
#endif
