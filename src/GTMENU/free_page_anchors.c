#include "heap.h"

struct PageAnchorNode {
    int pad;
    struct PageAnchorNode *next;
};
struct PageAnchorList {
    struct PageAnchorNode *head;
    struct PageAnchorNode *tail;
};
struct PageLinkRectCountNode;
extern struct PageLinkRectCountNode *g_gtmenu_page_link_rects;

void free_page_anchors(void)
{
    struct PageAnchorNode *p = ((struct PageAnchorList *)&g_gtmenu_page_link_rects)->head;
    struct PageAnchorNode *next;
    struct PageAnchorList *l;

    while (p != 0) {
        next = p->next;
        heap_free(p);
        p = next;
    }
    l = (struct PageAnchorList *)&g_gtmenu_page_link_rects;
    l->tail = 0;
    l->head = 0;
}
