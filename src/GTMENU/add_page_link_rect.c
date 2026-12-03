#include "gt_crt.h"
#include "page_layout_types.h"

struct PageLinkRectEntry {
    int f0;
    int f4;
    char name[32];
    struct PageLinkRectBounds r;
};

void add_page_link_rect(struct PageLinkRectBounds r, struct PageLinkSource *link_src)
{
    struct PageLinkRectEntry *n;

    r.y--;
    n = alloc_page_link_rect();
    n->r = r;
    crt_strcpy(n->name, link_src->base + 12);
    n->f4 = 0;
    append_page_link_rect(n);
}
