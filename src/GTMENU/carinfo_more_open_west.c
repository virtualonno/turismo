/* The Western car-info screen's "more" pages: ci<car code>.htm, ci<car code>2.htm and
   ci<car code>3.htm, which cars with an 'r' fifth code letter or a '-' second one lack. */
#include "gt_config.h"
#include "car_db.h"
#include "gt_crt.h"
#include "menu_event.h"
#include "gtmenu_active_event_handler.h"

int car_has_more_info(const char *code)
{
    int has_more = 1;

    if (code[4] == 'r' || code[1] == '-')
        has_more = 0;
    return has_more;
}

short g_gtmenu_carinfo_more_ret_page = 0;
#if GT_LOCALE_WEST

#endif
static char g_gtmenu_carinfo_more_opt = 0;
static const unsigned short *g_gtmenu_carinfo_more_car_ptr = 0;
extern void (*g_gtmenu_us_more_info_prev_handler)();
extern char g_gtmenu_us_carinfo_page1_name[];
extern char g_gtmenu_us_carinfo_page3_name[];
extern void (*g_gtmenu_active_event_handler)(MenuEvent *);
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_us_carinfo_page2_name[];

void load_menu_page(char *page_name);
void car_preview_set_pitch_gtmenu(int pitch);
void carinfo_more_event(MenuEvent *event);

void carinfo_more_open(const unsigned short *car, int page, char option)
{
    CarDbEntry *entries = car_db_get_table(13)->entries;
    unsigned short index = (*car & 0xfff) - 1;
    const char *code = entries[index].code;

    if (car_has_more_info(code)) {
        struct GtmenuActiveEventHandler *handler = (struct GtmenuActiveEventHandler *)&g_gtmenu_active_event_handler;
        void (*previous)(MenuEvent *) = handler->callback;
        unsigned short previousPage;

        g_gtmenu_carinfo_more_ret_page = page;
        g_gtmenu_carinfo_more_opt = option;
        g_gtmenu_carinfo_more_car_ptr = car;
        g_gtmenu_us_more_info_prev_handler = (void (*)())previous;
        crt_strcpy(g_gtmenu_us_carinfo_page1_name, "ci");
        crt_strcat(g_gtmenu_us_carinfo_page1_name, code);
        crt_strcpy(g_gtmenu_us_carinfo_page2_name, g_gtmenu_us_carinfo_page1_name);
        crt_strcat(g_gtmenu_us_carinfo_page2_name, "2");
        crt_strcpy(g_gtmenu_us_carinfo_page3_name, g_gtmenu_us_carinfo_page1_name);
        crt_strcat(g_gtmenu_us_carinfo_page3_name, "3");
        crt_strcat(g_gtmenu_us_carinfo_page1_name, ".htm");
        crt_strcat(g_gtmenu_us_carinfo_page2_name, ".htm");
        crt_strcat(g_gtmenu_us_carinfo_page3_name, ".htm");
        car_preview_set_pitch_gtmenu(-10);
        previousPage = g_gtmenu_cur_page_id;
        handler->callback = carinfo_more_event;
        g_gtmenu_cur_page_id = 48;
        g_gtmenu_prev_page_id = previousPage;
        load_menu_page(g_gtmenu_us_carinfo_page1_name);
    }
}
