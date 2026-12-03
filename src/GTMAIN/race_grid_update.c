#include "scroll_menu.h"
#include "menu_scroll.h"
#include "menu_input.h"
#include "menu.h"
#include "gtmain_internal.h"
#include "car_preview.h"
#include "race_entry.h"
#include "race_font.h"
/* Race grid screen: menu input while the car on show spins. */

void menu_bgm_poll(void);
void spin_quick_menu_car(void);
void menu_play_sfx_gtmain(int);

int race_grid_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    spin_quick_menu_car();
    g_gtmain_quick_menu_show_car_flag = 0;
    if (input->active != 0) {
        g_gtmain_quick_menu_show_car_flag = 1;
        switch (scroll_menu_input(&g_gtmain_race_grid_menu_screen.menu, &input->edge_mask)) {
        case SCROLL_MENU_NONE:
            break;
        case SCROLL_MENU_CANCEL:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx_gtmain(2);
            ret = 1;
            break;
        default:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx_gtmain(4);
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Draws the "check grid" screen: one numbered row per grid position with the car starting there,
 * and the selected row's car turning beside the list. */

void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, int layout);
void font_set_mode(int);
void font_set_face(int);
int menu_palette_color_gtmain(int, int);
void font_set_tint(int);
int menu_gray_color(int);
int menu_pulse_channel_gtmain(int, int);
int font_text_width_spaced_gtos_us(int, int, int);
int draw_spaced_text(int, int, int, int, int);
int car_name_by_index(int);

int race_grid_draw(int ot, int x, int y, int state, int bright)
{
    ScrollMenuLayout layout;
    char label[2] = { 0, 0 };
    struct RaceEntry *entry;
    int row;
    int car;
    int alpha;
    int selected;
    int color;
    int name;
    int indent;

    scroll_menu_draw((void *)(ot + 4), &g_gtmain_race_grid_menu_screen.menu, x + 32, y + 72, state, bright, 1, &layout);
    font_set_mode(0);
    font_set_face(RACE_FONT_12);
    for (row = 0; row < 6; row++) {
        label[0] = row + '1';
        alpha = layout.alpha[row];
        selected = row == g_gtmain_race_grid_menu_screen.menu.selected;
        font_set_tint(menu_palette_color_gtmain(6, alpha));
        color = menu_gray_color(alpha);
        if (selected) {
            font_set_tint(menu_palette_color_gtmain(6, menu_pulse_channel_gtmain(PULSE_CH_R, alpha)));
            color = menu_gray_color(menu_pulse_channel_gtmain(PULSE_CH_R, alpha));
        }
        indent = (font_text_width_spaced_gtos_us(2, (int)label, 0) >> 1) - 32;
        draw_spaced_text(ot, x - indent, layout.y[row], (int)label, 0);
        for (car = 0, entry = g_gtmain_race_entries; car < 6; car++, entry++) {
            if ((unsigned char)entry->grid_slot == row) {
                name = car_name_by_index((unsigned short)entry->id);
                font_set_tint(color);
                draw_spaced_text(ot, x + 48, layout.y[row], name, 0);
                if ((g_gtmain_quick_menu_show_car_flag == 1) & selected) {
                    draw_car_preview(ot + 8, x + 196, y + 136, g_gtmain_quick_menu_car_yaw, 520, car, 3, 2);
                }
                break;
            }
        }
    }
    return 0;
}

/* Race grid screen: menu set up on entry. */

asm("\t.extern\tg_gtmain_race_grid_menu_screen, 44\n");

int race_grid_init(void)
{
    scroll_menu_reset_gtmain(&g_gtmain_race_grid_menu_screen.menu);
    return 0;
}
