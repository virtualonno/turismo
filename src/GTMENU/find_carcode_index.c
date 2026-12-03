/* The index of the car code equal to code in the car-code list, or -1 when none is. */
#include "gt_crt.h"
#include "gtmenu_internal.h"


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
