#include "menu_sfx.h"
#include "page_draw.h"

#include "menu_event.h"
#include "gtmenu_internal.h"
#include "flush_menu_frames.h"
#include "menu_default_event.h"
#include "scroll_list_draw.h"


void menu_default_event(MenuEvent *event)
{
    unsigned int type;
    unsigned int state;

    type = event->type;
    state = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    switch (type) {
    case MENU_EVENT_DRAW:
        draw_menu_page(event->param);
        title_timeout();
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            if (get_back_page() != 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CANCEL);
                on_menu_page_enter(get_back_page());
                load_menu_page(get_back_page());
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            }
        } else if ((event->buttons & 0x6000) != 0) {
            dispatch_menu_command();
        } else if ((event->buttons & 0x20) != 0 && state == 0x39) {
            if (scroll_list_has_items_gtmenu(0) != 0) {
                scroll_list_activate_gtmenu(2);
            }
        }
        break;
    case MENU_EVENT_PAD_RELEASE:
    default:
        break;
    }
}
