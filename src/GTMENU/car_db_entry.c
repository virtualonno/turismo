#include "gt_config.h"
#include "region.h"
#include "gtmenu_internal.h"

void *car_db_get_entry(int id)
{
    char *base;

    base = (char *)car_db_get_table(0xd) + 0x18;
    return base + (id & 0xfff) * CAR_RECORD_SIZE;
}
