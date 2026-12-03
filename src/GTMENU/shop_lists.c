#include "car_list.h"
#include "garage_car.h"
#include "garage_save.h"
#include "gt_crt.h"
#include "item_list.h"
#include "gtmenu_internal.h"

void shop_lists_init(void)
{
    item_list_init((ItemList *)g_gtmenu_car_list_primary);
    item_list_init((ItemList *)g_gtmenu_car_list_secondary);
}

#ifdef VERSION_US
void credits_set(int);
#else
#endif

void save_state_reset(void)
{
    char *save;
    short *count;

    /* The North American build uses a separately named setter. */
#ifdef VERSION_US
    credits_set(0x2710);
#else
    credits_set(0x2710);
#endif
    garage_set_current_car(-1);
    game_day_set(1);
    save = g_gtmenu_gtos_player_state;
    count = (short *)(save + 90);
    *count = 0;
    crt_memset((save + 492), 0, 0x2580);
    crt_memset((save + 10092), 0, 0x425);
    crt_memset((save + 11156), 0, 8);
    crt_memset((save + 11164), 0, 8);
    crt_memset((save + 11172), 0, 8);
}

void shop_lists_clear(void)
{
    item_list_clear((ItemList *)g_gtmenu_car_list_primary);
    item_list_clear((ItemList *)g_gtmenu_car_list_secondary);
}

static void shop_lists_reset(void)
{
    shop_lists_clear();
}

typedef struct {
    char before_count[90];
    unsigned short count;
    int car_ids[100];
    /* 100 garage car records at +492, stride 96 bytes (sizeof(GarageCar)).
     * Kept as byte arrays because the template copy below spans 108 bytes. */
    char records[100][96];
} GaragePlayerState;

void parts_mark_car_owned(GarageCar *car);

int garage_add_car(int entry, int flags)
{
    int index;
    GaragePlayerState *state;
    char *record;
    int *object_slot;
    int info;
    char *data;
    char *block;
    char *car_table;
    char *templates;
    unsigned short data_index;
    int template_index;
    int object;
    unsigned short count;

    index = g_gtmenu_garage_car_count;
    state = &g_gtmenu_gtos_player_state;
    record = state->records[index];
    object_slot = &state->car_ids[index];
    info = car_db_get_base();
    data = (char *)car_db_get_table(13);
    block = (char *)car_db_get_table(0);
    car_table = data + 24;
    templates = block + 24;
    if (index >= 100) {
        return -1;
    }
    crt_memset(record, 0, 96);
    data_index = ((CarListItem *)entry)->index;
#if defined(VERSION_US) || defined(VERSION_EU)
    template_index = lookup_car_db_entry(car_table + data_index * 424, info, 0);
#else
    template_index = lookup_car_db_entry(car_table + data_index * 448, info, 0);
#endif
    crt_memcpy(record, templates + template_index * 108, 108);
    *(short *)record = (*(unsigned short *)record - 1 & 0xfff) | (signed char)flags << 12;
    parts_mark_car_owned(record);
    object = ((CarListItem *)entry)->price;
    if (object == 0) {
        *object_slot = ((CarListItem *)entry)->entry.car->price;
    } else {
        *object_slot = object;
    }
    count = state->count;
    state->count = count + 1;
    return 0;
}

/* Remove a car from the player's garage, closing the gap in its cars and prices; -1 when the garage is empty. */

int garage_remove_car(int index)
{
    int i;
    int count = g_gtmenu_garage_car_count;
    char *state = g_gtmenu_gtos_player_state;
    GarageCar *cars = ((GarageSave *)(state + 0x40))->cars;
    int *prices = ((GarageSave *)(state + 0x40))->car_prices;

    if (count == 0) {
        return -1;
    }
    for (i = index; i < count - 1; i++) {
        crt_memcpy(&cars[i], &cars[i + 1], sizeof(GarageCar));
        prices[i] = prices[i + 1];
    }
    ((GarageSave *)(state + 0x40))->count--;
    return 0;
}

int garage_car_count(void)
{
    int count;

    count = *(short *)&g_gtmenu_garage_car_count;
    return count;
}

static void garage_set_car_count(int count)
{
    *(short *)&g_gtmenu_garage_car_count = count;
}

extern char g_gtmenu_garage_cars[];

void *garage_get_car(int slot_index)
{
    char *base = g_gtmenu_garage_cars;

    if (slot_index < 0) {
        return 0;
    }
    return base + slot_index * 96;
}

extern int g_gtmenu_garage_car_prices[];

int garage_get_car_price(int car_index)
{
    int *base = g_gtmenu_garage_car_prices;

    if (car_index < 0) {
        return 0;
    }
    return base[car_index];
}

/* Shop lists: clear them, then fill the car list for a maker and list type. */

void shop_build_car_list(char maker, char list_type)
{
    shop_lists_clear();
    car_list_populate(maker, list_type);
}

void shop_clear_stub_list(void)
{
    shop_lists_clear();
    car_list_noop();
}

void shop_build_trade_list(void)
{
    shop_lists_clear();
    car_list_add_trade_garage();
}

static void shop_build_part_list(signed char category, signed char sub_id, int filter, int keep_existing)
{
    if (keep_existing == 0) {
        shop_lists_clear();
    }
    part_list_populate(category, sub_id, filter);
}

void garage_set_current_car(int garage_index)
{
    *(short *)&g_gtmenu_selected_garage_idx = garage_index;
}

int garage_get_current_car(void)
{
    int cur_car;

    cur_car = *(short *)&g_gtmenu_selected_garage_idx;
    return cur_car;
}

int item_list_get_node(ItemList *list, int index);
int item_list_primary(void);
void menu_play_sfx_gtmenu(int id);
int carinfo_open_list(CarListItem *item, int return_page);

enum {
    CAR_LIST_PAGE_TOYOTA_SPECIAL = 0x35,
    CAR_LIST_PAGE_NISSAN_SPECIAL = 0x39,
    CAR_LIST_PAGE_HONDA_SPECIAL = 0x3d,
    CAR_LIST_PAGE_SUBARU_SPECIAL = 0x41,
    CAR_LIST_PAGE_MAZDA_SPECIAL = 0x45,
    CAR_LIST_PAGE_MITSUBISHI_SPECIAL = 0x49,
    CAR_LIST_PAGE_ASTON_SPECIAL = 0x4d,
    CAR_LIST_PAGE_TVR_SPECIAL = 0x51,
    CAR_LIST_PAGE_CHRYSLER_SPECIAL = 0x55,
    CAR_LIST_PAGE_CHEVROLET_SPECIAL = 0x59,
    CAR_LIST_PAGE_TOYOTA_USED = 0x5a,
    CAR_LIST_PAGE_NISSAN_USED = 0x5b,
    CAR_LIST_PAGE_HONDA_USED = 0x5c,
    CAR_LIST_PAGE_SUBARU_USED = 0x5d,
    CAR_LIST_PAGE_MAZDA_USED = 0x5e,
    CAR_LIST_PAGE_MITSUBISHI_USED = 0x5f,
    CAR_LIST_PAGE_ASTON_USED = 0x60,
    CAR_LIST_PAGE_TVR_USED = 0x61,
    CAR_LIST_PAGE_CHRYSLER_USED = 0x62,
    CAR_LIST_PAGE_CHEVROLET_USED = 0x63,
    CAR_LIST_PAGE_GARAGE = 0x6e
};

void car_list_select_item(int index)
{
    switch (*(unsigned short *)&g_gtmenu_cur_page_id) {
    case CAR_LIST_PAGE_TOYOTA_SPECIAL:
    case CAR_LIST_PAGE_NISSAN_SPECIAL:
    case CAR_LIST_PAGE_HONDA_SPECIAL:
    case CAR_LIST_PAGE_SUBARU_SPECIAL:
    case CAR_LIST_PAGE_MAZDA_SPECIAL:
    case CAR_LIST_PAGE_MITSUBISHI_SPECIAL:
    case CAR_LIST_PAGE_ASTON_SPECIAL:
    case CAR_LIST_PAGE_TVR_SPECIAL:
    case CAR_LIST_PAGE_CHRYSLER_SPECIAL:
    case CAR_LIST_PAGE_CHEVROLET_SPECIAL:
    case CAR_LIST_PAGE_TOYOTA_USED:
    case CAR_LIST_PAGE_NISSAN_USED:
    case CAR_LIST_PAGE_HONDA_USED:
    case CAR_LIST_PAGE_SUBARU_USED:
    case CAR_LIST_PAGE_MAZDA_USED:
    case CAR_LIST_PAGE_MITSUBISHI_USED:
    case CAR_LIST_PAGE_ASTON_USED:
    case CAR_LIST_PAGE_TVR_USED:
    case CAR_LIST_PAGE_CHRYSLER_USED:
    case CAR_LIST_PAGE_CHEVROLET_USED:
        menu_play_sfx_gtmenu(5);
        carinfo_open_list((CarListItem *)item_list_get_node((ItemList *)item_list_primary(), index), *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    case CAR_LIST_PAGE_GARAGE:
        menu_play_sfx_gtmenu(5);
        carinfo_open_garage(index, *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    }
}

void car_list_load_for_page(int page_id)
{
    int v2;
    int v3;

    switch (page_id) {
    case CAR_LIST_PAGE_TOYOTA_SPECIAL:
        v2 = 0x74;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_NISSAN_SPECIAL:
        v2 = 0x6e;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_HONDA_SPECIAL:
        v2 = 0x68;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_SUBARU_SPECIAL:
        v2 = 0x73;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_MAZDA_SPECIAL:
        v2 = 0x61;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_MITSUBISHI_SPECIAL:
        v2 = 0x6d;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_ASTON_SPECIAL:
        v2 = 0x6c;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_TVR_SPECIAL:
        v2 = 0x76;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_CHRYSLER_SPECIAL:
        v2 = 0x64;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_CHEVROLET_SPECIAL:
        v2 = 0x63;
        dealer_list_prepare(v2, 1);
        return;
    case CAR_LIST_PAGE_TOYOTA_USED:
        v3 = 0x74;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_NISSAN_USED:
        v3 = 0x6e;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_HONDA_USED:
        v3 = 0x68;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_SUBARU_USED:
        v3 = 0x73;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_MAZDA_USED:
        v3 = 0x61;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_MITSUBISHI_USED:
        v3 = 0x6d;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_ASTON_USED:
        v3 = 0x6c;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_TVR_USED:
        v3 = 0x76;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_CHRYSLER_USED:
        v3 = 0x64;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_CHEVROLET_USED:
        v3 = 0x63;
        dealer_list_prepare(v3, 3);
        return;
    case CAR_LIST_PAGE_GARAGE:
        garage_catalog_prepare(0x67, 2);
    default:
        return;
    }
}
