#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"
#include "gtmain_internal.h"
static char k_gtmain_setting_check_part_categories[32] = {
    0x22, 0x00, 0x10, 0x00, 0x11, 0x00, 0x21, 0x00, 0x1f, 0x00, 0x20, 0x00, 0x14, 0x00, 0x23, 0x00,
    0x1b, 0x00, 0x17, 0x00, 0x16, 0x00, 0x12, 0x00, 0x1d, 0x00, 0x1a, 0x00, 0x18, 0x00, 0xff, 0xff,
};

int check_car_parts(unsigned short *target)
{
    short *part;
    int result;
    int same;
    int *current;
    int type;
    int car;

    printf("    -- parts check --\n");
    current = &g_gtmain_tune_car_record_ptr;
    printf("\tcurrent car num <%d>    target car <%d>\n",
           *(unsigned short *)*current & 0xfff, target[0] & 0xfff);
    car = *(unsigned short *)*current & 0xfff;
    same = 1;
    if (car != (target[0] & 0xfff))
        return -1;

    part = (short *)k_gtmain_setting_check_part_categories;
    read_part:
    type = *part;
    if (type >= 0) {
        result = check_part((char *)target, type);
        if (result != 0)
            return result;
        part++;
        goto read_part;
    }

    if (target[15] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[13])
        same = 0;
    if (target[17] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[15])
        same = 0;
    if (target[2] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[0])
        same = 0;
    if (target[6] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[4])
        same = 0;
    if (target[8] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[6])
        same = 0;
    if (target[12] != ((TuneCar *)g_gtmain_tune_car_record_ptr)->parts[10])
        same = 0;
    return -(same ^ 1) & -2;
}
