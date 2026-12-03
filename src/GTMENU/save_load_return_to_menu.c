#include "menu_event.h"
#include "gtmenu_internal.h"

#ifndef VERSION_US
#include "mc_request.h"

extern int g_gtmenu_eu_saveload_work_buf;
extern char g_gtmenu_eu_saveload_mc_req[];
extern int g_gtmenu_eu_saveload_prev_handler;
extern int g_gtmenu_eu_active_event_handler;
extern unsigned short g_gtmenu_eu_prev_page_id;
extern unsigned short g_gtmenu_eu_cur_page_id;
void load_menu_page(char *page_name);
void heap_free(void *ptr);

int save_load_return_to_menu(void)
{
    mc_request_finish(g_gtmenu_eu_saveload_mc_req);
    heap_free(g_gtmenu_eu_saveload_work_buf);
    g_gtmenu_eu_active_event_handler = g_gtmenu_eu_saveload_prev_handler;
    g_gtmenu_eu_prev_page_id = g_gtmenu_eu_cur_page_id;
    g_gtmenu_eu_cur_page_id = 3;
    load_menu_page("LOADSAVE.HTM");
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
#endif

extern int g_gtmenu_saveload_prev_handler;
void save_load_event(MenuEvent *event);
void save_load_open(int mode);

void save_load_enter(int mode)
{
    int *handler = &g_gtmenu_active_event_handler;
    int prev;

    prev = *handler;
    *handler = (int)save_load_event;
    g_gtmenu_saveload_prev_handler = prev;
    save_load_open(mode);
}
