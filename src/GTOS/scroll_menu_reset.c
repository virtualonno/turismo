#include "menu_sfx.h"
#include "scroll_menu.h"
/* Puts a scroll menu back on its first row with no scroll under way. */

enum {
    SCROLL_RESET_DIR_IDLE = 0
};

void scroll_menu_reset_gtos(struct ScrollMenu *menu)
{
    menu->selected = 0;
    menu->previous = 0;
    menu->scroll_direction = SCROLL_RESET_DIR_IDLE;
}

static void scroll_menu_clamp_selected(struct ScrollMenu *menu)
{
    int vis = menu->rows;
    int cur = menu->selected;
    int total = menu->count;
    int half = vis >> 1;
    int rem = vis - half;

    if (cur - half < 0) {
        cur = half;
    }
    if (cur + rem >= total) {
        cur = total - rem;
    }
    if (cur >= total) {
        cur = total - 1;
    }
    if (cur < 0) {
        cur = 0;
    }
    menu->selected = cur;
}

/* Scroll menu: selects an item, clamped to the menu, remembering the previous selection. */

void scroll_menu_set_selected(struct ScrollMenu *menu, int selected)
{
    menu->previous = menu->selected;
    if (selected < 0) {
        selected = 0;
    }
    if (selected >= menu->count) {
        selected = menu->count - 1;
    }
    menu->selected = selected;
}

/* Scroll menu: takes the selected row as the previous one. */

int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu)
{
    unsigned char selected;

    selected = menu->selected;
    menu->previous = selected;
    return selected;
}

/* Height in pixels of a scroll menu's visible rows and the gaps between them. */

int scroll_menu_total_height(const struct ScrollMenu *menu)
{
    int rows;
    int height;
    int gap;

    rows = menu->rows;
    height = menu->item_height;
    gap = menu->item_gap;
    return rows * height + (rows - 1) * gap;
}

int menu_step_value(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap);

int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad)
{
    unsigned short *p = pad;
    struct ScrollMenu *m = menu;
    signed char cur = m->selected;
    int r = -1;
    unsigned short btn;

    m->previous = cur;
    btn = p[2];
    if (btn & 0x9000) {
        r = -2;
    } else {
        do {
            if (btn & 0x6000) {
                if ((*(char *)(((char *)m->items) + (cur << 3)) & 0x40) == 0) {
                    r = cur;
                    break;
                }
                menu_play_sfx(MENU_SFX_ERROR);
            }
            cur = menu_step_value(p[2] | p[4], cur, m->count, 16, 64, MENU_SFX_CURSOR, m->wrap);
            m->selected = cur;
        } while (0);
    }
    return r;
}
