#include "menu_input.h"
#include "screen_rect.h"

struct GTScreenDescriptor;
int menu_stack_push(struct GTScreenDescriptor *screen);
void menu_play_sfx(int index);
void shell_xa_poll(void);
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

#ifdef VERSION_EU
extern char g_gtos_lang_select_state_us[];
extern char g_gtos_exit_screen[];
extern struct InputState *g_gtos_eu_active_input_state_ptr;

int language_select_update(void)
{
    struct InputState *input = g_gtos_eu_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_exit_screen);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_us[0] <= 0) {
                    g_gtos_lang_select_state_us[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_us[0] >= 6) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return result;
}

extern ScreenOffset g_gtos_lang_cursor_offsets_us[];

int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_us[g_gtos_lang_select_state_us[0]];
    ScreenRect rect;
    ScreenRect bounds;
    unsigned int color;
    int ink;

    bounds.x0 = offset->x + x - 2;
    bounds.y0 = offset->y + y - 2;
    bounds.x1 = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.y1 = offset->y + y + 24;

    rect = bounds;
    draw_rect_poly(layer, (unsigned int *)&rect, color);
    add_tpage_prim(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif

#ifdef VERSION_US
extern signed char g_gtos_lang_select_state_us[];
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern struct InputState *g_gtos_us_active_input_state_ptr;

int language_select_update(void)
{
    struct InputState *input = g_gtos_us_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_stack_push(&g_gtos_exit_screen);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_us[0] <= 0) {
                    g_gtos_lang_select_state_us[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_us[0] >= 6) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return result;
}

extern ScreenOffset g_gtos_lang_cursor_offsets_us[];

int language_select_draw_us(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_us[g_gtos_lang_select_state_us[0]];
    ScreenRect rect;
    ScreenRect bounds;
    unsigned int color;
    int ink;

    bounds.x0 = offset->x + x - 2;
    bounds.y0 = offset->y + y - 2;
    bounds.x1 = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.y1 = offset->y + y + 24;

    rect = bounds;
    draw_rect_poly(layer, (unsigned int *)&rect, color);
    add_tpage_prim(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif
