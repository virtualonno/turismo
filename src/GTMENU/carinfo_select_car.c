/* Makes the car-info screen's garage car the current car and syncs its special parts. */
#include "carinfo.h"

void *garage_get_car(int slot_index);
void garage_set_current_car(int garage_index);
int garage_get_current_car();
int parts_sync_special_car(int car_entry);

void carinfo_select_garage_car(void)
{
    int slot;
    int car;

    garage_set_current_car(((CarListItem *)carinfo_item)->index);
    slot = garage_get_current_car();
    car = garage_get_car(slot);
    parts_sync_special_car(car);
}
