#include "system_dat.h"
#include "gtmenu_internal.h"

void *get_carcode_entry(int index)
{
    int off = index * 6 + 32;
    return carcode_table + off;
}
