#include "page_node.h"
#include "gtmenu_internal.h"

struct PageLinkRectState {
    int pad[11];
    struct PageLinkRectNode *head;
    struct PageLinkRectNode *tail;
};

void append_page_link_rect(struct PageLinkRectNode *node)
{
    if (g_gtmenu_page_link_rects.tail != 0) {
        ((struct PageLinkRectState *)&g_gtmenu_page_parse_flags)->tail->next = node;
        g_gtmenu_page_link_rects.tail = node;
    } else {
        g_gtmenu_page_link_rects.tail = node;
        g_gtmenu_page_link_rects.head = node;
    }
}
