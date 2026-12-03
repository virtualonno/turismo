#include "heap.h"
#include "scroll_list.h"
#include "gt_crt.h"


struct ScrollListObject *scroll_list_alloc_gtmenu(void)
{
    struct ScrollListObject *list;

    list = heap_alloc(sizeof(*list));
    if (list != 0) {
        crt_memset(list, 0, sizeof(*list));
    }
    return list;
}
