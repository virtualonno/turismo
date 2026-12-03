#include "gtmenu_internal.h"
#include "item_list.h"
#include "car_list.h"

int item_list_get_node(ItemList *list, int index);
int item_list_primary();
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
