#include "gtmenu_internal.h"
#include "heap.h"
#include "carinf_db.h"

CarinfDb *load_carinf_db(int buf);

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


int car_db_get_table(int idx)
{
    CarinfDb *db;

    db = (CarinfDb *)g_gtmenu_car_db_ptr;
    return (int)db + db->tables[idx].offset;
}

int car_db_get_base(void)
{
    return g_gtmenu_car_db_ptr;
}
