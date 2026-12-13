#ifndef MENU_LIST_ITEM_H
#define MENU_LIST_ITEM_H

#include "texture_sprite.h"

/* The low six flag bits select the drawing mode. Bit 6 disables selection. */
typedef struct MenuListItem {
    unsigned char flags;
    char pad[3];
    TextureSprite *sprite;
    int arg;
} MenuListItem;

#endif
