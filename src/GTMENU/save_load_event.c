#include "menu_event.h"
#include "gtmenu_internal.h"

void save_load_draw(MenuEvent *event);
void save_load_update(void *evt);

void save_load_event(MenuEvent *event)
{
    save_load_poll_card_gtmenu();
    save_load_update(event);
    save_load_draw(event);
}
