#include "gtmenu_internal.h"

static void shop_build_part_list(signed char category, signed char sub_id, int filter, int keep_existing)
{
    if (keep_existing == 0) {
        shop_lists_clear();
    }
    part_list_populate(category, sub_id, filter);
}
