#include "gt_crt.h"
#include "gtmenu_internal.h"


int find_link_area_group(int group_name)
{
    int group;
    int v2;

    group = g_gtmenu_link_group_list;
    if (group != 0) {
        v2 = group + 8;
        for (;;) {
            if (strcmp(v2, group_name) != 0) {
                group = *(int *)group;
                v2 = group + 8;
                if (group != 0) {
                    continue;
                }
            }
            break;
        }
    }
    return group;
}
