#include "link_area.h"
#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"


void append_link_area(char *href, int shape, const LinkAreaCoords *coords)
{
    struct LinkArea *area;

    area = heap_alloc(sizeof(struct LinkArea));
    area->next = 0;
    crt_strcpy(area->href, href);
    area->shape = shape;
    area->coords = *coords;
    link_area_append_node((struct LinkAreaGroup *)g_gtmenu_link_group_tail, area);
}
