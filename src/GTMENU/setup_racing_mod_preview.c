#include "gtmenu_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#define setup_racing_mod_preview setup_racing_mod_preview_west
#endif

struct CarPreviewViewportRect {
    MenuPoint p0;
    MenuPoint p1;
};


#if defined(VERSION_US) || defined(VERSION_EU)
struct MenuCarEntry { char name[424]; };
#else
struct MenuCarEntry { char name[448]; };
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_tune_preview_visible;
#define SHOW_CAR_FLAG g_gtmenu_tune_preview_visible
#else
extern char g_gtmenu_part_preview_car_visible;
#define SHOW_CAR_FLAG g_gtmenu_part_preview_car_visible
#endif
extern struct MenuCarRequest g_gtmenu_tune_car_preview_req;
void *garage_get_car(int index);
int garage_get_current_car(void);
int car_db_get_table(int index);
void car_preview_set_color_gtmenu(int car_slot, int color_idx);
void car_preview_open_gtmenu(int request, struct CarPreviewViewportRect rect, int racing_mod, int load_flags);
void car_preview_set_dirt(int dirt_level);

void setup_racing_mod_preview(short page_id)
{
    struct MenuCarEntry *entry = (struct MenuCarEntry *)(car_db_get_table(13) + 24);
    struct CarPreviewViewportRect rect = { (MenuPoint) {{186, 55}}, (MenuPoint) {{421, 242}} };
    int flag = *(unsigned char *)&g_gtmenu_part_unavailable;
    int state = g_gtmenu_cur_page_sub_id;

    SHOW_CAR_FLAG = 0;
    if (flag == 0 && state == 25) {
        char *mode = &g_gtmenu_tune_car_preview_req.mode;
        *mode = 2;
        if (garage_get_current_car() >= 0) {
            unsigned short *car = garage_get_car(garage_get_current_car());
            struct MenuCarRequest *request;

            request = (struct MenuCarRequest *)(mode - sizeof(request->prefix));
            request->entry = entry[*car & 0xfff].name;
            request->index = *car & 0xfff;
            car_preview_open_gtmenu((int)request, rect, 1, 0);
            car_preview_set_dirt(0);
            car_preview_set_color_gtmenu(0, 0);
            SHOW_CAR_FLAG = 1;
            g_gtmenu_part_preview_livery_idx = 0;
        }
    }
}
