#include "heap.h"
#include "gtmenu_internal.h"

void free_page_anchors(void)
{
    struct PageLinkRectNode *p = g_gtmenu_page_link_rects.head;
    struct PageLinkRectNode *next;
    struct PageLinkRectList *l;

    while (p != 0) {
        next = p->next;
        heap_free(p);
        p = next;
    }
    l = &g_gtmenu_page_link_rects;
    l->tail = 0;
    l->head = 0;
}
