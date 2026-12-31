#include "system/heap.h"
#include "../link_area.h"
#include "menu/menu_decls.h"

void free_link_areas(struct LinkAreaGroup *group);

void free_link_area_groups(void)
{
    struct LinkAreaGroup *p = g_gtmenu_link_group_list.head;
    struct LinkAreaGroup *next;

    while (p != 0) {
        next = p->next;
        free_link_areas(p);
        heap_free(p);
        p = next;
    }
    g_gtmenu_link_group_list.head = g_gtmenu_link_group_list.tail = 0;
}
