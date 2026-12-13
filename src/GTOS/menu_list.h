#ifndef GTOS_MENU_LIST_H
#define GTOS_MENU_LIST_H

#include "menu_list_item.h"

struct MenuList {
    char count;
    char selected;
    short width, height;
    short after_height_padding;
    char *items;
    unsigned char flags;
    char previous, direction, timer;
};

/* direction: the slide between items that a move starts, run for 12 frames. */
enum {
    MENU_SLIDE_NONE,
    MENU_SLIDE_LEFT,
    MENU_SLIDE_RIGHT,
    MENU_SLIDE_UP,
    MENU_SLIDE_DOWN
};

/* A menu list page as drawn this frame and the last: page index, position and alpha. */
struct Info {
    char current, previous;
    short x, y, prev_x, prev_y;
    unsigned char alpha, prev_alpha;
};

/* Return codes from menu_list_update / choice_input_gtos (non-negative = confirmed index). */
enum {
    MENU_LIST_RESULT_MOVED = -3,
    MENU_LIST_RESULT_CANCEL = -2,
    MENU_LIST_RESULT_NONE = -1,
    MENU_LIST_RESULT_CONFIRM = 0
};

extern struct MenuList g_gtos_machine_select_list;

#endif
