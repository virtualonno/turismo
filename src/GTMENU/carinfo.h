#ifndef GTMENU_CARINFO_H
#define GTMENU_CARINFO_H
#include "gt_config.h"

#include "car_list.h"

/* The car-info screen's page id. */
#define CARINFO_PAGE 661

extern char carinfo_active;
extern char carinfo_mode;    /* 0 a car by index, 1 a list offer, 2 a garage slot */
extern short carinfo_return_page;
extern int carinfo_item; /* the CarListItem the screen shows */
#if GT_LOCALE_WEST
extern char carinfo_no_more;
#endif

#endif
