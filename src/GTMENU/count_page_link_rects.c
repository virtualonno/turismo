#include "gtmenu_internal.h"
#include "link_area.h"

struct PageLinkRectCountNode {
    int pad;
    struct PageLinkRectCountNode *next;
};

static int count_page_link_rects(void)
{
    struct PageLinkRectCountNode *p = g_gtmenu_page_link_rects;
    int n = 0;

    while (p != 0) {
        p = p->next;
        n++;
    }
    return n;
}

/* Counts the link areas of every link area group. */


static int count_link_areas_gtmenu(void)
{
    struct LinkAreaGroup *group;
    struct LinkArea *area;
    int count;

    count = 0;
    for (group = g_gtmenu_link_group_list; group != 0; group = group->next) {
        for (area = group->head; area != 0; area = area->next) {
            ++count;
        }
    }
    return count;
}
