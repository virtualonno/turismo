#include "gtmain_internal.h"

void update_car_audio(void *scratch, void *car, int car_index, int prio);

void update_all_car_audio(void)
{
    int node;
    int v2;
    int v3;
    int v4;

    node = g_gtmain_car_render_sort_head;
    v2 = 0;
    v3 = 8;
    v4 = 0x1f800000;
    if (node != 0) {
        do {
            update_car_audio(v4, node, v2, v3);
            node = *(int *)node;
            ++v2;
            v3 += 5;
        } while (node != 0);
    }
}
