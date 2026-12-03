#include "arcade_bonus.h"
#include "arcade_unlock.h"
#include "menu_list.h"
#include "menu_input.h"
#include "texture_sprite.h"

/* Arcade bonus makers: how many of arcade entries 8 to 11 are unlocked. */

int arcade_bonus_maker_count(void)
{
    int count;
    int idx;

    count = 0;
    idx = 0;
    do {
        count = count + arcade_entry_unlocked(idx + 8);
        ++idx;
    } while ((unsigned char)(idx < 4) != 0);
    return count;
}

/* Arcade Mode Ending Movie unlock: every arcade entry from 4 to 11 has all three of its
   results at 2 or more. */

extern unsigned char g_gtmain_arcade_records_bss[];

int arcade_ending_unlocked(void)
{
    int course;
    int row;
    int flag;
    int end;

    course = 0;
    row = (int)g_gtmain_arcade_records_bss;
    do {
        flag = row + 0x8fc;
        end = row + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag < 2) == 0) {
                ++flag;
            } else {
                return 0;
            }
        } while ((unsigned char)(flag < end) != 0);
        ++course;
        row += 4;
    } while ((unsigned char)(course < 8) != 0);
    return 1;
}

/* GT Hi-Fi unlock: every arcade entry from 4 to 11 has all three of its results at 4 or more. */

int arcade_hifi_unlocked(void)
{
    int course;
    int row;
    int flag;
    int end;

    course = 0;
    row = (int)g_gtmain_arcade_records_bss;
    do {
        flag = row + 0x8fc;
        end = row + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag < 4) == 0) {
                ++flag;
            } else {
                return 0;
            }
        } while ((unsigned char)(flag < end) != 0);
        ++course;
        row += 4;
    } while ((unsigned char)(course < 8) != 0);
    return 1;
}

/* Menu list reset: the first item selected, no slide running. */

void menu_list_reset(struct MenuList *list)
{
    list->selected = 0;
    list->previous = 0;
    list->direction = MENU_SLIDE_NONE;
}

/* Menu list without input: runs the slide timer and reports no choice. */

int menu_list_idle(struct MenuList *list)
{
    if (list->direction) {
        if (++list->timer >= 12) {
            list->direction = MENU_SLIDE_NONE;
            list->timer = 0;
        }
    }
    return -1;
}

/* Menu list input: the pad moves the selection, skipping disabled items, and
   starts the slide; returns the item on confirm, -2 on cancel, -3 on a move, else -1. */

void play_sfx_sample(int index, int vol, int pan, int prio);

typedef struct {
    unsigned char flags;
    char tail_padding[11];
} MenuItem;

int menu_list_update(struct MenuList *list, struct MenuInput *input)
{
    int layout = list->flags & 31;
    char selection = list->selected;
    MenuItem *items = (MenuItem *)list->items;
    int result = -1;
    unsigned short buttons;
    int prev, next;

    if (list->direction) {
        if (++list->timer >= 12) {
            list->direction = MENU_SLIDE_NONE;
            list->timer = 0;
        }
    } else {
        list->previous = selection;
        buttons = input->pressed;
        if (buttons & 0x6000) {
            result = selection;
        } else if (buttons & 0x9000) {
            result = -2;
        } else {
            buttons |= input->repeated;
            switch (layout) {
            case 1:
                prev = buttons & 0x10;
                next = buttons & 0x40;
                break;
            case 0:
            default:
                prev = buttons & 0x80;
                next = buttons & 0x20;
                break;
            }
            if ((prev != 0) & (next != 0))
                return result;
            else {
                if (prev) {
                    play_sfx_sample(1, 0x4000, 0x40, 0);
                    switch (layout) {
                    case 0:
                        list->direction = MENU_SLIDE_LEFT;
                        break;
                    case 1:
                        list->direction = MENU_SLIDE_UP;
                        break;
                    }
                    do {
                        selection--;
                        if (selection < 0)
                            selection = list->count - 1;
                    } while (items[selection].flags & 0x40);
                } else if (next) {
                    play_sfx_sample(1, 0x4000, 0x40, 0);
                    switch (layout) {
                    case 0:
                        list->direction = MENU_SLIDE_RIGHT;
                        list->timer = 0;
                        break;
                    case 1:
                        list->direction = MENU_SLIDE_DOWN;
                        list->timer = 0;
                        break;
                    }
                    do {
                        selection++;
                        if (selection >= list->count)
                            selection = 0;
                    } while (items[selection].flags & 0x40);
                }
                list->selected = selection;
                if (list->previous != selection)
                    result = -3;
            }
        }
    }
    return result;
}

struct Item {
    unsigned char flags;
    char pad[3];
    TextureSprite *spr;
    int val;
};
/* Keep int shade here: unsigned char parameter adds andi 0xff at both call sites. */
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);
int menu_gray_color(int gray);
void font_set_tint(unsigned int rgb);
void font_set_face(int font);
void font_set_mode(int code);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

enum {
    MENU_LIST_ITEM_SCALED_SPRITE = 0,
    MENU_LIST_ITEM_SPRITE = 1,
    MENU_LIST_ITEM_ICON_TEXT = 2
};

void menu_list_draw_item(int ot, struct Item *item, int cx, int cy, int shade, int unused_selected)
{
    switch (item->flags & 0x3f) {
    case MENU_LIST_ITEM_SCALED_SPRITE: {
        TextureSprite *s = item->spr;
        int sc = item->val;
        draw_sprite_scaled(s, (char *)ot, cx - ((sc * (s->w >> 1)) >> 7), cy - ((sc * (s->h >> 1)) >> 7), shade, sc);
        break;
    }
    case MENU_LIST_ITEM_SPRITE: {
        TextureSprite *s = item->spr;
        draw_sprite(s, (unsigned int *)ot, cx - (s->w >> 1), cy - (s->h >> 1), shade);
        break;
    }
    case MENU_LIST_ITEM_ICON_TEXT: {
        char *txt;
        TextureSprite *s;
        int w, x, y, h;
        font_set_tint(menu_gray_color(shade));
        font_set_face(2);
        font_set_mode(2);
        txt = (char *)item->val;
        s = item->spr;
        w = font_string_width(2, txt);
        h = s->h;
        x = cx - ((w + s->w) >> 1);
        y = cy - (h >> 1);
        font_print_string(ot, x + s->w, y, (int)txt);
        draw_sprite(s, (unsigned int *)ot, x, y, shade);
        break;
    }
    }
}
