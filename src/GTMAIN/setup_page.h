#ifndef GTMAIN_SETUP_PAGE_H
#define GTMAIN_SETUP_PAGE_H

#include "ui/scroll_menu.h"

/* Tuning setup category page descriptor (suspension, engine, aero). */
struct SetupPage {
    signed char count;
    signed char selected;
    struct ScrollMenuItem *items;
    char *title, *front, *rear;
    signed char select_count;
    unsigned char r, g, b;
};

#endif
