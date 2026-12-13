#include "gt_crt.h"
#include "menu_event.h"

typedef struct {
    char name[16];
    unsigned char tail_padding[432];
} CarInfoEntry;

extern short g_gtmenu_carinfo_more_ret_page;
extern short g_gtmenu_carinfo_more_option;
extern const unsigned short *g_gtmenu_carinfo_more_car;
extern int g_gtmenu_jp_carinfo_prev_handler;
extern char g_gtmenu_jp_carinfo_page1_htm[];
extern char g_gtmenu_jp_carinfo_page2_htm[];
extern char g_gtmenu_jp_carinfo_page3_htm[];
extern void (*g_gtmenu_active_event_handler)(MenuEvent *);
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;

struct CarDb;
struct CarDb *car_db_get_table(int idx);
void load_menu_page(char *page_name);
void car_preview_set_pitch_gtmenu(int pitch);
void carinfo_more_event(MenuEvent *event);

void carinfo_more_open_jp(const unsigned short *car, int page, char option)
{
    int base = (int)car_db_get_table(13) + 24;
    unsigned short index = (*car & 0xfff) - 1;
    unsigned int offset = index * sizeof(CarInfoEntry);
    const char *name = (const char *)(offset + base);

    if (name[4] != 'r' && name[1] != '-') {
        struct CallbackSlot { void (*callback)(MenuEvent *); } *handler = (struct CallbackSlot *)&g_gtmenu_active_event_handler;
        void (*previous)(MenuEvent *) = handler->callback;
        unsigned short previousPage;

        *(short *)&g_gtmenu_carinfo_more_ret_page = page;
        *(char *)&g_gtmenu_carinfo_more_option = option;
        g_gtmenu_carinfo_more_car = car;
        g_gtmenu_jp_carinfo_prev_handler = (int)previous;
        crt_strcpy(g_gtmenu_jp_carinfo_page1_htm, "ci");
        crt_strcat(g_gtmenu_jp_carinfo_page1_htm, name);
        crt_strcpy(g_gtmenu_jp_carinfo_page2_htm, g_gtmenu_jp_carinfo_page1_htm);
        crt_strcat(g_gtmenu_jp_carinfo_page2_htm, "2");
        crt_strcpy(g_gtmenu_jp_carinfo_page3_htm, g_gtmenu_jp_carinfo_page1_htm);
        crt_strcat(g_gtmenu_jp_carinfo_page3_htm, "3");
        crt_strcat(g_gtmenu_jp_carinfo_page1_htm, ".htm");
        crt_strcat(g_gtmenu_jp_carinfo_page2_htm, ".htm");
        crt_strcat(g_gtmenu_jp_carinfo_page3_htm, ".htm");
        car_preview_set_pitch_gtmenu(-10);
        previousPage = g_gtmenu_cur_page_id;
        handler->callback = carinfo_more_event;
        g_gtmenu_cur_page_id = 48;
        g_gtmenu_prev_page_id = previousPage;
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    }
}
