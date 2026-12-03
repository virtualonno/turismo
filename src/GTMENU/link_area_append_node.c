/* Appends a link area to a link area group's list. */
#include "link_area.h"
#include "gtmenu_internal.h"

void link_area_append_node(struct LinkAreaGroup *group_addr, struct LinkArea *area_addr)
{
    struct LinkArea *tail;

    tail = group_addr->tail;
    if (tail != 0) {
        tail->next = area_addr;
        group_addr->tail = area_addr;
    } else {
        group_addr->tail = area_addr;
        group_addr->head = area_addr;
    }
}
