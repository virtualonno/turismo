#ifndef GTMENU_SPECIAL_CAR_LINK_H
#define GTMENU_SPECIAL_CAR_LINK_H

/* A maker's special-car link: the page it names and the car code it opens. */
typedef struct {
    char *page;
    char *car;
} SpecialCarLink;

extern SpecialCarLink g_gtmenu_special_car_link_table[6];

#endif
