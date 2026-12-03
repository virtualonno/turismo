/* The index of the car whose code is code, or -1. */
#include "gt_crt.h"
#include "gtmain_internal.h"


int find_car_index_by_code(int code)
{
    int count;
    int i;

    count = car_count();
    for (i = 0; i < count; i++) {
        if (strcmp(code, car_code_by_index(i)) == 0) {
            return i;
        }
    }
    return -1;
}
