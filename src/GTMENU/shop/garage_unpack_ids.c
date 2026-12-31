#include "shop/garage_car.h"
#include "../item_list.h"
int garage_car_count(void);

void garage_unpack_car_ids(void)
{
    int n = garage_car_count();
    int i;
    for (i = 0; i < n; i++) {
        (*(unsigned short *)garage_get_car(i))--;
    }
}

void garage_pack_car_ids(void)
{
    int count;
    int idx;
    int car_ptr;
    unsigned short packed_id;
    int frame_slots[2]; /* kept: retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B. */

    count = garage_car_count();
    if (count > 0) {
        idx = 0;
        do {
            car_ptr = (int)garage_get_car(idx);
            packed_id = *(unsigned short *)car_ptr;
            ++idx;
            *(short *)car_ptr = packed_id + 1;
        } while ((unsigned char)(idx < count) != 0);
    }
}
