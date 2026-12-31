#include "parts/part_table.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"
#include "tuning/car_setup.h"

/* The index of the car code equal to code in the car-code list, or -1 when none is. */

int find_carcode_index(int code)
{
    int count;
    int index;

    count = get_carcode_count();
    for (index = 0; index < count; index++) {
        if (strcmp(code, get_carcode_entry(index)) == 0) {
            return index;
        }
    }
    return -1;
}

#define CAR_DB_FIND_ENTRY_FN find_car_db_entry
#include "car/car_db_find_entry.inc"
#undef CAR_DB_FIND_ENTRY_FN
