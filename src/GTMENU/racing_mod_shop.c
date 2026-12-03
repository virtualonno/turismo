#include "car_list.h"
#include "rotary_car.h"
#include "gtmenu_internal.h"

void toggle_racing_mod_color(void)
{
    g_gtmenu_part_preview_livery_idx ^= 1;
    car_preview_set_color_gtmenu(0, g_gtmenu_part_preview_livery_idx);
}

int get_racing_mod_color(void)
{
    int color_idx;

    color_idx = *(char *)&g_gtmenu_part_preview_livery_idx;
    return color_idx;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#define setup_racing_mod_preview setup_racing_mod_preview_west
#endif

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
void *garage_get_car(int slot_index);
int garage_get_current_car(void);
void car_preview_set_color_gtmenu(int car_slot, int color_idx);
int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);
void car_preview_set_dirt(int dirt_level);

void setup_racing_mod_preview(short page_id)
{
    struct MenuCarEntry *entry = (struct MenuCarEntry *)((int)car_db_get_table(13) + 24);
    struct { MenuPoint p0; MenuPoint p1; } rect = { (MenuPoint) {{186, 55}}, (MenuPoint) {{421, 242}} };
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
            car_preview_open_gtmenu((struct MenuCarRequest *)request, *(struct CarPreviewViewportRect *)&rect, 1, 0);
            car_preview_set_dirt(0);
            car_preview_set_color_gtmenu(0, 0);
            SHOW_CAR_FLAG = 1;
            g_gtmenu_part_preview_livery_idx = 0;
        }
    }
}

static void set_selected_shop_part(CarListItem *part_ptr)
{
    g_gtmenu_tune_selected_part_ptr = part_ptr;
}

#ifdef VERSION_US
int credits_get(void);
void credits_set(int);
#else
#endif

enum {
    PART_FIT_HAS_RACING_MOD = -5,
    PART_FIT_NEEDS_WEIGHT_STAGE3 = -4,
    PART_FIT_NEEDS_WEIGHT_STAGE2 = -3,
    PART_FIT_NEEDS_WEIGHT_STAGE1 = -2,
    PART_FIT_STORED = 0,
    PART_FIT_INSTALLED = 1
};

int buy_part(void)
{
#ifdef VERSION_US
    long long money = (long long)credits_get() * 100;
#else
    long long money = (long long)credits_get() * 100;
#endif
    int ret = 0;
    int price = part_get_price(g_gtmenu_tune_selected_part_ptr);

    if (money >= (long long)price) {
        int fit = part_install_purchased(g_gtmenu_tune_selected_part_ptr);
        if (fit == PART_FIT_STORED) {
            money -= price;
#ifdef VERSION_US
            credits_set((int)(money / 100));
#else
            credits_set((int)(money / 100));
#endif
            g_gtmenu_part_already_owned = 1;
        } else if (fit == PART_FIT_INSTALLED) {
            money -= price;
#ifdef VERSION_US
            credits_set((int)(money / 100));
#else
            credits_set((int)(money / 100));
#endif
            ret = 1;
            g_gtmenu_part_already_owned = 1;
        } else {
            switch (fit) {
            case PART_FIT_NEEDS_WEIGHT_STAGE1:
                ret = 4;
                break;
            case PART_FIT_NEEDS_WEIGHT_STAGE2:
                ret = 5;
                break;
            case PART_FIT_NEEDS_WEIGHT_STAGE3:
                ret = 6;
                break;
            case PART_FIT_HAS_RACING_MOD:
                ret = 7;
                break;
            default:
                ret = 8;
                break;
            }
        }
    } else {
        ret = 2;
    }
    return ret;
}
