#include "garage_car.h"
#include "menu_event.h"
#include "gtmenu_internal.h"

extern short carwash_spin;
extern short carwash_frames;
short g_gtmenu_carwash_dirt_level = 0;
short g_gtmenu_carwash_dirt_step = 0;
int g_gtmenu_carwash_active_flag = 0;
#ifdef VERSION_US

#elif defined(VERSION_EU)

#endif
void *garage_get_car(int slot_index);
int garage_get_current_car(void);
void car_preview_set_dirt(int dirt_level);
void carwash_event(MenuEvent *event);

void carwash_open(void)
{
    GarageCar *car;
    struct CallbackSlot { void (*callback)(MenuEvent *); } *slot;
    void (*previousCallback)(MenuEvent *);

    if (garage_get_current_car() < 0) {
        *(char *)&g_gtmenu_carwash_active_flag = 0;
    } else {
        *(char *)&g_gtmenu_carwash_active_flag = 1;
    }
    slot = (struct CallbackSlot *)&g_gtmenu_active_event_handler;
    previousCallback = slot->callback;
    carwash_spin = 5;
    carwash_frames = 0;
    slot->callback = carwash_event;
    g_gtmenu_carwash_prev_handler = (int)previousCallback;

    car = (GarageCar *)garage_get_car(garage_get_current_car());
    g_gtmenu_carwash_dirt_level = car->dirt;
    g_gtmenu_carwash_dirt_step = g_gtmenu_carwash_dirt_level / 225;
    car_preview_set_dirt(car->dirt);
}
