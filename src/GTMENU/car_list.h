#ifndef GTMENU_CAR_LIST_H
#define GTMENU_CAR_LIST_H

#include "car_db.h"

/* A 0x18-byte node of the car list (item_list_*): a car (kind 0, drawn by
   scroll_list_draw_car_row) or a part (kind 1). A zero price shows the car database's price. */
typedef struct CarListItem {
    struct CarListItem *prev;
    struct CarListItem *next;
    unsigned char kind;
    unsigned char list_type; /* a car's list: 2 garage, 3 used cars, else dealer; a part's type */
    unsigned short index;    /* database index or garage slot; carinfo_open_car: index | colour << 12 */
    union {
        CarDbEntry *car;
        unsigned char *part; /* the part's row in its parts-database table */
    } entry;
    int price;
    unsigned char color;
    unsigned char not_for_sale;
} CarListItem;

extern CarListItem *g_gtmenu_tune_selected_part_ptr;
extern CarListItem g_gtmenu_tune_part_preview;

enum {
    CAR_LIST_DEALER = 1,
    CAR_LIST_GARAGE = 2,
    CAR_LIST_USED = 3
};

int part_get_price(const CarListItem *item);
int part_install_purchased(CarListItem *part);

#endif
