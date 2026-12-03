#include "gt_crt.h"
#include "gtmain_internal.h"



void clear_championship_points(void)
{
    int i;

    crt_memset(g_gtmain_champ_points, 0, 6 * sizeof(*g_gtmain_champ_points));
    for (i = 0; i < 6; i++) {
        g_gtmain_grid_order_map[i] = i;
    }
    setting_save_list_input_us("Clear");
}
