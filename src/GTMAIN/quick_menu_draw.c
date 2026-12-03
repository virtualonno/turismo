/* Quick menu screen: the race names, the menu rows (in the Western builds with the ghost row's on/off state)
   and the car preview. */
#include "menu_scroll.h"
#include "scroll_menu.h"
#include "car_preview.h"
#include "quick_menu.h"
#include "race_font.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_us_session_options_block;
extern char g_gtmain_locale_text_bank_off_on[];
extern char g_gtmain_str_menu_ghost[];
void font_set_mode(int mode);
void font_set_face(int font);
int menu_palette_color(int index, int level);
void font_set_tint(unsigned int rgb);
int font_text_width_spaced(int face, char *text, int spacing);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
#endif

void draw_race_menu_names(int ot, int x, int y, int shade, int show_course);
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);

asm("\t.extern\tg_gtmain_quick_menu_state, 20\n");

int quick_menu_draw(int ot, int x, int y, int state, int shade)
{
    struct {
        ScrollMenuLayout m;
        short tail_padding[3];
    } layout;
    struct QuickMenuState *qm = (struct QuickMenuState *)g_gtmain_quick_menu_state;
    int dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;
    int idx;
    char *label;
    int w;
    int ghost_action;
#endif

    draw_race_menu_names(ot, x, y, shade, qm->kind >= 3);
    dy = (scroll_menu_height(qm->menu) >> 1) - 128;
    scroll_menu_draw((int)(ot + 4), qm->menu, x + 32, y - dy, state, shade, 1, &layout.m);

#if defined(VERSION_US) || defined(VERSION_EU)
    ghost_action = 4;
    i = 0;
    idx = layout.m.idx[0];
    if (idx >= 0) {
        unsigned char *opts = (unsigned char *)&g_gtmain_us_session_options_block;
        do {
            if (qm->actions[idx] == ghost_action) {
                label = g_gtmain_locale_text_bank_off_on + 5;
                if (opts[12] == 1) {
                    label = g_gtmain_locale_text_bank_off_on;
                }
                font_set_mode(0);
                font_set_face(RACE_FONT_12);
                font_set_tint(menu_palette_color(6, shade >> 1));
                w = font_text_width_spaced(2, g_gtmain_str_menu_ghost, 1);
                draw_spaced_text(ot, layout.m.x[i] + w + 16, layout.m.y[i], label, 1);
            }
            i++;
            idx = layout.m.idx[i];
        } while (idx >= 0);
    }
#endif

    if (qm->show_car == 1) {
        draw_car_preview(ot + 8, x + 196, y + 136, qm->car_yaw, 520, 0, 3, 2);
    }
    return 0;
}
