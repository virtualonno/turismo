#include "menu_box.h"
#include "vs_screen.h"
#include "font_glyph.h"
/* The VS screen's garage list for one player: up to nine car names from the row shown first. */

void menu_font_set_color(int);
void menu_font_select(int);
char *format_car_name(void *, char *);
void menu_font_draw_text(int, int, int, char *);

void vs_draw_garage(VsState *vs, int player, int ot, struct MenuBox *bounds)
{
    char buf[128];
    int top;
    int end;
    int x;
    int i;

    end = vs->garages[player].count;
    top = vs->top[player];
    if (top + 9 < end) {
        end = top + 9;
    }
    menu_font_set_color(0x00808080);
    menu_font_select(MENU_FONT_16);
    x = bounds->left + 2;
    for (i = 0; i < end - top; i++) {
        int y = bounds->top;
        y += i * 16;
        menu_font_draw_text(ot, x, y, format_car_name(vs->garages[player].cars[i + top], buf));
    }
}

/* The VS screen's cursor bar over one player's garage row. */

int draw_filled_rect();

void vs_draw_cursor(VsState *vs, int player, int ot, struct MenuBox *bounds, int brightness)
{
    struct MenuBox bar;
    int y;
    int top;
    int row;
    int level;

    y = bounds->top;
    top = vs->top[player];
    row = vs->car_index[player];
    bar = *bounds;
    y += (row - top) * 16;
    bar.top = y;
    bar.bottom = y + 16;
    level = 255;
    if (brightness < 256) {
        level = brightness & 0xff;
    }
    draw_filled_rect(ot, &bar, level);
}
