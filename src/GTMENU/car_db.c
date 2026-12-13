#include "archive.h"
#include "car_db.h"
#include "carinf_db.h"
#include "gt_crt.h"
#include "heap.h"
#include "used_car_lot.h"
#include "gtmenu_internal.h"

static int g_gtmenu_car_db_ptr;
static int g_gtmenu_used_car_lot_ptr;

void gtmenu_cleanup(void)
{
    page_layout_free();
    page_invalidate_hit_rects();
    page_widgets_free();
    bgm_stop();
}

void car_db_reset_ptrs(void)
{
    g_gtmenu_car_db_ptr = 0;
    g_gtmenu_used_car_lot_ptr = 0;
}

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

CarinfDb *load_carinf_db(int dest_buf);

void car_db_load(void)
{
    g_gtmenu_car_db_ptr = load_carinf_db(0);
}

static void car_db_free(void)
{
    heap_free((void *)g_gtmenu_car_db_ptr);
    g_gtmenu_car_db_ptr = 0;
}

/* Finds a table of the car database file by its directory slot. */

struct CarDb *car_db_get_table(int idx)
{
    CarinfDb *db;

    db = (CarinfDb *)g_gtmenu_car_db_ptr;
    return (struct CarDb *)((int)db + db->tables[idx].offset);
}

int car_db_get_base(void)
{
    return g_gtmenu_car_db_ptr;
}

/* realloc for the menu heap: forwards to gtmenu_realloc. */
void *gtmenu_realloc(void *ptr, unsigned int size);

void *gtmenu_realloc_stub(void *ptr, unsigned int size)
{
    return gtmenu_realloc(ptr, size);
}

unsigned short car_db_find_by_code(char *name)
{
    struct CarDb *db = car_db_get_table(13);
    CarDbEntry *entries = db->entries;
    int found = -1;
    int i;

    for (i = 0; i < db->count && found < 0; i++) {
        if (strcmp(entries[i].code, name) == 0) {
            found = i;
        }
    }
    if (found < 0) {
        found = 0;
    }
    return found;
}
