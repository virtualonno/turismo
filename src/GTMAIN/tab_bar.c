#include "race_font.h"
#include "tab_bar.h"
#include "texture_sprite.h"
#include "gtmain_internal.h"

/* Puts a tab bar back on its first tab with no scroll under way. */

void tab_bar_reset(TabBarState *menu)
{
    menu->selected = 0;
    menu->previous = 0;
    menu->direction = 0;
}

/* A tab bar's highlight animation, stepped once per frame. */
struct TabBar {
    char before_animating_padding[14];
    signed char animating;
    unsigned char anim_frame;   /* 0..11 while animating */
};

static int tab_bar_step_anim(struct TabBar *bar)
{
    int frame;

    if (bar->animating != 0) {
        frame = bar->anim_frame + 1;
        bar->anim_frame = frame;
        if ((signed char)frame >= 12) {
            bar->animating = 0;
            bar->anim_frame = 0;
        }
    }
    return -1;
}

typedef struct MenuButtons {
    unsigned short lead_unused[2];
    unsigned short pressed;
    unsigned short between_pressed_and_held_unused;
    unsigned short held;
} MenuButtons;

#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan(int, int, int, int);
#define MENU_PLAY_SFX play_sfx_pan
#else
#define MENU_PLAY_SFX play_sfx_pan
#endif

int tab_bar_input(TabBarState *menu, MenuButtons *buttons)
{
    int mode = menu->flags & 31;
    char index = menu->selected;
    MenuItem *items = menu->items;
    int result = -1;
    unsigned short keys;
    int up, down;

    if (menu->direction) {
        if (++menu->timer >= 12) {
            menu->direction = 0;
            menu->timer = 0;
        }
    } else {
        menu->previous = index;
        keys = buttons->pressed;
        if (keys & 0x6000) {
            result = index;
        } else if (keys & 0x9000) {
            result = -2;
        } else {
            keys |= buttons->held;
            switch (mode) {
            case 1:
                up = keys & 0x10;
                down = keys & 0x40;
                break;
            case 0:
            default:
                up = keys & 0x80;
                down = keys & 0x20;
            }
            if (((up != 0) & (down != 0)) == 0) {
                if (up) {
                    MENU_PLAY_SFX(1, 0x4000, 0x40, 0);
                    switch (mode) {
                    case 0:
                        menu->direction = 1;
                        break;
                    case 1:
                        menu->direction = 3;
                        break;
                    }
                    do {
                        --index;
                        if (index < 0)
                            index = menu->count - 1;
                    } while (items[index].flags & 0x40);
                } else if (down) {
                    MENU_PLAY_SFX(1, 0x4000, 0x40, 0);
                    switch (mode) {
                    case 0:
                        menu->direction = 2;
                        menu->timer = 0;
                        break;
                    case 1:
                        menu->direction = 4;
                        menu->timer = 0;
                        break;
                    }
                    do {
                        ++index;
                        if (index >= menu->count)
                            index = 0;
                    } while (items[index].flags & 0x40);
                }
                menu->selected = index;
                if (menu->previous != index)
                    result = -3;
            }
        }
    }
    return result;
}

struct TabBarDrawItem {
    unsigned char kind;
    char pad[3];
    TextureSprite *img;
    int arg;
};
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade_arg);
int menu_gray_color(int level);
void font_set_tint(unsigned int rgb);
void font_set_face(int font);
void font_set_mode(int mode);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);

enum {
    TAB_ITEM_SCALED_SPRITE = 0,
    TAB_ITEM_SPRITE = 1,
    TAB_ITEM_TEXT_LABEL = 2
};

void menu_list_draw_item(int ot, struct TabBarDrawItem *item, int cx, int cy, int alpha)
{
    switch (item->kind & 0x3f) {
    case TAB_ITEM_SCALED_SPRITE: {
        TextureSprite *img = item->img;
        int scale = item->arg;
        draw_sprite_scaled(
            img,
            ot,
            cx - ((scale * (img->w >> 1)) >> 7),
            cy - ((scale * (img->h >> 1)) >> 7),
            alpha,
            scale
        );
        break;
    }
    case TAB_ITEM_SPRITE: {
        TextureSprite *img = item->img;
        draw_sprite(img, ot, cx - (img->w >> 1), cy - (img->h >> 1), alpha);
        break;
    }
    case TAB_ITEM_TEXT_LABEL: {
        char *str;
        TextureSprite *img;
        int w;
        int x, y;
        int ih;
        font_set_tint(menu_gray_color(alpha));
        font_set_face(RACE_FONT_12);
        font_set_mode(2);
        str = (char *)item->arg;
        img = item->img;
        w = font_string_width(2, str);
        x = cx - ((w + img->w) >> 1);
        ih = img->h;
        y = cy - (ih >> 1);
        font_print_string(ot, x + img->w, y, str);
        draw_sprite(img, ot, x, y, alpha);
        break;
    }
    }
}
