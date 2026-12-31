#include "gt_config.h"
#include "car/car_decls.h"
#include "../gtmain_internal.h"

int car_paint_count(int car_idx)
{
    return *(unsigned char *)packed_u16_list_at((char *)g_gtmain_sysdat_car_colors, car_idx);
}

int lcg_next(int *seed)
{
    int prev;
    int next;

    prev = *seed;
    next = prev + (prev << 4) + 0x11;
    *seed = next;
    return next;
}
#if GT_LOCALE_WEST

#endif

int car_color_table(int car)
{
    return (int)packed_u16_list_at((char *)g_gtmain_sysdat_car_colors, car);
}

int color_code(int color, struct CarColorTable *tab)
{
    int i;

    for (i = 0; i < tab->count; i++) {
        if (color == tab->entries[i].color) {
            return tab->entries[i].code;
        }
    }
    return 0;
}
