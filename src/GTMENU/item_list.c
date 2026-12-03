#include "car_list.h"
#include "carinf_db.h"
#include "garage_car.h"
#include "gt_crt.h"
#include "heap.h"
#include "item_list.h"
#include "part_type.h"
#include "gtmenu_internal.h"

/* Shop lists: empty a list. */

void item_list_init(ItemList *list)
{
    list->head = 0;
    list->tail = 0;
    list->cleared_tail_reserved = 0;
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

struct MenuItemLinkNode {
    struct MenuItemLinkNode *prev;
    struct MenuItemLinkNode *next;
};
struct MenuItemLinkList {
    struct MenuItemLinkNode *head;
    struct MenuItemLinkNode *tail;
    int count;
};

void item_list_append(struct MenuItemLinkList *list, struct MenuItemLinkNode *node)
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

int item_list_alloc_node(void)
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

int trade_garage_count(void);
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
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = &entries[*car & 0xfff];
            item->index = i;
            item->price = 0;
            item->not_for_sale = 0;
            item_list_append(g_gtmenu_car_list_primary, item);
            i++;
        } while (i < count);
    }
}

void car_list_noop(void)
{
}

/* The garage's car list: every car the player owns, appended to the primary car list. */

int garage_car_count(void);
void *garage_get_car(int slot_index);

void car_list_add_garage(unsigned char list_type)
{
    CarDbEntry *entries = car_db_get_table(13)->entries;
    int count = garage_car_count();
    int i;

    for (i = 0; i < count; i++) {
        unsigned short *car = (unsigned short *)garage_get_car(i);
        struct CarListItem *item = (struct CarListItem *)item_list_alloc_node();
        item->kind = 0;
        item->list_type = list_type;
        item->entry.car = &entries[*car & 0x0fff];
        item->index = i;
        item->price = 0;
        item->not_for_sale = 0;
        item_list_append((struct MenuItemLinkList *)g_gtmenu_car_list_primary, (struct MenuItemLinkNode *)item);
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

int used_car_cycle_index(void);
void used_car_table_bind(void);
int used_car_get_cycle(int cycle);
int *used_car_find_maker(char maker_char, int *table);
int find_carcode_index(int code);
struct MenuItemLinkList;
struct MenuItemLinkNode;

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
            item_list_append((struct MenuItemLinkList *)g_gtmenu_car_list_primary, (struct MenuItemLinkNode *)item);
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
            item_list_append(g_gtmenu_car_list_primary, item);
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

extern char g_gtmenu_car_list_primary[];
int garage_get_current_car(void);

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_VAR_TAIL_EXTRA 0
#else
#define PART_VAR_TAIL_EXTRA 4
#endif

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
            item_list_append((struct MenuItemLinkList *)g_gtmenu_car_list_primary, (struct MenuItemLinkNode *)item);
        }
    }
}

/* A car list's node by position: copied to g_gtmenu_car_list_item_copy, which is returned (0 when the list is shorter). */

int item_list_get_node(ItemList *list, int index)
{
    ItemNode *node;
    int i;

    for (node = list->head, i = 0; node != 0; node = node->next, i++) {
        if (i == index) {
            crt_memcpy(g_gtmenu_car_list_item_copy, node, sizeof(CarListItem));
            return (int)g_gtmenu_car_list_item_copy;
        }
    }
    return 0;
}

static int item_list_selected_buf(void)
{
    return (int)g_gtmenu_car_list_item_copy;
}

int item_list_primary(void)
{
    return (int)g_gtmenu_car_list_primary;
}

static int item_list_secondary(void)
{
    return (int)g_gtmenu_car_list_secondary;
}
