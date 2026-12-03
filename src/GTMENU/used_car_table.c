#include "archive.h"
#include "gtmenu_internal.h"
#include "used_car_lot.h"

void used_car_table_bind(void)
{
    int arc_base;

    arc_base = g_gtmenu_raw_arc_base;
    g_gtmenu_used_car_lot_ptr = arc_base + ((ArchiveHeader *)arc_base)->entries[4].offset;
}

static int used_car_table_get(void)
{
    return g_gtmenu_used_car_lot_ptr;
}

/* Used-car lot: its number of sale cycles. */


static int used_car_cycle_count(void)
{
    return ((UsedCarLot *)g_gtmenu_used_car_lot_ptr)->cycle_count;
}

/* Used-car lot: the maker lists of one sale cycle. */


int used_car_get_cycle(int cycle)
{
    UsedCarLot *lot = (UsedCarLot *)g_gtmenu_used_car_lot_ptr;

    return (int)lot + lot->cycle_offsets[cycle];
}

int *used_car_find_maker(char maker_char, int *table)
{
    int n;
    int i;

    n = 0;
    switch (maker_char) {
    case 'n':
        n = 1;
        break;
    case 'm':
        n = 2;
        break;
    case 'h':
        n = 3;
        break;
    case 'a':
        n = 4;
        break;
    case 's':
        n = 5;
        break;
    }
    for (i = 0; i < n; i++) {
        table = (int *)((char *)table + ((*table << 2) + 4));
    }
    return table;
}
