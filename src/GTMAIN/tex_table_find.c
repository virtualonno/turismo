#include "gt_crt.h"
#include "gtmain_internal.h"


int tex_table_find(char *name)
{
    int i;
    for (i = 0; i < g_gtmain_tex_slot_count; i++) {
        if (strcmp(g_gtmain_tex_slot_array_ptr + i * 24, name) == 0) {
            return i;
        }
    }
    return -1;
}
