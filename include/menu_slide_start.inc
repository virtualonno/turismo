#include "menu_context.h"
#ifdef GTMAIN_INTERNAL_H
extern struct MenuContext *g_gtos_active_menu_ctx;
#endif
/* Starting a slide between two menu screens. */

void menu_slide_start(signed char slide)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    switch (menu->slide) {
    case MENU_SCREEN_SLIDE_NONE:
        menu->slide_x = menu->width;
        break;
    case MENU_SCREEN_SLIDE_RIGHT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = menu->width;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        }
        break;
    case MENU_SCREEN_SLIDE_LEFT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = menu->width;
            break;
        }
        break;
    }
    if (slide == MENU_SCREEN_SLIDE_DOWN) { menu->slide_y = menu->height; } else if (slide == MENU_SCREEN_SLIDE_UP) { menu->slide_y = menu->height; }
    menu->slide = slide;
}
