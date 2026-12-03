#include "garage_car.h"
#include "gtmenu_internal.h"
#include "page_draw.h"
#include "menu_event.h"

int garage_get_car();
int garage_get_current_car();
int darken_box();
void pulse_box();
void car_preview_set_viewport();
int car_preview_draw();

typedef struct {
    MenuPoint start, end;
} MenuBounds;

void carwash_draw(int ot)
{
    MenuBounds first = { (MenuPoint) {{50, 70}}, (MenuPoint) {{421, 366}} };
    MenuBounds second, secondValues;
    int cur_ot, cur_car;
    int flag;

    secondValues.start.coords.x = 486;
#ifdef VERSION_EU
    secondValues.start.coords.y = 242;
#else
    secondValues.start.coords.y = 226;
#endif
    secondValues.end.coords.x = 616;
#ifdef VERSION_EU
    secondValues.end.coords.y = 372;
#else
    secondValues.end.coords.y = 356;
#endif
    flag = *(char *)&g_gtmenu_carwash_active_flag;
    second = secondValues;
    if (flag != 0) {
        car_preview_set_viewport(&first);
        car_preview_draw(0);
    }
    cur_ot = ot;
    if (garage_get_current_car() >= 0) {
        cur_car = garage_get_current_car();
        cur_ot = ot;
        if (((GarageCar *)garage_get_car(cur_car))->dirt == 0) {
            darken_box(cur_ot, &second, 0x60);
            return;
        }
        pulse_box(cur_ot, &second, 0);
    } else {
        darken_box(cur_ot, &second, 0x60);
        return;
    }
}

short carwash_spin = 5;
short carwash_frames = 0;
extern short g_gtmenu_carwash_dirt_level;
extern short g_gtmenu_carwash_dirt_step;
int menu_play_sfx_gtmenu();
void car_preview_set_dirt();
void carwash_close(void);
int carwash_command();

void carwash_event(MenuEvent *event)
{
    short frames;
    short dirt;

    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(carwash_spin);
        frames = carwash_frames;
        if (frames > 0) {
            if ((short)(frames % 22) == 0) {
                menu_play_sfx_gtmenu(7);
            }
            dirt = g_gtmenu_carwash_dirt_level - g_gtmenu_carwash_dirt_step;
            g_gtmenu_carwash_dirt_level = dirt;
            car_preview_set_dirt(dirt);
            carwash_frames--;
        } else {
            carwash_spin = 5;
        }
        carwash_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carwash_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carwash_command();
        }
        break;
    }
}
