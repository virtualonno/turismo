#include "heap.h"
#include "link_area.h"

void free_link_areas(struct LinkAreaGroup *group);

void free_link_area_groups(void)
{
    struct LinkAreaGroup *p = g_gtmenu_link_group_list.head;
    struct LinkAreaGroup *next;
    struct LinkAreaGroupList *l;

    while (p != 0) {
        next = p->next;
        free_link_areas(p);
        heap_free(p);
        p = next;
    }
    l = &g_gtmenu_link_group_list;
    l->tail = 0;
    l->head = 0;
}
