#include "menu_list.h"
#include "gtos_internal.h"

struct Item;
int menu_palette_color(int index, int level);
void draw_arrow_up(int ot, int x, int y, int color);
void draw_arrow_down(int ot, int x, int y, int color);
void draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);
void menu_list_draw_item(int ot, struct Item *item, int cx, int cy, int shade, int unused_selected);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);

enum {
    MENU_LIST_DIR_NONE = 0,
    MENU_LIST_DIR_RIGHT = 1,
    MENU_LIST_DIR_LEFT = 2,
    MENU_LIST_DIR_DOWN = 3,
    MENU_LIST_DIR_UP = 4
};

void menu_list_draw(struct Info *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags)
{
    short prev_x, prev_y, cur_x, cur_y;
    int prev_alpha = 0;
    int color = menu_palette_color(0, alpha);
    int cur_alpha = alpha;

    prev_x = cur_x = x;
    prev_y = cur_y = y;
    out->previous = -1;
    if (choice->direction != MENU_LIST_DIR_NONE) {
        out->previous = choice->previous;
        switch (choice->direction) {
        case MENU_LIST_DIR_UP: {
            short size = choice->height;
            char step = choice->timer;
            int dy = size * step;
            int fade = cur_alpha * (12 - step);
            prev_y = y - dy / 12;
            prev_alpha = fade / 12;
            cur_y = prev_y + size;
            break;
        }
        case MENU_LIST_DIR_DOWN: {
            short size = choice->height;
            char step = choice->timer;
            int dy = size * step;
            int fade = cur_alpha * (12 - step);
            prev_y = y + dy / 12;
            prev_alpha = fade / 12;
            cur_y = prev_y - size;
            break;
        }
        case MENU_LIST_DIR_RIGHT: {
            short size = choice->width;
            char step = choice->timer;
            int dx = size * step;
            int fade = cur_alpha * (12 - step);
            prev_x = x + dx / 12;
            prev_alpha = fade / 12;
            cur_x = prev_x - size;
            break;
        }
        case MENU_LIST_DIR_LEFT: {
            short size = choice->width;
            char step = choice->timer;
            int dx = size * step;
            int fade = cur_alpha * (12 - step);
            prev_x = x - dx / 12;
            prev_alpha = fade / 12;
            cur_x = prev_x + size;
            break;
        }
        }
        menu_list_draw_item(ot, (struct Item *)(choice->items + choice->previous * 12), prev_x, prev_y, prev_alpha >> 1, 0);
        cur_alpha = choice->timer * 255 / 12;
    } else if (!(choice->flags & 0x20) && blink_on && (flags & 1)) {
        switch (choice->flags & 0x1f) {
        case 1:
            draw_arrow_up(ot, (short)x, (short)y - (choice->height >> 1) - 12, color);
            draw_arrow_down(ot, (short)x, (short)y + (choice->height >> 1) + 12, color);
            break;
        case 0:
            draw_arrow_left(ot, (short)x - (choice->width >> 1) - 12, (short)y, color);
            draw_arrow_right(ot, (short)x + (choice->width >> 1) + 12, (short)y, color);
            break;
        }
        add_tpage_prim((unsigned int *)ot, 0x220);
    }
    menu_list_draw_item(ot, (struct Item *)(choice->items + choice->selected * 12), cur_x, cur_y, cur_alpha >> 1, 1);
    {
        char current = choice->selected;
        out->x = cur_x;
        out->y = cur_y;
        out->alpha = cur_alpha;
        out->prev_x = prev_x;
        out->prev_y = prev_y;
        out->prev_alpha = prev_alpha;
        out->current = current;
    }
}
