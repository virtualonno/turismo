#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

int alloc_page_node_list(void)
{
    int list;

    list = heap_alloc(8);
    crt_memset(list, 0, 8);
    return list;
}
