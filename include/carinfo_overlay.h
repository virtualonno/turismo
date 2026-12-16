#ifndef CARINFO_OVERLAY_H
#define CARINFO_OVERLAY_H

#include "../src/GTMENU/carinfo.h"
#include "../src/GTMENU/page_widget.h"

extern int carinfo_buy_car(void);
extern int carinfo_open_list(CarListItem *item, int return_page);
extern CreatedList dealer_list_create(PageWidget *widget);
extern void set_car_model_rect(int *box);

#endif
