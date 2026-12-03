#include "gt_crt.h"
#include "heap.h"
#include "mc_request.h"
#include "menu_event.h"
#include "save_load_state.h"
#include "gtmenu_internal.h"

void save_load_draw(MenuEvent *event);
void save_load_update(MenuEvent *evt);

void save_load_event(MenuEvent *event)
{
    save_load_poll_card_gtmenu();
    save_load_update(event);
    save_load_draw(event);
}

void save_load_open(int mode)
{
    crt_memset(&g_gtmenu_saveload_state, 0, sizeof(g_gtmenu_saveload_state));
    g_gtmenu_saveload_state.mode = mode;
    mc_request_init(g_gtmenu_saveload_state.card);
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = (mode != 0) ? 5 : 4;
    upload_kanji_vram();
    save_load_set_page_gtmenu(0);
    g_gtmenu_saveload_buf_ptr = heap_alloc(0xa000);
}

extern void *g_gtmenu_saveload_buf_ptr;
extern char g_gtmenu_saveload_mc_req[];
extern int g_gtmenu_saveload_prev_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void load_menu_page(char *page_name);
void heap_free(void *ptr);

int save_load_return_to_menu(void)
{
    mc_request_finish(g_gtmenu_saveload_mc_req);
    heap_free(g_gtmenu_saveload_buf_ptr);
    g_gtmenu_active_event_handler = (void (*)(MenuEvent *))g_gtmenu_saveload_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 3;
    load_menu_page("LOADSAVE.HTM");
}
asm("\t.rdata\n"
    "\t.align\t2\n"
    "\t.word\t0\n"
    "\t.text\n");


void save_load_enter(int mode)
{
    int *handler = (int *)&g_gtmenu_active_event_handler;
    int prev;

    prev = *handler;
    *handler = (int)save_load_event;
    g_gtmenu_saveload_prev_handler = prev;
    save_load_open(mode);
}
