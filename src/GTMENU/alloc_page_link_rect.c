#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

int alloc_page_link_rect(void)
{
    int rect;

    rect = heap_alloc(0x30);
    crt_memset(rect, 0, 0x30);
    return rect;
}
