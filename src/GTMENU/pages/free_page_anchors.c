#include "system/heap.h"
#include "../gtmenu_internal.h"

void free_page_anchors(void)
{
    struct PageLinkRectNode *p = g_gtmenu_page_link_rects.head;
    struct PageLinkRectNode *next;

    while (p != 0) {
        next = p->next;
        heap_free(p);
        p = next;
    }
    g_gtmenu_page_link_rects.head = g_gtmenu_page_link_rects.tail = 0;
}
