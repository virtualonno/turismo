#include <stdio.h>
#include "gtmain_internal.h"


void setting_save_list_input_us(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_champ_points[i]);
    }
    printf("\n");
}

void print_championship_ranks(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_grid_order_map[i]);
    }
    printf("\n");
}
