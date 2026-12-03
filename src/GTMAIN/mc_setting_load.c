#include <sys/types.h>
#include <stdio.h>
#include "gtmain_internal.h"

int setting_load_slot(char *data, int slot)
{
    struct setting { char bytes[96]; };
    struct slot { char prefix[18]; struct setting setting; char suffix[2]; };
    struct slot *slots;
    if (slot < 120) {
        slots = (struct slot *)(data + 512);
        *(struct setting *)g_gtmain_tune_car_record_ptr = slots[slot].setting;
        printf("====================== setting %d loaded =========================\n", slot);
        return 1;
    }
    return 0;
}
