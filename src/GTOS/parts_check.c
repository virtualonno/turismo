#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"
#include "gtos_internal.h"
extern short k_gtos_part_check_categories[16];

int check_car_parts(unsigned short *target)
{
    short *categories;
    int result;
    int match;
    int *current;
    unsigned short targetNum;

    printf("    -- parts check --\n");
    current = &g_gtos_current_car_setting_ptr;
    match = *(unsigned short *)*current & 0xfff;
    targetNum = target[0] & 0xfff;
    printf("\tcurrent car num <%d>    target car <%d>\n", match, targetNum);
    match = 1;
    if ((*(unsigned short *)*current & 0xfff) != (target[0] & 0xfff)) {
        return -1;
    }
    categories = k_gtos_part_check_categories;
    for (;;) {
        int category = *categories;
        if (category < 0)
            break;
        result = check_part((unsigned char *)target, category);
        if (result != 0)
            return result;
        categories++;
    }
    if (target[15] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[13])
        match = 0;
    if (target[17] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[15])
        match = 0;
    if (target[2] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[0])
        match = 0;
    if (target[6] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[4])
        match = 0;
    if (target[8] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[6])
        match = 0;
    if (target[12] != ((TuneCar *)g_gtos_current_car_setting_ptr)->parts[10])
        match = 0;
    return (-(match ^ 1)) & -2;
}
