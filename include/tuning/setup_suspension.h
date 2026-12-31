#ifndef SETUP_SUSPENSION_H
#define SETUP_SUSPENSION_H

#include "ui/scroll_menu.h"

struct SetupRec {
    char *name;
    short front;
    short rear;
    unsigned char places;
    unsigned char icon;
};

struct SetupItem {
    unsigned char flags;
    struct SetupRec *entry;
};

struct SetupChoices {
    char *label;
    short value;
    unsigned char selected;
    unsigned char count;
};

extern struct SetupRec g_gtmain_setup_suspension_rows[6];
extern struct SetupItem setup_select_items[6];
extern struct SetupChoices setup_boost;
extern struct ScrollMenuItem setup_engine_items[2];
extern char *setup_ratio_labels[7];

#endif
