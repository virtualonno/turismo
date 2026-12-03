#include "car_setup.h"
#include "carinf_db.h"
#include "carinfo.h"
#include "engine_curve.h"
#include "garage_car.h"
#include "gt_crt.h"
#include "menu_event.h"
#include "rotary_car.h"
#include "gtmenu_internal.h"
#include "page_widget.h"

/* Car-info screen: open it for a list page's car offer; also the screen's state. */

#if defined(VERSION_US) || defined(VERSION_EU)
char carinfo_no_more = 0;
#endif
extern const char k_gtmenu_drivetrain_rr_str[];
extern const char k_gtmenu_drivetrain_mr_str[];
extern const char k_gtmenu_drivetrain_4wd_str[];
extern const char k_gtmenu_drivetrain_ff_str[];
extern const char k_gtmenu_drivetrain_fr_str[];
char carinfo_active = 0;
char carinfo_mode = 0;
short carinfo_return_page = 0;
int carinfo_item = 0;
int carinfo_car_spin = 5;   /* model turn per frame */
char *drive_type_names[5] = {
    (char *)k_gtmenu_drivetrain_fr_str, (char *)k_gtmenu_drivetrain_ff_str, (char *)k_gtmenu_drivetrain_4wd_str, (char *)k_gtmenu_drivetrain_mr_str,
    (char *)k_gtmenu_drivetrain_rr_str,
};
int carinfo_blink_timer = 0;   /* frames, 0..55 */
extern struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;
int car_db_get_base(void);
void page_open_carinfo(int page_id);
void carinfo_event(MenuEvent *event);
#if defined(VERSION_US) || defined(VERSION_EU)
int carinfo_more_unavailable(const char *name);
#endif
void car_preview_set_color_gtmenu(int car_slot, int color_idx);
struct MenuCarRequest;
int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);
void car_preview_set_dirt(int dirt_level);
unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno);
int find_carcode_index(int code);
struct DbHdr;
void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db);
int get_car_color_count_gtmenu(int car_index);
int get_car_color_table(int car_idx);
int get_car_color_name(int car, int code, CarinfDb *db);

int carinfo_open_list(CarListItem *item, int return_page)
{
    int db_base;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v9;
    int v8;
    int v10;
    int gear_chart[18];
    unsigned short v11;

    db_base = car_db_get_base();
    v2 = (int)item->entry.car;
    carinfo_return_page = return_page;
    carinfo_item = (int)item;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 1;
    crt_memset((int)g_gtmenu_carinfo_car_record, 0, 0x60);
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int unavailable = carinfo_more_unavailable(v2);
        int car = (int)item->entry.car;
        carinfo_no_more = unavailable;
        v3 = find_carcode_index(car);
    }
#else
    v3 = find_carcode_index((int)item->entry.car);
#endif
    v4 = get_car_color_count_gtmenu(v3);
    v5 = get_car_color_table(v3);
    v6 = find_car_color_by_key(item->color, v5);
    if (v6 >= v4 || v6 < 0) {
        v6 = 0;
    }
    car_preview_set_color_gtmenu(0, v6);
    *(short *)g_gtmenu_carinfo_car_record = (short)(item->index + 1 | v6 << 0xc);
    v8 = 0;
    if (v4 > 0) {
        v9 = (int)g_gtmenu_carinfo_color_names;
        do {
            v10 = get_car_color_name(*(unsigned short *)g_gtmenu_carinfo_car_record & 0xfff, find_car_color_code(v8, v5) << 0x18 >> 0x18, db_base);
            crt_strcpy((v8 << 6) + v9, v10);
            ++v8;
        } while (v8 < v4);
    }
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, db_base);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v11 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v11;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    return car_logo_load(v2);
}

/* Car-info screen: open it for a car by its database index (colour in the top 4 bits). */

extern CarListItem g_gtmenu_carinfo_dealer_offer;
#if defined(VERSION_US) || defined(VERSION_EU)
#endif

void carinfo_open_car(unsigned short car_id, int return_page)
{
    int v4;
    int v2;
    int v7;
    int v8;
    int v9;
    int v10;
    int v13;
    int gear_chart[18];
    unsigned short v14;

    v4 = (int)car_db_get_table(13)->entries;
    v2 = car_db_get_base();
#if defined(VERSION_US) || defined(VERSION_EU)
    v4 += (car_id & 0xfff) * 424;
#else
    v4 += (car_id & 0xfff) * 448;
#endif
    g_gtmenu_carinfo_dealer_offer.kind = 0;
    g_gtmenu_carinfo_dealer_offer.entry.car = (CarDbEntry *)v4;
    if (g_gtmenu_carinfo_dealer_offer.entry.car->price == 0) {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 1;
    } else {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 0;
    }
    g_gtmenu_carinfo_dealer_offer.index = car_id;
    carinfo_item = (int)&g_gtmenu_carinfo_dealer_offer;
    carinfo_return_page = return_page;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 0;
    crt_memset((int)g_gtmenu_carinfo_car_record, 0, 0x60);
    *(short *)g_gtmenu_carinfo_car_record = (short)((car_id & 0xfff) + 1);
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_no_more = carinfo_more_unavailable(v4);
#endif
    v7 = find_carcode_index(v4);
    v8 = get_car_color_count_gtmenu(v7);
    v9 = get_car_color_table(v7);
    v10 = 0;
    if (v8 > 0) {
        do {
            v13 = get_car_color_name((car_id & 0xfff) + 1, find_car_color_code(v10, v9) << 0x18 >> 0x18, v2);
            crt_strcpy((v10 << 6) + (int)g_gtmenu_carinfo_color_names, v13);
            ++v10;
        } while (v10 < v8);
    }
    car_preview_set_color_gtmenu(0, car_id >> 0xc);
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, v2);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v14 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v14;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    car_logo_load(v4);
}

/* Car-info screen: open it for a car of the player's garage. */

extern CarListItem g_gtmenu_carinfo_garage_item;
void *garage_get_car(int slot_index);
void load_menu_page(char *page_name);

int carinfo_open_garage(int slot, int return_page)
{
    GarageCar *car;
    int entry;
    int base;
    int color;
    unsigned short code;
    int index;
    unsigned short code_again;
    int carcode;
    int color_count;
    int colors;
    int names;
    int name;
    int gear_chart[18];
    unsigned short prev_page;

    car = garage_get_car(slot);
    entry = (int)car_db_get_table(13)->entries;
    base = car_db_get_base();
    code = car->code;
    g_gtmenu_carinfo_garage_item.kind = 0;
    carinfo_item = (int)&g_gtmenu_carinfo_garage_item;
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_active = 1;
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_mode = 2;
    index = code & 0xfff;
    entry += index * 424;
    g_gtmenu_carinfo_garage_item.entry.car = (CarDbEntry *)entry;
    {
        int no_more = carinfo_more_unavailable(entry);
        code_again = car->code;
        carinfo_no_more = no_more;
    }
#else
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_active = 1;
    index = code & 0xfff;
    entry += index * 448;
    g_gtmenu_carinfo_garage_item.entry.car = (CarDbEntry *)entry;
    code_again = car->code;
    carinfo_mode = 2;
#endif
    car_preview_set_color_gtmenu(0, (unsigned int)code_again >> 0xc);
    carcode = find_carcode_index(entry);
    color_count = get_car_color_count_gtmenu(carcode);
    colors = get_car_color_table(carcode);
    color = 0;
    if (color_count > 0) {
        names = (int)g_gtmenu_carinfo_color_names;
        do {
            name = get_car_color_name((car->code & 0xfff) + 1, (char)find_car_color_code(color, colors), base);
            crt_strcpy((color << 6) + names, name);
            ++color;
        } while (color < color_count);
    }
    crt_memcpy((int)g_gtmenu_carinfo_car_record, car, 0x60);
    *(short *)g_gtmenu_carinfo_car_record += 1;
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)g_gtmenu_carinfo_car_record, base);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    g_gtmenu_cur_page_id = CARINFO_PAGE;
    g_gtmenu_prev_page_id = prev_page;
    load_menu_page("GARAGE-CAR.HTM");
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, car->racing_modification != 0, 0);
    car_preview_set_dirt(car->dirt);
    return car_logo_load(entry);
}

typedef struct {
    unsigned char lead_padding[388];
    unsigned int price;
} CarInfoBuySpec;

typedef struct {
    unsigned char lead_padding[12];
    CarInfoBuySpec *spec;
    int price;
} CarInfoBuyOffer;

int car_preview_get_color_gtmenu(int car_slot);
int garage_add_car(int entry, int flags);
long long __divdi3(long long, long long);
int garage_get_current_car(void);
int garage_car_count(void);
void garage_set_current_car(int garage_index);

int credits_get(void);
void credits_set(int credits);
int carinfo_buy_car(void)
{
    CarInfoBuyOffer *car = carinfo_item;
    long long money = (long long)credits_get() * 100;
    long long price;
    int ret = 0;

    price = (car->price != 0) ? (long long)car->price : (long long)car->spec->price;
    if (money < price) {
        return 2;
    }
    if (garage_add_car((int)car, (signed char)car_preview_get_color_gtmenu(0)) != 0) {
        ret = 3;
    } else {
        if (car->price != 0) {
            money -= (long long)car->price;
        } else {
            money -= (long long)car->spec->price;
        }
        credits_set((int)__divdi3(money, 100));
        if (garage_get_current_car() < 0) {
            ret = 1;
            garage_set_current_car(garage_car_count() - 1);
        }
    }
    return ret;
}

/* Makes the car-info screen's garage car the current car and syncs its special parts. */

int parts_sync_special_car(int car_entry);

void carinfo_select_garage_car(void)
{
    int slot;
    int car;

    garage_set_current_car(((CarListItem *)carinfo_item)->index);
    slot = garage_get_current_car();
    car = garage_get_car(slot);
    parts_sync_special_car(car);
}

int carinfo_get_spec_buf(void)
{
    return (int)g_gtmenu_carinfo_car_spec;
}

void shop_build_car_list(char maker, char list_type);

void dealer_list_prepare(int maker, int list_type)
{
    shop_build_car_list(maker, list_type);
}

/* A dealer page's scroll list widget: the list of the primary items, its first slot selected,
   and the last selection restored when returning from page 661. */

int item_list_primary(void);
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);
void scroll_list_activate_gtmenu(int input_mode);
void scroll_list_restore_selected(void);

CreatedList dealer_list_create(PageWidget *widget)
{
    /* preserves original stack frame layout and zero-init stores */
    struct { int a, b; } zeroed;
    CreatedList result;
    ScrollList *list;

    zeroed.b = 0;
    zeroed.a = 0;
    list = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)widget, item_list_primary(), 1);
    if (list == 0) {
        result.list = 0;
        return result;
    }
    scroll_list_set_slot_gtmenu(list, 0);
    if (list->items->head != 0) {
        scroll_list_activate_gtmenu(2);
        if (g_gtmenu_prev_page_id == 661) {
            scroll_list_restore_selected();
        }
    }
    result.list = list;
    return result;
}
