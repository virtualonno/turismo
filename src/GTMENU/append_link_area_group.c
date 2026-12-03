#include "link_area.h"

extern struct LinkAreaGroup *g_gtmenu_link_group_tail;

void append_link_area_group(struct LinkAreaGroup *node)
{
    if (g_gtmenu_link_group_list.tail != 0) {
        g_gtmenu_link_group_tail->next = node;
        g_gtmenu_link_group_list.tail = node;
    } else {
        g_gtmenu_link_group_list.tail = node;
        g_gtmenu_link_group_list.head = node;
    }
}
