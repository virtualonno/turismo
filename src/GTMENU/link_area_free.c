/* Frees a link area group's areas, and the data a shape 3 area points to. */
#include "link_area.h"
#include "heap.h"
#include "gtmenu_internal.h"


enum {
    LINK_FREE_AREA_POLY = 3
};

void free_link_areas(struct LinkAreaGroup *group)
{
    struct LinkArea *area;
    struct LinkArea *next;

    area = group->head;
    while (area != 0) {
        next = area->next;
        if (area->shape == LINK_FREE_AREA_POLY) {
            heap_free(area->coords.ptr[1]);
        }
        heap_free(area);
        area = next;
    }
}
