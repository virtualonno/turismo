#ifndef GTMAIN_MENU_SCROLL_H
#define GTMAIN_MENU_SCROLL_H

#include "ui/scroll_menu.h"

struct MenuLabelItem {
    int flags;
    char *label;
};

int scroll_menu_height(const struct ScrollMenu *menu);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

#endif
