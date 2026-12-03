#include "car_physics.h"
#include "gtmain_internal.h"
/* Race standings: links the cars in finishing order and gives each its place. */

extern int g_gtmain_race_order_list_head;
extern int replay_mode;
extern unsigned char g_gtmain_grid_order_map[];
extern short g_gtmain_total_entrant_slots;
extern char g_gtmain_car_slots[];

void sort_race_standings(void)
{
    CarSlot *car;
    CarSlot *p;
    CarSlot *prev;
    unsigned int finish_time;
    int rank;
    int i;

    g_gtmain_race_order_list_head = 0;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        finish_time = car->finish_time;
        rank = car->phys.rank;
        prev = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            if (finish_time < p->finish_time) {
                break;
            }
            if (finish_time == p->finish_time && finish_time == -1 && rank < p->phys.rank) {
                break;
            }
            prev = p;
        }
        car->race_next = p;
        if (prev == 0) {
            g_gtmain_race_order_list_head = (int)car;
        } else {
            prev->race_next = car;
        }
    }
    if (replay_mode == 0) {
        i = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            g_gtmain_grid_order_map[p->entry] = i;
            p->race_place = i;
            i++;
        }
    }
}

typedef struct Car {
    char lead_padding[4];
    struct Car *next;
    char between_next_and_kind_padding[0x12];
    short kind;
    char pad1C[0xD18];
} Car;

extern signed char g_gtmain_player_car_slot_meta[];

enum {
    STANDINGS_CAR_P1 = 1,
    STANDINGS_CAR_P2 = 2
};

void record_player_positions(void)
{
    Car *car;
    int i;

    i = 0;
    for (car = (Car *)g_gtmain_race_order_list_head; car != 0; car = car->next) {
        switch (car->kind) {
        case STANDINGS_CAR_P1:
            g_gtmain_player_car_slot_meta[1] = i;
            break;
        case STANDINGS_CAR_P2:
            g_gtmain_player_car_slot_meta[4] = i;
            break;
        }
        i++;
    }
}

void commit_player_positions(void)
{
    if (replay_mode == 0) {
        g_gtmain_player_car_slot_meta[2] = g_gtmain_player_car_slot_meta[1];
        g_gtmain_player_car_slot_meta[5] = g_gtmain_player_car_slot_meta[4];
    }
}

typedef struct RaceLinkEntry {
    char before_next_padding[4];
    struct RaceLinkEntry *next;
    struct RaceLinkEntry *savedNext;
    char padC[0xD28];
} RaceLinkEntry;

extern int g_gtmain_champ_standings_head;

void snapshot_race_standings(void)
{
    int i;
    RaceLinkEntry *car;

    g_gtmain_champ_standings_head = g_gtmain_race_order_list_head;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((RaceLinkEntry *)g_gtmain_car_slots)[i];
        car->savedNext = car->next;
    }
}

struct Entry {
    char before_next_padding[8];
    struct Entry *next;
    char padC[24];
    unsigned short index;
    unsigned short key;
    char tail_padding[3340];
};

extern signed char g_gtmain_champ_place_points[20];
extern int g_gtmain_champ_overall_place;
extern short g_gtmain_active_car_count;

void sort_championship_standings(void)
{
    int i;
    struct Entry *entry;
    struct Entry *prev;
    struct Entry *curr;
    unsigned short key;

    g_gtmain_champ_standings_head = 0;
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        entry = &((struct Entry *)g_gtmain_car_slots)[i];
        prev = 0;
        curr = (struct Entry *)g_gtmain_champ_standings_head;
        key = (entry->key += g_gtmain_champ_place_points[entry->index]);
        while (curr != 0 && key < curr->key) {
            prev = curr;
            curr = curr->next;
        }
        entry->next = curr;
        if (prev == 0)
            g_gtmain_champ_standings_head = (int)entry;
        else
            prev->next = entry;
    }
    entry = (struct Entry *)g_gtmain_car_slots;
    curr = (struct Entry *)g_gtmain_champ_standings_head;
    for (i = 0; curr != entry; i++)
        curr = curr->next;
    *(unsigned char *)&g_gtmain_champ_overall_place = i;
}
