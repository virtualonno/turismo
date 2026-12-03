#include "car_list.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

typedef struct {
    char before_count[90];
    unsigned short count;
    int car_ids[100];
    /* 100 garage car records at +492, stride 96 bytes (sizeof(GarageCar)).
     * Kept as byte arrays because the template copy below spans 108 bytes. */
    char records[100][96];
} GaragePlayerState;

void parts_mark_car_owned();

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
