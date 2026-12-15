#include "gt_config.h"
#include "region.h"
#include "menu_sfx.h"
#include "car_list.h"
#include "carinf_db.h"
#include "garage_car.h"
#include "garage_save.h"
#include "gtos_state.h"
#include "gt_crt.h"
#include "heap.h"
#include "item_list.h"
#include "part_type.h"
#include "gtmenu_internal.h"

static ItemList g_gtmenu_car_list_primary;
static ItemList g_gtmenu_car_list_secondary;
static CarListItem g_gtmenu_car_list_item_copy;

/* Shop lists: empty a list. */

void item_list_init(ItemList *list)
{
    list->head = 0;
    list->tail = 0;
    list->flags = 0;
    list->count = 0;
}

/* Shop lists: free every node of a list and empty it. */

void item_list_clear(ItemList *list)
{
    ItemNode *p = list->head;

    while (p != 0) {
        ItemNode *cur = p;
        p = p->next;
        heap_free(cur);
    }
    item_list_init(list);
}

static void item_list_append(ItemList *list, ItemNode *node)
{
    if (list->head != 0 && list->tail != 0) {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    } else {
        list->head = node;
        list->tail = node;
    }
    list->count++;
}

static int item_list_alloc_node(void)
{
    int node;

    node = heap_alloc(0x18);
    if (node != 0) {
        crt_memset(node, 0, 0x18);
    }
    return node;
}

/* The trade garage's car list: every car in the trade garage, appended to the primary car
   list. */

char *trade_garage_get_car(int idx);

void car_list_add_trade_garage(void)
{
    CarDbEntry *entries;
    int count;
    int i;
    unsigned short *car;
    struct CarListItem *item;
    int list_type;

    entries = car_db_get_table(13)->entries;
    count = trade_garage_count();
    i = 0;
    if (i < count) {
        list_type = CAR_LIST_GARAGE;
        do {
            car = trade_garage_get_car(i);
            item = item_list_alloc_node();
            /* Original: retail binary assumes menu heap allocation succeeds without null check. */
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = &entries[*car & 0xfff];
            item->index = i;
            item->price = 0;
            item->not_for_sale = 0;
            item_list_append(&g_gtmenu_car_list_primary, (ItemNode *)item);
            i++;
        } while (i < count);
    }
}

void car_list_noop(void)
{
}

/* The garage's car list: every car the player owns, appended to the primary car list. */

void *garage_get_car(int slot_index);

void car_list_add_garage(unsigned char list_type)
{
    CarDbEntry *entries = car_db_get_table(13)->entries;
    int count = garage_car_count();
    int i;

    for (i = 0; i < count; i++) {
        unsigned short *car = (unsigned short *)garage_get_car(i);
        struct CarListItem *item = (struct CarListItem *)item_list_alloc_node();
        /* Original: retail binary assumes menu heap allocation succeeds without null check. */
        item->kind = 0;
        item->list_type = list_type;
        item->entry.car = &entries[*car & 0x0fff];
        item->index = i;
        item->price = 0;
        item->not_for_sale = 0;
        item_list_append(&g_gtmenu_car_list_primary, (ItemNode *)item);
    }
}

/* Shop lists: offer a maker's used cars, from this cycle's used-car table, as a car list. */

/* One used car: its price in thousands, and its colour << 9 | car database index. */
typedef struct {
    unsigned short price;
    unsigned short car;
} UsedCar;

typedef struct {
    int count;
    UsedCar cars[1];
} UsedCarList;

void car_list_add_used(char maker, int list_type)
{
    CarDbEntry *entries = car_db_get_table(13)->entries;
    int cycle = used_car_cycle_index();
    UsedCarList *list;
    int i;

    used_car_table_bind();
    list = (UsedCarList *)used_car_find_maker(maker, (int *)used_car_get_cycle(cycle));
    for (i = 0; i < list->count; i++) {
        unsigned short index = list->cars[i].car & 0x1ff;
        CarDbEntry *entry = &entries[index];
        if (find_carcode_index((int)entry) >= 0 && entry->flag == 0) {
            struct CarListItem *item = (struct CarListItem *)item_list_alloc_node();
            /* Original: retail binary assumes menu heap allocation succeeds without null check. */
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = entry;
            item->index = index;
            item->price = list->cars[i].price * 1000;
            if (item->price == 0) {
                item->not_for_sale = 1;
            } else {
                item->not_for_sale = 0;
            }
            item->color = list->cars[i].car >> 9;
            item_list_append(&g_gtmenu_car_list_primary, (ItemNode *)item);
        }
    }
}

/* The dealer's car list: every car of one maker in the car database that matches the
   dealer's codes and has a car code, appended to the primary car list. */

void car_list_add_dealer(char maker, int list_type, char code_letter, int flag)
{
    struct CarDb *db;
    CarDbEntry *entries;
    CarDbEntry *entry;
    struct CarListItem *item;
    char code_1bc;
    int i;

    db = car_db_get_table(13);
    entries = db->entries;
    code_1bc = '0';
    for (i = 0; i < db->count; i++) {
        entry = &entries[i];
        if (entry->code[0] == maker && entry->code[4] == code_letter && entry->dealer_code == code_1bc && entry->flag == flag
            && find_carcode_index((int)entry) >= 0) {
            item = item_list_alloc_node();
            /* Original: retail binary assumes menu heap allocation succeeds without null check. */
            item->entry.car = entry;
            item->kind = 0;
            item->list_type = list_type;
            item->index = i;
            item->price = 0;
            if (item->entry.car->price == 0) {
                item->not_for_sale = 1;
            } else {
                item->not_for_sale = 0;
            }
            item_list_append(&g_gtmenu_car_list_primary, (ItemNode *)item);
        }
    }
}

/* Fills a car list: the garage, the used-car lot or a maker's dealer. */

void car_list_populate(int maker, int list_type)
{
    int code_letter;
    int flag;

    if (list_type == 2) {
        car_list_add_garage(2);
    } else {
        code_letter = 'n';
        if (list_type == 3) {
            car_list_add_used((signed char)maker, 3);
        } else {
            if (list_type == 1) {
                code_letter = 'r';
                flag = 1;
            } else {
                flag = 0;
            }
            car_list_add_dealer((signed char)maker, list_type, code_letter, flag);
        }
    }
}

/* Fills the car list with the parts of one parts-database table that fit the
   current garage car. */


typedef struct {
    unsigned char before_car_id[14];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowRacingMod;

typedef struct {
    unsigned char before_stage[3];
    unsigned char stage;
    unsigned short car_id;
    unsigned char tail[18];
} PartRowBrakes;

typedef struct {
    unsigned char before_car_id[54];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowSuspension;

typedef struct {
    unsigned char lead;
    unsigned char stage;
    unsigned char between_stage_and_car_id[48];
    unsigned short car_id;
    unsigned char tail[16 + PART_VAR_TAIL_EXTRA];
} PartRowTransmission;

typedef struct {
    unsigned char before_car_id[6];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowClutch;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[17 + PART_VAR_TAIL_EXTRA];
} PartRowMuffler;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowEngineAux;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char tail[14];
} PartRowEngineStep;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char after_car_id;
    unsigned char stage;
    unsigned char tail[16];
} PartRowNaTuning;

typedef struct {
    unsigned char before_car_id[26];
    unsigned short car_id;
    unsigned char between_car_id_and_stage[15];
    unsigned char stage;
    unsigned char tail[12 + PART_VAR_TAIL_EXTRA];
} PartRowTurbine;

typedef struct {
    unsigned char before_car_id[2];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowWeightRed;

typedef struct {
    unsigned char before_car_id[4];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowCompact;

static __inline__ int gtmain_part_fits_car(int part_type, void *base, int i, short car_id)
{
    char match = 0;

    switch (part_type) {
    case PART_RACING_MODIFICATION: {
        PartRowRacingMod *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_BRAKES: {
        PartRowBrakes *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_SUSPENSION: {
        PartRowSuspension *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_TRANSMISSION: {
        PartRowTransmission *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_CLUTCH: {
        PartRowClutch *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_MUFFLER: {
        PartRowMuffler *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_ROM_TUNING: {
        PartRowEngineAux *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_PORT_POLISH: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_INTERCOOLER: {
        PartRowEngineAux *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_ENGINE_BALANCE: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_NA_TUNING: {
        PartRowNaTuning *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_TURBINE: {
        PartRowTurbine *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_WEIGHT_REDUCTION: {
        PartRowWeightRed *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_DISPLACEMENT_INCREASE: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_FLYWHEEL:
    case PART_DRIVE_SHAFT:
    case PART_FRONT_STABILIZER:
    case PART_REAR_STABILIZER:
    case PART_TIRES: {
        PartRowCompact *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_BRAKE_CONTROLLER:
    case PART_COMPRESSION:
        break;
    }
    return match;
}

void part_list_populate(signed char unused0, signed char unused1, int part_type)
{
    CarinfTable *hdr;
    void *base;
    short car_id;
    int i;

    hdr = (CarinfTable *)car_db_get_table(part_type);
    base = hdr + 1;
    if (garage_get_current_car() < 0) {
        return;
    }

    car_id = (((GarageCar *)garage_get_car(garage_get_current_car()))->code & 0xfff) + 1;
    for (i = 0; i < hdr->count; i++) {
        if (gtmain_part_fits_car(part_type, base, i, car_id) != 0) {
            struct CarListItem *item = (struct CarListItem *)item_list_alloc_node();
            /* Original: retail binary assumes menu heap allocation succeeds without null check. */
            item->kind = 1;
            item->list_type = part_type;
            switch (part_type) {
            case PART_RACING_MODIFICATION:
                item->entry.part = (unsigned char *)((PartRowRacingMod *)base + i);
                break;
            case PART_BRAKES:
                item->entry.part = (unsigned char *)((PartRowBrakes *)base + i);
                break;
            case PART_SUSPENSION:
                item->entry.part = (unsigned char *)((PartRowSuspension *)base + i);
                break;
            case PART_TRANSMISSION:
                item->entry.part = (unsigned char *)((PartRowTransmission *)base + i);
                break;
            case PART_CLUTCH:
                item->entry.part = (unsigned char *)((PartRowClutch *)base + i);
                break;
            case PART_MUFFLER:
                item->entry.part = (unsigned char *)((PartRowMuffler *)base + i);
                break;
            case PART_ROM_TUNING:
                item->entry.part = (unsigned char *)((PartRowEngineAux *)base + i);
                break;
            case PART_PORT_POLISH:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_INTERCOOLER:
                item->entry.part = (unsigned char *)((PartRowEngineAux *)base + i);
                break;
            case PART_ENGINE_BALANCE:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_NA_TUNING:
                item->entry.part = (unsigned char *)((PartRowNaTuning *)base + i);
                break;
            case PART_TURBINE:
                item->entry.part = (unsigned char *)((PartRowTurbine *)base + i);
                break;
            case PART_WEIGHT_REDUCTION:
                item->entry.part = (unsigned char *)((PartRowWeightRed *)base + i);
                break;
            case PART_DISPLACEMENT_INCREASE:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_FLYWHEEL:
            case PART_DRIVE_SHAFT:
            case PART_FRONT_STABILIZER:
            case PART_REAR_STABILIZER:
            case PART_TIRES:
                item->entry.part = (unsigned char *)((PartRowCompact *)base + i);
                break;
            case PART_BRAKE_CONTROLLER:
            case PART_COMPRESSION:
                break;
            }
            item->index = i;
            item_list_append(&g_gtmenu_car_list_primary, (ItemNode *)item);
        }
    }
}

/* A car list's node by position: copied to g_gtmenu_car_list_item_copy, which is returned (0 when the list is shorter). */

static int item_list_get_node(ItemList *list, int index)
{
    ItemNode *node;
    int i;

    for (node = list->head, i = 0; node != 0; node = node->next, i++) {
        if (i == index) {
            crt_memcpy(&g_gtmenu_car_list_item_copy, node, sizeof(CarListItem));
            return (int)&g_gtmenu_car_list_item_copy;
        }
    }
    return 0;
}

static int item_list_selected_buf(void)
{
    return (int)&g_gtmenu_car_list_item_copy;
}

int item_list_primary(void)
{
    return (int)&g_gtmenu_car_list_primary;
}

static int item_list_secondary(void)
{
    return (int)&g_gtmenu_car_list_secondary;
}

void game_day_set(int day)
{
    g_gtmenu_game_day = day;
}

int game_day_get(void)
{
    return g_gtmenu_game_day;
}

int game_day_advance(int days)
{
    int prev_day;

    prev_day = g_gtmenu_game_day;
    g_gtmenu_game_day = days + prev_day;
    return prev_day;
}

int used_car_cycle_index(void)
{
    int day;

    day = game_day_get();
    return day % 0x258 / 0xa;
}

void shop_lists_init(void)
{
    item_list_init(&g_gtmenu_car_list_primary);
    item_list_init(&g_gtmenu_car_list_secondary);
}

void save_state_reset(void)
{
    GtosSpuState *save;
    short *count;

    credits_set(0x2710);
    garage_set_current_car(-1);
    game_day_set(1);
    save = (GtosSpuState *)g_gtmenu_gtos_player_state;
    count = &save->garage_count;
    *count = 0;
    crt_memset(save->garage, 0, sizeof(save->garage));
    crt_memset(save->owned_parts, 0, 0x425);
    crt_memset(save->records.license_rank[0], 0, 8);
    crt_memset(save->records.license_rank[1], 0, 8);
    crt_memset(save->records.license_rank[2], 0, 8);
}

void shop_lists_clear(void)
{
    item_list_clear(&g_gtmenu_car_list_primary);
    item_list_clear(&g_gtmenu_car_list_secondary);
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

int garage_add_car_entry(int entry, int flags)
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
    template_index = lookup_car_db_entry(car_table + data_index * CAR_RECORD_SIZE, info, 0);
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

typedef struct {
    char pad_0[0x40];
    GarageSave garage;
} PlayerStateWithGarage;

int garage_remove_car(int index)
{
    int i;
    int count = g_gtmenu_garage_car_count;
    PlayerStateWithGarage *state = (PlayerStateWithGarage *)g_gtmenu_gtos_player_state;
    GarageCar *cars = state->garage.cars;
    int *prices = state->garage.car_prices;

    if (count == 0) {
        return -1;
    }
    for (i = index; i < count - 1; i++) {
        crt_memcpy(&cars[i], &cars[i + 1], sizeof(GarageCar));
        prices[i] = prices[i + 1];
    }
    state->garage.count--;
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

static int item_list_get_node(ItemList *list, int index);
int item_list_primary(void);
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
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        carinfo_open_list((CarListItem *)item_list_get_node((ItemList *)item_list_primary(), index), *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    case CAR_LIST_PAGE_GARAGE:
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        carinfo_open_garage(index, *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    }
}

void car_list_load_for_page(int page_id)
{
    int special_maker;
    int used_maker;

    switch (page_id) {
    case CAR_LIST_PAGE_TOYOTA_SPECIAL:
        special_maker = 0x74;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_NISSAN_SPECIAL:
        special_maker = 0x6e;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_HONDA_SPECIAL:
        special_maker = 0x68;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_SUBARU_SPECIAL:
        special_maker = 0x73;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_MAZDA_SPECIAL:
        special_maker = 0x61;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_MITSUBISHI_SPECIAL:
        special_maker = 0x6d;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_ASTON_SPECIAL:
        special_maker = 0x6c;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_TVR_SPECIAL:
        special_maker = 0x76;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_CHRYSLER_SPECIAL:
        special_maker = 0x64;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_CHEVROLET_SPECIAL:
        special_maker = 0x63;
        dealer_list_prepare(special_maker, 1);
        return;
    case CAR_LIST_PAGE_TOYOTA_USED:
        used_maker = 0x74;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_NISSAN_USED:
        used_maker = 0x6e;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_HONDA_USED:
        used_maker = 0x68;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_SUBARU_USED:
        used_maker = 0x73;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_MAZDA_USED:
        used_maker = 0x61;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_MITSUBISHI_USED:
        used_maker = 0x6d;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_ASTON_USED:
        used_maker = 0x6c;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_TVR_USED:
        used_maker = 0x76;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_CHRYSLER_USED:
        used_maker = 0x64;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_CHEVROLET_USED:
        used_maker = 0x63;
        dealer_list_prepare(used_maker, 3);
        return;
    case CAR_LIST_PAGE_GARAGE:
        garage_catalog_prepare(0x67, 2);
        /* fallthrough */
    default:
        return;
    }
}
