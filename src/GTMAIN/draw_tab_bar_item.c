#include "texture_sprite.h"
#include "race_font.h"
struct TabBarDrawItem {
    unsigned char kind;
    char pad[3];
    TextureSprite *img;
    int arg;
};
void draw_sprite_scaled();
void draw_sprite();
int menu_gray_color(int);
void font_set_tint(int);
void font_set_face(int);
void font_set_mode(int);
int font_string_width(int, char *);
int font_print_string(int ot, int x, int y, int text);

enum {
    TAB_ITEM_SCALED_SPRITE = 0,
    TAB_ITEM_SPRITE = 1,
    TAB_ITEM_TEXT_LABEL = 2
};

static void draw_tab_bar_item(int ot, struct TabBarDrawItem *item, int cx, int cy, int alpha)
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
asm("\t.globl\tmenu_list_draw_item\nmenu_list_draw_item = draw_tab_bar_item\n");
