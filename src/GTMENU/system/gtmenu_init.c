#include "gt_config.h"
#include "../gtmenu_internal.h"
#include "gt_crt.h"
#include "system/gtos_state.h"
#include "../menu_event.h"
#include "../nav_rect.h"
#include "../gtmenu_domain_decls.h"
#include "menu/menu_decls.h"


#if GT_LOCALE_US
void gtmenu_load_files(void);
#else
void gtmenu_load_resources(void);
#endif

void gtmenu_init(void)
{
    int mode;
    GtosSpuState *base;

    mode = 4;
    base = (GtosSpuState *)g_gtmenu_gtos_player_state;
    crt_memset(g_gtmenu_cursor_clip_rects, 0, 32);
#if GT_LOCALE_US
    gtmenu_load_files();
#else
    gtmenu_load_resources();
#endif
    init_menu_display();
    init_page_layout();
    init_input();
    g_gtmenu_active_event_handler = menu_default_event;
    page_widgets_reset();
    shop_lists_init();
    cursor_history_clear();
    if ((g_gtmenu_unlock_flags & 0x10c40037U) != 0) {
        mode = g_gtmenu_return_entry_mode;
    } else {
        base->unlock_flags |= 0x10c40037U;
    }
    g_gtmenu_nav_rects_built = 0;
    g_gtmenu_nav_rect_count = 0;
    g_gtmenu_nav_rects = 0;
    g_gtmenu_title_idle_frames = 0;
    open_menu_entry_page(mode);
}
